import json,pathlib,sys,importlib.util,traceback,subprocess,hashlib,time,os
o=pathlib.Path(__file__).resolve().parent
p=o.parents[2]; t=p/'Tools'; pp=o.parent/'development_20261112/protocol.json'
sys.path.insert(0,str(p/'Implement'))
def read(path):return json.loads(path.read_text(encoding='utf-8-sig'))
def write(path,x):
 path.parent.mkdir(parents=True,exist_ok=True)
 temp=path.with_suffix('.tmp');temp.write_text(json.dumps(x,ensure_ascii=False,indent=2),encoding='utf8');temp.replace(path)
def load(name,fn):
 spec=importlib.util.spec_from_file_location(name,t/fn); m=importlib.util.module_from_spec(spec);sys.modules[name]=m;spec.loader.exec_module(m);return m
def sha(f):
 with f.open('rb') as s:return hashlib.file_digest(s,'sha256').hexdigest()
def run(*args):subprocess.run([sys.executable,'-u',*map(str,args)],cwd=p,check=True,creationflags=subprocess.CREATE_NO_WINDOW)
stat=o/'report_evidence_status.json'
s={'pid':os.getpid(),'status':'running','cases':{}}
write(stat,s)
basic=('method1/test_exports','method2/quality_test_export','method3/test_base','method4/test_base')
sensitivity=('method1/test_exports','method2/sensitivity_test_export','method3/test','method4/test')
grouped=('method1/test_exports','method2/test_export','method3/test_base','method4/test_base')
groupedsmall=('method1/test_exports','method2/test_export','method3/test','method4/test')
cases={'basic':('non_grouped',basic),'sensitive':('non_grouped',sensitivity),'grouped':('grouped',grouped),'grouped_small':('grouped',groupedsmall)}
def ref(path):
 assert path.resolve().is_relative_to(o),path
 return {'path':str(path.resolve()),'sha256':sha(path)}
def entry(dir):
 source=dir/'dataset.json'; j=read(source)
 assert j['status']=='complete' and j['partition']=='test' and j['inference_gt_annotations_opened'] is False
 if 'frozen_selection' not in j:
  h=j['provenance']['selection']; j['frozen_selection']=h['path'];j['frozen_selection_sha256']=h['sha256']
  original=ref(source);j['original_export_receipt']=original
  source=dir/'dataset_report_adapter.json';write(source,j)
 f=pathlib.Path(j['frozen_selection']);f=f if f.is_absolute() else source.parent/f
 a=ref(f)
 assert a['sha256']==j['frozen_selection_sha256'] and len(j['groups'])==20
 selection=read(f)
 for k in ('normal_reference','refinement_reference'):
  h=selection.get(k)
  if isinstance(h,dict) and 'sha256' in h:assert sha(pathlib.Path(h['path']))==h['sha256']
 return source,a
def analyze(label,items):
 es=[entry(d) for d in items]; paths,records=map(list,zip(*es))
 rfile=o/'config'/f'registry_{label}.json'
 write(rfile,{'recommended':{str(n):str(n) for n in range(1,5)},'methods':{str(n):{'selection':r} for n,r in enumerate(records,1)}})
 compare=load('comparison','compare-improved-methods.py')
 center=load('center','apply-method2-localization.py')
 angle=load('angle','report-angle-symmetry.py')
 _,source,truth=compare.load_test_groups(pp)
 stats={}
 for n,path in enumerate(paths,1):
  _,ex,_=compare.load_export(path,pp,source,truth)
  a=angle.center_metrics(n,ex,path,truth,center.center_matches)
  hits={x['volume_id']:{m['truth_index'] for m in x['matches']} for x in a['volumes']}
  a['two_mm_cases']=[{'volume':key[0],'index':i,'hit':i in hits[key[0]]}
       for key,v in sorted(truth.items()) for i,w in enumerate(v['defects']) if w['diameter_mm']==2]
  a['manifest']=ref(path);a['selection']=records[n-1]
  stats[str(n)]=a
 write(o/f'center_{label}.json',stats)
 dest=o/f'final_gallery_{label}'
 if not (dest/'truth/truth_manifest.json').exists():
  run(t/'export-validation-gallery-truth.py','--protocol',pp,'--partition','test','--output',dest/'truth')
 if not (dest/'visualization_receipt.json').exists():
  run(t/'visualize-validation-methods.py','--protocol',pp,'--registry',rfile,'--partition','test','--output',dest,'--prediction-manifests',*paths,*(['--angle-period','60'] if label.startswith('grouped') else []))
 metrics=o/f'final_metrics_{label}'
 if not (metrics/'summary.json').exists():
  run(t/'compare-improved-methods.py','--protocol',pp,'--output',metrics,*[x for n,f in enumerate(paths,1) for x in (f'--method{n}-manifest',f)])
 results=read(metrics/'summary.json')
 for n,f in enumerate(paths,1):
  assert sha(f)==results['methods'][f'method{n}']['source_manifest_sha256']
  assert records[n-1]['sha256']==results['methods'][f'method{n}']['frozen_selection_sha256']
def eligible(d):
 try:
  j=read(d/'dataset.json');return j['status']=='complete'
 except (OSError,ValueError,KeyError):return False
def ready(label,dirs):
 if not all(map(eligible,dirs)):return False
 if label in ('basic','grouped'):
  state=read(o/'base_eval_status.json'); mode=cases[label][0]
  return all(state.get(f'{mode}_m{m}',{}).get('status')=='complete' for m in (3,4))
 state=read(o/'raw_small_status.json');mode=cases[label][0]
 return all(state.get('stages',{}).get(f'small_{mode}_m{m}',{}).get('status')=='complete' for m in (3,4))
for label in cases:s['cases'][label]={'status':'waiting'}
write(stat,s)
until=time.monotonic()+18*3600
while time.monotonic()<until:
 for label,(mode,routes) in cases.items():
  dirs=[o/mode/r for r in routes]
  if s['cases'][label]['status']!='waiting' or not ready(label,dirs):continue
  s['cases'][label]['status']='running';write(stat,s)
  try:analyze(label,dirs);s['cases'][label]['status']='complete'
  except Exception:s['cases'][label].update(status='failed',traceback=traceback.format_exc())
  write(stat,s)
 if not any(r['status']=='waiting' for r in s['cases'].values()):break
 try:
  if read(o/'raw_small_status.json').get('status') in ('finished','timed_out') and read(o/'base_eval_status.json').get('worker',{}).get('status') in ('complete','timed_out'):break
 except (OSError,ValueError):pass
 time.sleep(30)
for c in s['cases'].values():
 if c['status']=='waiting':c['status']='blocked_or_timed_out'
if s['cases']['sensitive']['status']=='complete':
 a=read(o/'center_sensitive.json');x=[{(v['volume'],v['index']):v['hit'] for v in a[str(m)]['two_mm_cases']} for m in (2,4)]
 assert x[0].keys()==x[1].keys()
 write(o/'paired_2mm.json',[dict(volume=k[0],index=k[1],m2_sensitivity=x[0][k],m4_small=x[1][k]) for k in sorted(x[0])])
s['status']='finished';write(stat,s)

