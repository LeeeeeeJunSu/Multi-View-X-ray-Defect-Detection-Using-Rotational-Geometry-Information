import json,pathlib,sys,os,time,traceback,subprocess,importlib.util,hashlib
o=pathlib.Path(__file__).resolve().parent;r=o.parents[2];t=r/'Tools'
sys.path.insert(0,str(r/'Implement'))
def load(n, f):
 s=importlib.util.spec_from_file_location(n,t/f);m=importlib.util.module_from_spec(s);sys.modules[n]=m;s.loader.exec_module(m);return m
def read(f):return json.loads(f.read_text(encoding='utf-8-sig'))
def sha(f):return hashlib.file_digest(f.open('rb'),'sha256').hexdigest()
def cli(f,*a):subprocess.run([sys.executable,'-u',str(t/f),*map(str,a)],cwd=r,check=True,creationflags=subprocess.CREATE_NO_WINDOW)
records={};stat=o/'base_eval_status.json'
def save():stat.write_text(json.dumps(records,indent=2),encoding='utf8')
def stage(name,fn):
 records[name]={'status':'running'};save()
 try:records[name].update(status='complete',result=fn())
 except Exception:records[name].update(status='failed',traceback=traceback.format_exc())
 save()
records['worker']={'pid':os.getpid(),'status':'waiting_for_training'};save()
deadline=time.monotonic()+16*3600
while time.monotonic()<deadline:
 try:
  if read(o/'training_status.json')['status']!='running':break
 except (OSError,ValueError):pass
 time.sleep(20)
else:
 records['worker']['status']='timed_out';save();sys.exit(1)
records['worker']['status']='running';save()
spec=load('report_rcnn','run-angle-symmetry-rcnn.py')
def base(mode,n):
 e=o/mode
 rec=read(e/f'method{n}/base_v3/completed.json')
 src=pathlib.Path(rec['checkpoint'])
 assert src.is_relative_to(e) and sha(src)==rec['checkpoint_sha256']
 f,_=spec.calibrate_base(e,n)
 sel=read(f)
 assert pathlib.Path(sel['source_selected_checkpoint']).resolve().is_relative_to(e)
 dest=e/f'method{n}/test_base'
 cli('apply-rcnn-profile.py','--selection',f,'--selection-sha256',sha(f),'--output',dest)
 manifest=dest/'dataset.json'
 j=read(manifest);assert j['status']=='complete' and len(j['groups'])==20
 assert j['provenance']['selection']['sha256']==sha(f)
 return {'selection':str(f),'model_sha256':sel['checkpoint_sha256'],'manifest':str(manifest),'train_run':rec['run']}
for mode in ['non_grouped','grouped']:
 for n in (3,4):stage(f'{mode}_m{n}',lambda n=n,mode=mode:base(mode,n))
records['worker']['status']='complete';save()

