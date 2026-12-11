"""Native browser bridge review with an isolated HTTP identity-service double.

The Go signed-JWT tests separately exercise actual issuer signature/nonce checks.
This test uses real Core touches, HTTP requests, and the bound Windows loopback.
"""
import argparse
import json
import struct
import sys
import os
from pathlib import Path
import subprocess
import threading
import time
import urllib.parse
import urllib.request
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from PIL import Image

p = argparse.ArgumentParser()
p.add_argument('--height', type=int, default=0)
p.add_argument('--exe', default='cs.social-review.exe')
p.add_argument('--signin', action='store_true')
p.add_argument('--early-clock',action='store_true',help='Check the freshly authenticated missing-save account emits a new kind-20 clock; identity service remains a loopback double')
p.add_argument('--label',default='')
p.add_argument('--photo',choices=['default','valid','broken','invalid'])
args = p.parse_args()
assert not args.photo or args.signin
assert not args.label or args.label.replace('-','').isalnum()
assert not args.early_clock or args.signin
root = Path(__file__).resolve().parents[2]

for height in ([args.height] if args.height else [850, 1408]):
    state = dict(flows={}, requests=[], errors=[], saves=[], photo_requests=0)

    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *args):
            pass

        def reply(self, code, data):
            raw = json.dumps(data).encode()
            self.send_response(code)
            self.send_header('Content-Type', 'application/json')
            self.send_header('Content-Length', str(len(raw)))
            self.end_headers()
            self.wfile.write(raw)

        def do_GET(self):
            if self.path == '/v1/auth/providers':
                data=dict(providers=['google','apple'])
                if args.photo:
                    picture='' if args.photo=='default' else f'http://127.0.0.1:{server.server_port}/qa-avatar'+('-missing' if args.photo=='broken' else '-invalid' if args.photo=='invalid' else '')+'.png'
                    data['profile']=dict(provider='google',name='QA profile',picture=picture)
                self.reply(200,data)
            elif self.path.startswith('/qa-avatar'):
                state['photo_requests']+=1
                if self.headers.get('Authorization'):state['errors'].append('game bearer leaked to photo request')
                if self.path=='/qa-avatar-invalid.png':
                    raw=b'not an image';self.send_response(200);self.send_header('Content-Length',str(len(raw)));self.end_headers();self.wfile.write(raw);return
                if self.path!='/qa-avatar.png':self.reply(404,{});return
                raw=(root/'Resources/res/dialogue-face0.png').read_bytes()
                self.send_response(200);self.send_header('Content-Type','image/png');self.send_header('Content-Length',str(len(raw)));self.end_headers();self.wfile.write(raw)
            elif self.path == '/v1/status':
                self.reply(200, dict(now=int(time.time()), maintenance=dict(enabled=False)))
            else:
                self.reply(404, {})

        def do_POST(self):
            raw = self.rfile.read(int(self.headers.get('Content-Length', 0)))
            state['requests'].append(self.path)
            if self.path == '/v1/save' and (args.signin or len(state['flows'])>=4):
                dump=raw.decode('utf-8')
                state['saves'].append(dump)
                if ('#user\t222\n' if args.signin else '#user\t111\n') not in dump:
                    state['errors'].append('save targets the wrong social account')
                revision=int(dump.split('#revision\t',1)[1].split('\n',1)[0])+1
                reply=f'#revision\t{revision}\n'.encode()
                self.send_response(200)
                self.send_header('Content-Length',str(len(reply)))
                self.end_headers()
                self.wfile.write(reply)
                return
            if self.path not in ['/v1/auth/start', '/v1/auth/poll']:
                self.reply(404, {})
                return
            body = json.loads(raw)
            if self.path.endswith('/start'):
                number = len(state['flows'])+1
                flow = f'{number:064x}'
                data = dict(number=number, body=body, polls=0, sent=False)
                state['flows'][flow] = data
                if body['intent'] != ('login' if args.signin else 'reauth' if number==4 else 'link') or (not args.signin and number<4 and not self.headers.get('Authorization', '').startswith('Bearer review-')):
                    state['errors'].append('link omitted authenticated owner')
                parsed = urllib.parse.urlsplit(body['return_uri'])
                if parsed.hostname != '127.0.0.1' or parsed.path != '/auth/complete':
                    state['errors'].append('invalid desktop return URI')
                self.reply(200, dict(flow=flow, poll_secret='b'*64,
                                     url=f'http://127.0.0.1:{self.server.server_port}/review/provider',
                                     expires_at=int(time.time())+300))
                if number == 3:
                    threading.Timer(.5, self.handoff, args=(flow,)).start()
                return
            flow = body['flow']
            data = state['flows'][flow]
            if body.get('poll_secret') != 'b'*64:
                self.reply(403, {})
                return
            data['polls'] += 1
            if not body.get('ticket'):
                self.reply(200, dict(status='waiting_return'))
                if data['number'] != 3 and not data['sent']:
                    data['sent'] = True
                    threading.Thread(target=self.handoff, args=(flow,), daemon=True).start()
                return
            if body['ticket'] != 'c'*64:
                self.reply(403, {})
            elif data['number'] == 2:
                self.reply(409, dict(status='error', error='link_taken'))
            else:
                self.reply(200, dict(status='ready', intent=data['body']['intent'],
                                     meta=('#user\t222\n#revision\t0\n#token\treview-new\n' if args.signin else '#user\t111\n#revision\t7\n#token\treview-linked-1\n')))

        @staticmethod
        def handoff(flow):
            data = state['flows'][flow]
            target = data['body']['return_uri']+'?'+urllib.parse.urlencode(dict(flow=flow, ticket='c'*64))
            try:
                with urllib.request.urlopen(target, timeout=3) as reply:
                    if reply.status != 200:
                        state['errors'].append('loopback receiver rejected browser return')
            except OSError:
                if data['number'] != 3:  # The cancelled flow must close its listener.
                    state['errors'].append('loopback receiver did not accept browser return')

    server = ThreadingHTTPServer(('127.0.0.1', 0), Handler)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    out = root/('output/social-signin' if args.signin else 'output/social')
    if args.label:out=out/args.label
    if args.photo:out=out/('photo-'+args.photo)
    out=out/str(height)
    out.mkdir(parents=True, exist_ok=True)
    account = out/('account-'+str(time.time_ns()))
    account.mkdir()
    trace = out/'phases.log'
    trace.write_text('')
    env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_SOCIAL_REVIEW='1', CS_SOCIAL_REVIEW_URL=f'http://127.0.0.1:{server.server_port}',
               CS_SOCIAL_ACCOUNT_PATH=account.as_posix()+'/',
               CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height))
    if args.photo:env['CS_PROFILE_PHOTO_REVIEW']=args.photo
    if args.signin:
        env['CS_SOCIAL_SIGNIN_REVIEW']='1'
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/'run.log').open('w') as log:
        proc = subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)], cwd=root/'Resources',
                                env=env, startupinfo=startup, stdout=log, stderr=log)
        try:
            end = time.monotonic()+100
            while time.monotonic()<end:
                checks = trace.read_text()
                if 'FAIL' in checks or state['errors']:
                    raise RuntimeError(checks+str(state['errors'])+str([(x['number'],x['polls']) for x in state['flows'].values()])+str(state['requests']))
                if ('DONE social signin review' if args.signin else 'DONE social review') in checks:
                    assert checks.count('PASS social capture') == (3 if args.signin else 5), checks
                    assert len(state['flows']) == (1 if args.signin else 4), state
                    assert '/v1/login' not in state['requests'], 'OAuth fell back to guest login'
                    assert state['saves'], 'account never saved after authentication'
                    if args.photo in ('valid','broken','invalid'):assert state['photo_requests']>0,'photo was never requested'
                    if args.early_clock:
                        packet=out/'fresh-auth-save.tsv';packet.write_bytes(state['saves'][-1].encode('utf8'))
                        sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
                        _,tables=parse(packet);flags={}
                        for table,cols,rows in tables:
                            if table=='player_flag':
                                for row in rows:
                                    d=dict(zip(cols,row.split('\t')))
                                    flags[int(d['flag_kind']),int(d['flag_idx'])]=int(d['value'])
                        clock=struct.unpack('<5i',bytes(flags[20,i] for i in range(20)))
                        assert clock[0]==1 and 0<=clock[1]<60 and clock[2:]==(0,0,0),clock
                        (out/'early-clock-summary.json').write_text(json.dumps(dict(passed=True,clock=clock,authenticated_missing_save=True,http_identity_service_double=True,real_sql=False,natural_acquisition=False,synthetic_guest_wallet_replaced=True),indent=2))
                    for name in (['signin-title', 'signin-browser-wait', 'signin-complete'] if args.signin else ['account-link', 'browser-wait', 'account-linked', 'link-conflict', 'reauthentication']):
                        with Image.open(out/(name+'.png')) as image:
                            assert image.size == (640, height), (name, image.size)
                    print(height, checks, flush=True)
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'Game exited {proc.returncode}')
                time.sleep(.2)
            else:
                raise TimeoutError(checks)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=5)
            server.shutdown()
            server.server_close()
