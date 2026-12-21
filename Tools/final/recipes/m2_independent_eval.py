from pathlib import Path
import argparse, importlib.util, json, shutil, sys
here=Path(__file__).resolve().parent
root=here.parents[2]
script=root/'Tools/run-angle-symmetry-method2.py'
modpath=here/'m2_independent_runtime.py'
s=script.read_text(encoding='utf-8')
s=s.replace('ROOT = Path(__file__).resolve().parents[1]','ROOT = Path(__file__).resolve().parents[3]')
s=s.replace('ANGLE_PERIOD = 60.0','ANGLE_PERIOD = 360.0')
s=s.replace('.get("angle_period_deg") != ANGLE_PERIOD','.get("angle_period_deg", 360.0) != ANGLE_PERIOD')
s=s.replace('{str(phase): list(range(phase, 360, 60)) for phase in (0, 20, 40)}','{str(phase): [phase] for phase in range(0, 360, 20)}')
modpath.write_text(s, encoding='utf-8')
spec=importlib.util.spec_from_file_location('m2independent',modpath)
m=importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)
out=here/'non_grouped/method2'
args=argparse.Namespace(protocol=root/'Data/output/development_20261112/protocol.json', device='cpu')
source=out/'source'
if not source.exists():
    stage=out/'source_prepared'
    m.build_snapshot(stage)
    stage.replace(source)
sys.path.insert(0,str(source/'Implement'))
runtime=m.load_tool(source,'apply-method2-localization.py')
review_path=m.validation_review(args,out,runtime)
review=runtime.read_json(review_path)
val_dir=out/'validation_selection'
selection=out/'frozen/frozen_selection.json'
if not selection.exists():
    runtime.freeze(review_path,selection.parent,network_device=args.device)
threshold=review['selected_candidate']['source_raw_profile']['seed_threshold']
candidates=[]
for d in sorted(val_dir.glob('seed_*.json')):
    result=runtime.read_json(d)['result']
    match=next((i for i in review['tradeoffs'] if i['candidate']==result['candidate']),None)
    t=result['candidate']['source_raw_profile']['seed_threshold']
    if t>=threshold or match is None:
        continue
    center=match['additional_original_ellipsoid_center_matching']
    rec=center['by_diameter_mm']['2.0']
    candidates.append((rec['matched'],-center['fp'],result['strict_contour_iou07']['f1'],t,result,match))
if candidates:
    _,_,_,t,pick,middle=max(candidates,key=lambda c:c[:4])
    variant={**review,'selected_candidate':pick['candidate'],'selection_meets_volume_ba_gate':None,
             'selection_rule':'Only lower seed than primary; maximize VAL 2 mm center hits, then minimize VAL false centers, then maximize VAL strict contour F1.',
             'validation_metrics':{k:pick[k] for k in ('strict_contour_iou07','native_union_pixels','volume_presence','object_recall_by_nominal_diameter_mm')}}
    variant['validation_metrics']['additional_original_ellipsoid_center_matching']=middle['additional_original_ellipsoid_center_matching']
    vpath=val_dir/'sensitivity_candidate.json'
    runtime.write_json(vpath,variant)
    sens=out/'sensitivity/frozen_selection.json'
    if not sens.exists():
        runtime.freeze(vpath,sens.parent,network_device=args.device)
    print('Both VAL selections frozen before either fresh TEST:',threshold,t,flush=True)
else:
    sens=None
    print('No lower validated threshold; no distinct sensitivity arm.',flush=True)
for name,sel in [('quality',selection),('sensitivity',sens)]:
    if sel is None:
        continue
    fn=sel.parent/'frozen_test_evaluation.json'
    if not fn.exists():
        print(runtime.evaluate_frozen(sel,out/(name+'_test_export')),flush=True)
    else:
        receipt=runtime.read_json(fn)
        if receipt.get('selection_sha256')!=runtime.sha256(sel) or receipt.get('status')!='complete':
            raise ValueError(f'Unexpected existing report: {fn}')
print('M2 independent evaluation complete',flush=True)

