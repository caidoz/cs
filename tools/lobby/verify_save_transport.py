"""Real native HTTP save/claim race against a local revision-enforcing double.

The double can commit a request then close its socket without acknowledging it.
This is a client transport test, not production DB or live service verification.
"""
import argparse
import json
import os
from pathlib import Path
import re
import socket
import struct
import subprocess
import threading
import time
import zlib
import urllib.error
import urllib.parse
import urllib.request
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', default='cs.exe')
p.add_argument('--height', type=int, default=850)
p.add_argument('--label', default='save-ack-loss')
p.add_argument('--fault', choices=('drop-after', 'drop-before', 'delayed-ack', 'foreign-save','foreign-before'), default='drop-after')
p.add_argument('--transaction',choices=('supply','first-construction'),default='supply')
p.add_argument('--bootstrap-cache',type=Path,help='Isolated known-user cache for reproducing transport behavior in older builds without automatic title QA')
p.add_argument('--cold',action='store_true',help='Kill after the uncertain response and start a new native process against the same server')
p.add_argument('--upstream',help='Forward actual native HTTP to a real Go/MariaDB test server bound to loopback')
a = p.parse_args()
expected_gold=9880 if a.transaction=='first-construction' else 10300
root = Path(__file__).resolve().parents[2]
if a.upstream:
    url=urllib.parse.urlsplit(a.upstream)
    assert url.scheme=='http' and url.hostname=='127.0.0.1' and url.port and url.path in ('','/') and not url.username
    assert not a.bootstrap_cache and a.fault in ('drop-after','drop-before','delayed-ack')
    a.upstream=a.upstream.rstrip('/')
assert a.label and all(c.isalnum() or c == '-' for c in a.label)
out_base = root / 'output/reward-restart' / f'{a.label}-{a.fault}-{a.height}'
out = out_base / ('run-'+str(time.time_ns()))
out.mkdir(parents=True, exist_ok=True)
(out_base/'latest-run.txt').write_text(str(out),encoding='utf-8')
account = out / ('account-' + str(time.time_ns()))
account.mkdir()
if not a.bootstrap_cache:
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n', encoding='utf-8', newline='\n')
(out/'title-login-resume.dat').write_bytes(b'guest-v1')
trace = out / 'phases.log'
trace.write_text('')
state = dict(revision=0, dump='', faulted=False, foreign_committed=False, requests=[], errors=[],real_upstream=bool(a.upstream),transaction=a.transaction)
lock = threading.RLock()


def revision(dump):
    return int(re.search(r'^#revision\t(\d+)$', dump, re.M)[1])


def gold(dump):
    lines = dump.splitlines()
    i = lines.index('#table\tplayer')
    cols = lines[i + 1].split('\t')[1:]
    return int(lines[i + 3].split('\t')[cols.index('gold')])


def accepted(dump, rev, gold_override=None):
    # Match the real server contract: both header and player revision advance.
    lines = re.sub(r'^#revision\t\d+$', '#revision\t' + str(rev), dump, flags=re.M).splitlines()
    i = lines.index('#table\tplayer')
    cols = lines[i + 1].split('\t')[1:]
    fields = lines[i + 3].split('\t')
    fields[cols.index('revision')] = str(rev)
    if gold_override is not None:
        fields[cols.index('gold')] = str(gold_override)
    lines[i + 3] = '\t'.join(fields)
    end = next(i for i,line in enumerate(lines) if line.startswith('#end\t'))
    raw = '\n'.join(lines[:end]) + '\n'
    return raw + '#end\t%08x\n' % (zlib.crc32(raw.encode()) & 0xffffffff)


if a.bootstrap_cache:
    assert a.bootstrap_cache.resolve().is_relative_to(root/'output')
    seed=a.bootstrap_cache.read_text(encoding='utf-8')
    assert '#user\t111\n' in seed
    state['dump']=seed
    state['revision']=revision(seed)
    (account/'serverdb.dat').write_text(seed,encoding='utf-8',newline='\n')


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def reply(self, code, body):
        raw = body.encode()
        self.send_response(code)
        self.send_header('Content-Length', str(len(raw)))
        self.end_headers()
        self.wfile.write(raw)

    def upstream(self, method, body=None):
        headers={k:self.headers[k] for k in ('Authorization','X-Guest-Key','Content-Type') if self.headers.get(k)}
        request=urllib.request.Request(a.upstream+self.path,data=body.encode() if body is not None else None,headers=headers,method=method)
        try:
            with urllib.request.urlopen(request,timeout=15) as reply:
                return reply.status,reply.read().decode()
        except urllib.error.HTTPError as reply:
            return reply.code,reply.read().decode()

    def real_post(self, body):
        if self.path!='/v1/save':
            code,data=self.upstream('POST',body)
            if self.path=='/v1/login' and code==200:
                owner=int(re.search(r'^#user\t(\d+)',data,re.M)[1]);state['user']=owner
                (out/'expected-user.txt').write_text(str(owner))
            self.reply(code,data)
            return
        with lock:
            sent=revision(body)
            state['requests'].append(dict(revision=sent,gold=gold(body)))
            fault=(out/'armed.txt').exists() and not state['faulted']
            if fault:state['faulted']=True
        if not fault or a.fault!='drop-before':
            code,data=self.upstream('POST',body)
            if code==409:
                (out/'conflict.txt').write_text('1')
                self.reply(code,data)
                return
            if code!=200:
                (out/'upstream-error.txt').write_text(data,encoding='utf-8')
                state['errors'].append(f'Actual Go/MariaDB save failed: HTTP {code}: '+data[:500])
                self.reply(code,data)
                return
            state['revision']=revision(data)
        else:
            data=''
        if fault:
            (out/'request-held.txt').write_text('1')
            end=time.monotonic()+15
            while not (out/'release-response.txt').exists() and time.monotonic()<end:time.sleep(.02)
            if not (out/'release-response.txt').exists():state['errors'].append('Core never released actual upstream save')
            if a.fault!='delayed-ack':
                self.close_connection=True
                try:self.connection.shutdown(socket.SHUT_RDWR)
                except OSError:pass
                self.connection.close();(out/'fault-response-ended.txt').write_text('1');return
        if gold(body)==expected_gold:(out/'reward-saved.txt').write_text('1')
        self.reply(200,data)

    def do_GET(self):
        if a.upstream:
            code,data=self.upstream('GET')
            if self.path=='/v1/save' and code==200:
                state['dump']=data;state['revision']=revision(data)
                (out/'server-current.dat').write_text(data,encoding='utf-8',newline='\n')
                if (out/'conflict.txt').exists():(out/'conflict-loaded.txt').write_text('1')
            self.reply(code,data)
            return
        if self.path == '/v1/save':
            with lock:
                data = state['dump']
            self.reply(200 if data else 404, data)
            if (out / 'conflict.txt').exists():
                (out / 'conflict-loaded.txt').write_text('1')
            if state['foreign_committed']:
                (out/'authority-loaded.txt').write_text('1')
        elif self.path == '/v1/auth/providers':
            self.reply(200, '{"providers":[]}')
        elif self.path == '/v1/status':
            self.reply(200, '{"maintenance":{"enabled":false}}')
        elif self.path == '/v1/terms':
            self.reply(404 if a.bootstrap_cache else 200, '' if a.bootstrap_cache else '#terms\t1\nurl_service\thttp://127.0.0.1/terms\nurl_privacy\thttp://127.0.0.1/privacy\n')
        else:
            self.reply(404, '')

    def do_POST(self):
        body = self.rfile.read(int(self.headers.get('Content-Length', 0))).decode()
        if a.upstream:
            self.real_post(body)
            return
        if self.path == '/v1/login':
            self.reply(200, f'#user\t111\n#revision\t{state["revision"]}\n#token\tlocal-transport-test\n')
            return
        if self.path != '/v1/save':
            self.reply(200, '')
            return
        with lock:
            assert '#user\t111\n' in body,'Transport fixture received another account'
            sent = revision(body)
            state['requests'].append(dict(revision=sent, gold=gold(body)))
            if sent != state['revision']:
                (out / 'conflict.txt').write_text('1')
                self.reply(409, state['dump'])
                return
            fault = (out / 'armed.txt').exists() and not state['faulted']
            if fault:
                state['faulted'] = True
            if not fault or a.fault not in ('drop-before','foreign-before'):
                state['revision'] += 1
                state['dump'] = accepted(body, state['revision'])
                (out / 'server-current.dat').write_text(state['dump'], encoding='utf-8', newline='\n')
            rev = state['revision']
        if fault:
            (out / 'request-held.txt').write_text('1')
            end = time.monotonic() + 15
            while not (out / 'release-response.txt').exists() and time.monotonic() < end:
                time.sleep(.02)
            if not (out / 'release-response.txt').exists():
                state['errors'].append('Core never released held request')
            if a.fault.startswith('foreign-'):
                with lock:
                    state['revision'] += 1
                    state['dump'] = accepted(state['dump'], state['revision'],10007)
                    state['foreign_committed'] = True
            if a.fault != 'delayed-ack':
                self.close_connection = True
                try:
                    self.connection.shutdown(socket.SHUT_RDWR)
                except OSError:
                    pass
                self.connection.close()
                (out/'fault-response-ended.txt').write_text('1')
                return
        if gold(body) == expected_gold:
            (out / 'reward-saved.txt').write_text('1')
        self.reply(200, f'#revision\t{rev}\n')


server = ThreadingHTTPServer(('127.0.0.1', 0), Handler)
threading.Thread(target=server.serve_forever, daemon=True).start()
env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_SOCIAL_REVIEW_URL=f'http://127.0.0.1:{server.server_port}',
           CS_QA_SAVE_TRANSACTION=a.transaction,
           CS_QA_NET_POINTER_BOOT='1',
           CS_QA_SAVE_FAULT=a.fault,
           CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_QA_REWARD_RESTART='save-ack-loss',
           CS_QA_REWARD_CRASH='1', CS_BATTLE_MENU_REVIEW='1',
           CS_BATTLE_MENU_HEIGHT=str(a.height), CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = 0
try:
    for reload in ([False,True] if a.cold or a.upstream else [False]):
        if reload:
            env['CS_QA_REWARD_RELOAD']='1'
            trace.write_text('')
        with (out/('reload-native.log' if reload else 'native.log')).open('w', encoding='utf-8') as log:
            proc = subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)], cwd=root/'Resources',
                                env=env, startupinfo=startup, stdout=log, stderr=log)
            try:
                end = time.monotonic()+100
                while time.monotonic() < end:
                    checks = trace.read_text()
                    if 'FAIL' in checks or state['errors']:
                        raise RuntimeError(checks + str(state['errors']))
                    if a.cold and not reload and (out/'fault-response-ended.txt').exists():
                        assert (out/'live-reward-account.txt').exists()
                        (out/'claim-checks.log').write_text(checks,encoding='utf-8')
                        # End the process at the uncertain-response boundary
                        # before examining its cache. A live Windows writer can
                        # hold serverdb.dat exclusively; reading first races the
                        # checkpoint and can fail with a harness PermissionError.
                        if proc.poll() is None:
                            proc.terminate()
                        try:proc.wait(timeout=5)
                        except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=15)
                        cache=(account/'serverdb.dat').read_bytes()
                        (out/'killed-cache.dat').write_bytes(cache)
                        assert b'#unsent\t1\n' in cache
                        print('PASS killed actual native process without suspend after uncertain HTTP response',flush=True)
                        break
                    if 'DONE reward claim checkpoint' in checks:
                        assert state['faulted'], state['requests']
                        assert (out/('authority-loaded.txt' if a.fault.startswith('foreign-') else 'reward-saved.txt')).exists(), state['requests']
                        print(checks, flush=True)
                        break
                    if proc.poll() is not None:
                        raise RuntimeError(f'Native process exited {proc.returncode}')
                    time.sleep(.1)
                else:
                    raise TimeoutError(checks)
            finally:
                (out/('reload-checks.log' if reload else 'claim-checks.log')).write_text(trace.read_text(),encoding='utf-8')
                if proc.poll() is None:
                    proc.terminate()
                try:proc.wait(timeout=5)
                except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=15)
finally:
    (out/'http-state.json').write_text(json.dumps(state, indent=2), encoding='utf-8')
    server.shutdown()
    server.server_close()
if a.transaction=='first-construction' and not a.upstream:
    lines=state['dump'].splitlines();at=lines.index('#table\tplayer_flag');cols=lines[at+1].split('\t')[1:];flags={}
    count=int(lines[at+2].split('\t')[1])
    for line in lines[at+3:at+3+count]:
        row=dict(zip(cols,line.split('\t')));flags[int(row['flag_kind']),int(row['flag_idx'])]=int(row['value'])
    job=struct.unpack('<6i2qi',bytes(flags.get((16,i),0) for i in range(44)))
    if a.fault.startswith('foreign-'):
        assert gold(state['dump'])==10007 and flags.get((4,0),0)==0 and not any(job),(job,flags.get((4,0)),gold(state['dump']))
        print('PASS external authoritative revision restores materials and rejects unaccepted local construction',flush=True)
    else:
        assert gold(state['dump'])==9880 and flags.get((4,0))==1 and job[5]==120 and job[7]-job[6]==3 and job[8]==1,(job,flags.get((4,0)),gold(state['dump']))
        print('PASS authoritative HTTP double retains paid 3s receipt, completed room and exact one charge',flush=True)
print('PASS real HTTP transport fault',a.fault,'cold' if a.cold else 'live',a.height,str(out),flush=True)
