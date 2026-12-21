import datetime,hashlib,importlib.util,json,os,pathlib,socket,subprocess,sys,time,traceback
p=pathlib.Path(__file__).resolve().parents[3]; out=pathlib.Path(__file__).resolve().parent; t=p/'Tools';runs=out.parent
dev=runs/'development_20261112'; old=runs/'angle_symmetry_20261118'
sys.path.insert(0,str(p/'Implement'))
def read(f):return json.loads(f.read_text(encoding='utf-8-sig'))
def save(f,j):
 f.parent.mkdir(parents=True,exist_ok=True);a=f.with_suffix('.tmp');a.write_text(json.dumps(j,indent=2),encoding='utf-8')
 for _ in range(40):
  try:a.replace(f);return
  except PermissionError:time.sleep(.2)
 a.replace(f)
def stamp():return datetime.datetime.now().astimezone().isoformat()
def digest(f):
 with f.open('rb') as s:return hashlib.file_digest(s,'sha256').hexdigest()
def ready():
 try:
  with socket.create_connection(('127.0.0.1',8002),timeout=2):return True
 except OSError:return False
env={**os.environ,'OMP_NUM_THREADS':'4','MKL_NUM_THREADS':'4','OPENBLAS_NUM_THREADS':'4'}
def call(tag,*args):
 with (out/(tag+'.log')).open('a',encoding='utf8') as f:
  print(json.dumps(list(map(str,args))),file=f,flush=True)
  subprocess.run(list(map(str,args)),cwd=p,stdout=f,stderr=subprocess.STDOUT,env=env,check=True,creationflags=subprocess.CREATE_NO_WINDOW)
def py(tag,name,*args):call(tag,sys.executable,'-u',t/name,*args)
protocol=dev/'protocol.json'; j=read(protocol)
assert [len(j[k+'_volume_ids']) for k in ['train','validation','test']]==[60,20,20]
assert sum(len(set(j[a+'_volume_ids'])&set(j[b+'_volume_ids'])) for a,b in [('train','test'),('validation','test'),('train','validation')])==0
status_file=out/'training_status.json'
s={'pid':os.getpid(),'started':stamp(),'status':'running','source_protocol_sha256':digest(protocol),'stages':{}}
def stage(name,fn):
 s['stages'][name]={'status':'running','started':stamp()};save(status_file,s)
 try:r=fn();s['stages'][name].update(status='complete',outputs=r)
 except Exception:
  s['stages'][name].update(status='failed',traceback=traceback.format_exc())
 s['stages'][name]['ended']=stamp();save(status_file,s)
def fresh_m2():
 n=out/'non_grouped/method2/training'
 cache=dev/'method2/cache/cache.json'
 py('m2_train','develop-method2.py','train','--cache',cache,'--output',n,'--epochs','60','--patch-size','64','--positive-sampling','component')
 hist=n/'history.json';sel=n/'best.pt'; assert len(read(hist)['epochs'])==60
 return {'training_history':str(hist),'weights':str(sel),'weights_sha256':digest(sel),'initial_weights':'new initialization'}
def grouped_m2():
 n=out/'grouped/method2'
 py('m2_grouped','run-angle-symmetry-method2.py','run','--output',n,'--protocol',protocol,'--reference',old/'reference/reference.json')
 f=n/'frozen/frozen_selection.json'; hist=n/'training/history.json'; assert len(read(hist)['epochs'])==60
 return {'frozen_selection':str(f),'weights':read(f)['checkpoint'],'training_history':str(hist),'test_manifest':str(n/'test_export/dataset.json')}
def m1(mode):
 if not ready():
  engine=pathlib.Path(r'C:\Program Files\Neurocle\Neuro-T Engine\Neuro-T Engine.exe')
  if not engine.is_file():raise FileNotFoundError(engine)
  with (out/'neuro_engine.log').open('a',encoding='utf8') as f:
   subprocess.Popen([str(engine)],cwd=engine.parent,stdout=f,stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW)
 for _ in range(45):
  if ready():break
  time.sleep(2)
 if not ready():raise RuntimeError('Neuro-T Engine port 8002 did not open')
 exe=pathlib.Path(read(old/'method1/native_process.json')['executable'])
 cfg=read(old/'method1/native_config.json'); n=out/mode/'method1/native';cfg['output_directory']=str(n)
 if mode=='non_grouped':cfg.pop('angle_group_period_deg',None)
 f=out/'config'/f'{mode}_m1.json'; save(f,cfg)
 call(f'm1_{mode}',exe,f)
 latest=read(n/'latest.json'); manifest=pathlib.Path(latest['dataset_path'])
 if not manifest.is_absolute():manifest=n/manifest
 assert read(manifest)['status']=='complete'
 if mode=='grouped':
  n=n.parent
  py('m1_grouped_eval','evaluate-angle-symmetry-method1.py','--run',manifest.parent,'--protocol',protocol,'--reference',old/'reference/reference.json','--raw-audit',old/'rcnn_raw/normal_signal_audit.json','--output',n)
  return {'training_manifest':str(manifest),'frozen_selection':str(n/'selection/frozen_selection.json'),'test_manifest':str(n/'test_exports/dataset.json')}
 return {'training_manifest':str(manifest),'configuration':str(f)}
def rcnn(mode,n):
 ref=old/'reference/reference.json' if mode=='grouped' else dev/'normal_reference/reference.json'
 prior=None; receipts={}
 for src,label in [('fine_reference','base_v2'),('raw_roi_v3','base_v3')]:
  dest=out/mode/f'method{n}'/label;cfg=read(dev/f'configs/method_{n}_{src}.json')
  cfg['output_directory']=str(dest);cfg['normal_reference_path']=str(ref)
  a=cfg['training'];a['protocol_path']=str(protocol)
  for k in ['resume_checkpoint','initial_checkpoint','initial_checkpoint_sha256']:a.pop(k,None)
  if prior:a.update(initial_checkpoint=str(prior),initial_checkpoint_sha256=digest(prior))
  f=dest/'configuration.json';save(f,cfg);py(f'{mode}_m{n}_{label}','run-learning-method.py','--method',n,f)
  run=max(dest.glob('run_*'),key=lambda x:x.name);hist=run/'training/history.json'; w=run/'training/model.pt'
  assert read(run/'dataset.json')['status']=='trained' and len(read(hist)['epochs'])==a['epochs']
  rec={'run':str(run),'checkpoint':str(w),'checkpoint_sha256':digest(w),'configuration':str(f),'completed_epochs':a['epochs'],'start_weights':str(prior) if prior else 'ImageNet ResNet-50 only'}
  save(dest/'completed.json',rec);receipts[label]=rec;prior=w
 return receipts
save(status_file,s)
stage('m2_non_grouped',fresh_m2)
stage('m1_non_grouped',lambda:m1('non_grouped'))
stage('m1_grouped',lambda:m1('grouped'))
stage('m2_grouped',grouped_m2)
for mode in ('non_grouped','grouped'):
 for n in (3,4):stage(f'm{n}_{mode}',lambda mode=mode,n=n:rcnn(mode,n))
s.update(status='complete' if all(v['status']=='complete' for v in s['stages'].values()) else 'completed_with_failures',ended=stamp());save(status_file,s)

