from pathlib import Path
import json,sys,importlib.util,traceback
d=Path(__file__).resolve().parent;root=d.parents[2]
out=d/'grouped/method2'
src=out/'source'
sys.path.insert(0,str(src/'Implement'))
sp=importlib.util.spec_from_file_location('grouped_m2_runtime',src/'Tools/apply-method2-localization.py')
m=importlib.util.module_from_spec(sp);sp.loader.exec_module(m)
p=d/'grouped_m2_sensitivity_status.json'
def status(s,**extra):
 t=p.with_suffix('.tmp'); t.write_text(json.dumps(dict(status=s,**extra),indent=2),encoding='utf8');t.replace(p)
status('running')
try:
 review=m.read_json(out/'validation_selection/review_candidate.json')
 original=m.read_json(out/'frozen/frozen_selection.json')
 q=original['profile']['seed_threshold']
 cand=[]
 for f in (out/'validation_selection').glob('seed_*.json'):
  item=m.read_json(f)
  assert item['source_artifacts_sha256']==review['source_artifacts_sha256']
  r=item['result']; c=r['candidate']
  t=c['source_raw_profile']['seed_threshold']
  if t>=q: continue
  e=next(x for x in review['tradeoffs'] if x['candidate']==c)
  n=e['additional_original_ellipsoid_center_matching']
  cand.append((n['by_diameter_mm']['2.0']['matched'],-n['fp'],r['strict_contour_iou07']['f1'],t,e,r))
 assert cand
 _,_,_,t,e,r=max(cand,key=lambda k:k[:4])
 selected={**review,'selected_candidate':r['candidate'],'selection_meets_volume_ba_gate':None,
 'selection_rule':'Only lower seed than primary; maximize VAL 2 mm center hits, then minimize VAL false centers, then maximize VAL strict contour F1.',
 'validation_metrics':{k:r[k] for k in ('strict_contour_iou07','native_union_pixels','volume_presence','object_recall_by_nominal_diameter_mm')}}
 selected['validation_metrics']['additional_original_ellipsoid_center_matching']=e['additional_original_ellipsoid_center_matching']
 rev=out/'validation_selection/grouped_sensitivity_candidate.json'; m.write_json(rev,selected)
 target=out/'sensitivity/frozen_selection.json'
 if not target.exists(): m.freeze(rev,target.parent,network_device='cuda')
 frozen=m.read_json(target)
 assert frozen['checkpoint']['sha256']==original['checkpoint']['sha256'] and frozen['profile']['seed_threshold']==t
 assert {k for k in frozen['profile'] if frozen['profile'][k]!=original['profile'][k]}=={'seed_threshold'}
 status('selected',primary=q,sensitivity=t,example_source='validation only',epoch=review['checkpoint_epoch'])
 r=m.evaluate_frozen(target,out/'sensitivity_test_export')
 j=m.read_json(r)
 assert j['status']=='complete' and j['selection_sha256']==m.sha256(target) and len(j['volumes'])==20
 status('complete',primary=q,sensitivity=t,epoch=review['checkpoint_epoch'],selection_sha256=m.sha256(target),test_receipt=str(r))
except Exception:
 status('failed',traceback=traceback.format_exc());raise

