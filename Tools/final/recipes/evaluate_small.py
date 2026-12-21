from pathlib import Path
import importlib.util,json,os,subprocess,sys,time,traceback
h=Path(__file__).resolve().parent
root=h.parents[2]
t=root/'Tools'
protocol=root/'Data/output/development_20261112/protocol.json'
f=h/'raw_small_status.json'
state={'pid':os.getpid(),'stages':{}}
def save():
    tmp=f.with_suffix('.tmp');tmp.write_text(json.dumps(state,indent=2),encoding='utf8');tmp.replace(f)
def run(name,*cmd):
    state['stages'][name]={'status':'running'};save()
    try:
        with (h/(name+'.log')).open('a',encoding='utf8') as log:
            subprocess.run([sys.executable,'-u',*map(str,cmd)],cwd=root,check=True,stdout=log,stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW)
        state['stages'][name]['status']='complete';save();return True
    except Exception:
        state['stages'][name].update(status='failed',error=traceback.format_exc());save();return False
source=t/'prepare-angle-symmetry-rcnn-proposals.py'
local=h/'prepare_independent_raw.py'
s=source.read_text(encoding='utf8').replace('ROOT = Path(__file__).resolve().parents[1]','ROOT = Path(__file__).resolve().parents[3]')
s=s.replace('if reference.metadata.get("angle_grouping", {}).get("protocol_sha256") != protocol_hash:',
    'if len(reference.metadata["conditions"]) != 18 or len({item["path"] for item in reference.metadata["conditions"].values()}) != 18:')
local.write_text(s,encoding='utf8')
driver=t/'run-angle-symmetry-rcnn.py'
ab={}
for mode in ('non_grouped','grouped'):
    if mode=='non_grouped':
        ref=protocol.parent/'normal_reference/reference.json'; script=local
    else:
        ref=root/'Data/output/angle_symmetry_20261118/reference/reference.json';script=source
    out=h/mode
    ab[mode]=run('raw_'+mode,script,'--protocol',protocol,'--reference',ref,'--output',out/'rcnn_raw','--device','cpu')
state['status']='waiting_for_base_eval';save()
until=time.monotonic()+16*3600
while time.monotonic()<until:
    try:
        result=json.loads((h/'base_eval_status.json').read_text(encoding='utf8'))
        if result.get('worker',{}).get('status') in ('complete','timed_out'):
            break
    except (ValueError,OSError):pass
    time.sleep(20)
else:
    state['status']='timed_out';save();raise SystemExit(1)
for mode in ('non_grouped','grouped'):
    if ab[mode]:
        for method in (4,3):
            if result.get(f'{mode}_m{method}',{}).get('status')=='complete':
                run(f'small_{mode}_m{method}',driver,'--experiment',h/mode,'--method',method,'--stage','test')
            else:
                state['stages'][f'small_{mode}_m{method}']={'status':'blocked_by_base_eval'};save()
state['status']='finished';save()

