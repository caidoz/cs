"""Core inbox claim, reveal and cold reload using an isolated real Go/MariaDB.

Only the explicitly labelled disposable QA container receives synthetic mail.
No production operations endpoint or real player is used.
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import time
import urllib.parse
import urllib.request
import urllib.error
import socket
import threading
import atexit
import sys
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', default='cs.exe')
p.add_argument('--upstream', required=True)
p.add_argument('--container', required=True)
p.add_argument('--qa-runtime', type=Path, help='Private context for the disposable six-hour QA database')
p.add_argument('--height', type=int, default=850)
p.add_argument('--label', default='real-server-mail')
p.add_argument('--drop-claim-response', action='store_true', help='Commit the real server claim then drop only its first acknowledgement')
p.add_argument('--drop-before-claim', action='store_true', help='Drop one claim before the server receives it, then retry through Core')
a = p.parse_args()
root = Path(__file__).resolve().parents[2]
url = urllib.parse.urlsplit(a.upstream)
assert url.scheme == 'http' and url.hostname == '127.0.0.1' and url.port and url.path in ('', '/') and not url.username
assert a.label and all(c.isalnum() or c == '-' for c in a.label)
info = json.loads(subprocess.check_output(['docker', 'inspect', a.container]))[0]
database='cs_qa'
if a.qa_runtime:
    context_path=a.qa_runtime.resolve()
    assert context_path==root/'output/qa-six-half-hours-20261205/db-runtime.json'
    context=json.loads(context_path.read_text(encoding='utf-8-sig'))
    assert context['container'] in (info['Id'], info['Name'].lstrip('/'))
    assert info['Name'].lstrip('/').startswith('cs-qa6h-20261205')
    assert context['url']==a.upstream.rstrip('/')
    database=context['database'];assert database=='insam'
else:
    assert info['Config']['Labels'].get('com.castle-survivor.qa') == 'three-hour-20261205'
assert info['NetworkSettings']['Ports']['3306/tcp'][0]['HostIp'] == '127.0.0.1'
out = root/'output/reward-restart'/f'{a.label}-{a.height}'/('run-'+str(time.time_ns()))
out.mkdir(parents=True)
account = out/'account-mail'
account.mkdir()
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n', encoding='utf-8', newline='\n')
fault = {'dropped': False}
assert not (a.drop_claim_response and a.drop_before_claim)
endpoint = a.upstream.rstrip('/')
if a.drop_claim_response or a.drop_before_claim:
    class Proxy(BaseHTTPRequestHandler):
        def log_message(self, *args): pass
        def forward(self):
            body = self.rfile.read(int(self.headers.get('Content-Length', 0))) if self.command == 'POST' else None
            headers = {k: self.headers[k] for k in ('Authorization', 'Content-Type') if self.headers.get(k)}
            claim = self.path == '/v1/mail' and body and json.loads(body).get('action') == 'claim'
            if claim and a.drop_before_claim and not fault['dropped']:
                fault['dropped'] = True
                (out/'claim-not-delivered.txt').write_text('1')
                self.close_connection = True
                try: self.connection.shutdown(socket.SHUT_RDWR)
                except OSError: pass
                self.connection.close()
                return
            req = urllib.request.Request(a.upstream.rstrip('/')+self.path, data=body, headers=headers, method=self.command)
            try:
                response = urllib.request.urlopen(req, timeout=25)
            except urllib.error.HTTPError as error:
                response = error
            with response:
                data = response.read(); code = response.code
            if claim and a.drop_claim_response and code == 200 and not fault['dropped']:
                fault['dropped'] = True
                (out/'claim-committed-response-dropped.txt').write_text('1')
                self.close_connection = True
                try: self.connection.shutdown(socket.SHUT_RDWR)
                except OSError: pass
                self.connection.close()
                return
            if self.path == '/v1/mail' and self.command == 'GET' and fault['dropped']:
                (out/'claim-reconciliation-list.txt').write_text('1')
            self.send_response(code); self.send_header('Content-Length', str(len(data))); self.end_headers(); self.wfile.write(data)
        do_GET = forward
        do_POST = forward
    class QuietServer(ThreadingHTTPServer):
        def handle_error(self, request, client_address):
            # The native process is deliberately terminated with HTTP in flight.
            if not isinstance(sys.exception(), ConnectionError):
                super().handle_error(request, client_address)
    proxy = QuietServer(('127.0.0.1', 0), Proxy)
    proxy_thread = threading.Thread(target=proxy.serve_forever, daemon=True)
    proxy_thread.start()
    def close_proxy():
        proxy.shutdown()
        proxy_thread.join(timeout=5)
        proxy.server_close()
    atexit.register(close_proxy)
    endpoint = f'http://127.0.0.1:{proxy.server_port}'
env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_QA_REWARD_RESTART='server-mail',
           CS_QA_NET_POINTER_BOOT='1', CS_SOCIAL_REVIEW_URL=endpoint,
           CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(a.height), CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
if a.drop_before_claim:
    env['CS_QA_MAIL_UNCOMMITTED'] = '1'
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = 0
owner = None
for reload in (False, True):
    if reload:
        env['CS_QA_REWARD_RELOAD'] = '1'
    trace = out/'phases.log'
    trace.write_text('')
    with (out/('reload.log' if reload else 'first.log')).open('w', encoding='utf-8') as log:
        proc = subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)], cwd=root/'Resources', env=env,
                                startupinfo=startup, stdout=log, stderr=log)
        try:
            end = time.monotonic()+180
            while time.monotonic() < end:
                if not reload and (out/'mail-owner.txt').exists() and not (out/'mail-ready.txt').exists():
                    value = (out/'mail-owner.txt').read_text().strip()
                    if value.isdecimal():
                        owner = int(value)
                        assert owner > 0
                        key = f'qa-native-{owner}'
                        # Literal test content, own newly created guest ID, disposable DB only.
                        sql = f"""INSERT INTO mail_campaign(campaign_key,title,body,sender,rewards,issued_at,expires_at,request_hash)
VALUES('{key}','QA four attachments','Isolated native SQL delivery test','QA',
'[{{"kind":"gold","amount":1200}},{{"kind":"coin","amount":30}},{{"kind":"heart","amount":100}},{{"kind":"hammer","amount":7}}]',UNIX_TIMESTAMP(),UNIX_TIMESTAMP()+86400,REPEAT('0',64));
INSERT INTO mailbox(user_id,campaign_key) VALUES({owner},'{key}');"""
                        command=['docker', 'exec', '-i', a.container]
                        command+=['sh','-c','MYSQL_PWD="${MARIADB_ROOT_PASSWORD:-$MYSQL_ROOT_PASSWORD}" exec mariadb -uroot "$1"','qa-mail',database] if a.qa_runtime else ['mariadb','-uroot',database]
                        delivered=subprocess.run(command,input=sql,text=True,capture_output=True)
                        if delivered.returncode:raise RuntimeError('Disposable QA mail fixture SQL failed: '+delivered.stderr)
                        (out/'mail-ready.txt').write_text('1')
                checks = trace.read_text()
                if 'FAIL' in checks:
                    raise RuntimeError(checks)
                if ('DONE reward cold restart' if reload else 'DONE reward claim checkpoint') in checks:
                    # captureScreen completes asynchronously; do not kill before its evidence is written.
                    if checks.count('PASS real server mail capture') < (1 if reload else 2):
                        time.sleep(.05)
                        continue
                    (out/('reload-checks.log' if reload else 'first-checks.log')).write_text(checks, encoding='utf-8')
                    print(checks, flush=True)
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'Native exit {proc.returncode}')
                time.sleep(.1)
            else:
                raise TimeoutError(checks)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=5)
assert fault['dropped'] == (a.drop_claim_response or a.drop_before_claim)
(out/'summary.json').write_text(json.dumps(dict(height=a.height, owner=owner, real_go=True, real_mariadb=True,
    synthetic_delivery=True, core_claim=True, immediate_termination=True, cold_grant_preserved=True,
    committed_claim_acknowledgement_dropped=a.drop_claim_response,
    claim_dropped_before_commit=a.drop_before_claim), indent=2), encoding='utf-8')
print('PASS real server Core mail claim and cold reload', out, flush=True)
