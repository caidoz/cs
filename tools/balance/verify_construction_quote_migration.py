"""Actual old-quote starter payment -> current native cold load, with no funding or timer edits."""
from pathlib import Path
import argparse,hashlib,json,os,shutil,struct,subprocess,sys,time
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--old-exe',required=True);p.add_argument('--new-exe',required=True);p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,default=850);a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest();tag=str(time.time_ns())
out=root/'output/qa10h-20261208'/f'construction-migration-{tag}';out.mkdir();account=out/'account';shutil.copytree(source,account)
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def state():
    _,tables=parse(account/'serverdb.dat');flags={};result={}
    for name,cols,rows in tables:
        if name=='player':
            v=dict(zip(cols,rows[0].split('\t')));result['wallet']={k:v[k] for k in ('gold','coin','hammer')}
        elif name=='player_flag':
            for row in rows:
                v=dict(zip(cols,row.split('\t')))
                if int(v['flag_kind'])==16:flags[int(v['flag_idx'])]=int(v['value'])
        elif name in ('inventory','inventory_option','inventory_socket','hero_equip'):result[name]=rows
    raw=bytes(flags[n] for n in range(44));result['receipt_bytes']=raw.hex()
    result['receipt']=dict(zip(('version','kind','castle','part','level','paid_gold','started','until','committed'),struct.unpack('<6i2qi',raw)))
    return result
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env['PYTHONIOENCODING']='utf-8'
def run(exe,kind):
    label=f'qa10h-migrate-{tag}-{kind}'
    command=[sys.executable,'tools/lobby/verify_rail_story.py','--exe',exe,'--height',str(a.height),'--label',label,'--pointer-boot','--qa-consent','--resume-account',str(account),'--timeout','240']
    command+=['--growth','--earned-expansion','--checkpoint-construction'] if kind=='old-payment' else ['--inspect']
    with (out/f'{kind}.log').open('w',encoding='utf-8') as log:result=subprocess.run(command,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=270)
    assert result.returncode==0,(kind,out)
    return f'output/rail-story/{label}-{a.height}/phases.log'
old_trace=run(a.old_exe,'old-payment');before=state();shutil.copy2(account/'serverdb.dat',out/'old-paid-save.dat')
receipt=before['receipt'];assert receipt['castle']==0 and receipt['committed']==0 and receipt['until']>receipt['started']
new_trace=run(a.new_exe,'current-load');after=state();shutil.copy2(account/'serverdb.dat',out/'current-loaded-save.dat')
assert before==after,'Current load repriced/refunded the paid job or changed owned inventory/receipt'
assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen earned source changed'
result=dict(passed=True,height=a.height,old_exe=a.old_exe,new_exe=a.new_exe,source=str(source.relative_to(root)),source_sha256=digest,old_trace=old_trace,current_trace=new_trace,paid_receipt=receipt,receipt_44_bytes_exact=True,wallet_and_inventory_exact=True,funding=False,shortened_timers=False,scope=__doc__)
(out/'summary.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result),flush=True)
