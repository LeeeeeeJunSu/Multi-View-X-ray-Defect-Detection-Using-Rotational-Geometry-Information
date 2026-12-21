from pathlib import Path
import argparse, importlib.util, sys
here=Path(__file__).resolve().parent
root=here.parents[2]
sys.path.insert(0,str(root/'Implement'))
def load(name,p):
    spec=importlib.util.spec_from_file_location(name,p)
    m=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m
out=here/'non_grouped/method1'
protocol=root/'Data/output/development_20261112/protocol.json'
reference=protocol.parent/'normal_reference/reference.json'
prep=load('raw_prep',root/'Tools/prepare-angle-symmetry-rcnn-proposals.py')
prep.torch.set_num_threads(4)
prot,groups,_=prep.load_development_groups(protocol)
ref=prep.NormalReference(reference)
normal=[g for g in groups if g['split']=='train' and not g['defects']]
assert {g['volume_id'] for g in normal}==set(ref.metadata['normal_training_volume_ids'])
assert not (set(prot['test_volume_ids']) & {g['volume_id'] for g in normal})
audit=out/'training_raw_calibration/normal_signal_audit.json'
audit.parent.mkdir(exist_ok=True)
if not audit.exists():
    records=[]
    for group in normal:
        dest=audit.parent/group['volume_id']/('photons_'+str(group['photons']))
        dest.mkdir(exist_ok=True,parents=True)
        records.append(prep.build_statistics(group,ref,'cpu',dest))
        print('M1 TRAIN-normal audit:',len(records),len(normal),flush=True)
    prep.calibrate_training_normals(records,prep.sha256(protocol),prep.sha256(reference),audit)
dfile=next((out/'native').glob('run_*/dataset.json'))
m=(root/'Tools/evaluate-angle-symmetry-method1.py').read_text(encoding='utf-8')
m=m.replace('ROOT = Path(__file__).resolve().parents[1]','ROOT = Path(__file__).resolve().parents[3]')
m=m.replace('report["angle_group_period_deg"] != 60','report["angle_group_period_deg"] != 360')
m=m.replace('len(report["models"]) != 3 or {g["gantry_angle_deg"] for g in report["models"]} != {0, 20, 40}',
            'len(report["models"]) != 18 or {g["gantry_angle_deg"] for g in report["models"]} != set(range(0,360,20))')
m=m.replace('range(int(model["gantry_angle_deg"]), 360, 60)','[int(model["gantry_angle_deg"])]')
m=m.replace('view["gantry_angle_deg"] % 60','view["gantry_angle_deg"] % 360').replace('"angle_group_period_deg": 60','"angle_group_period_deg": 360')
m=m.replace('grouped','independent-angle').replace('0, 20 and 40-degree model groups','18 independent angle models').replace('A completed 60-degree independent-angle ANC','A completed 360-degree independent-angle ANC')
path=here/'m1_independent_runtime.py'
path.write_text(m,encoding='utf-8')
evalm=load('m1_eval',path)
app=evalm.load_method1_tools()
selection=out/'selection/frozen_selection.json'
args=argparse.Namespace(output=out,run=dfile.parent,protocol=protocol,reference=reference,raw_audit=audit)
if not selection.exists():
    selection=evalm.freeze(args,app)
if not (out/'validation_exports/dataset.json').exists():
    app.FrozenLocalizer(selection).export(out/'validation_exports','validation')
print(app.evaluate_frozen(selection,out/'test_exports'),flush=True)
print('M1 independent evaluation complete.',flush=True)

