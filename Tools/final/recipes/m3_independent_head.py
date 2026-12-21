from pathlib import Path
import importlib.util,json,traceback
d=Path(__file__).resolve().parent; root=d.parents[2]
spec=importlib.util.spec_from_file_location('rcnn_additional',root/'Tools/run-angle-symmetry-rcnn.py')
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
states={}
for mode in ('non_grouped','grouped'):
 e=d/mode; n=e/'method3'; label='independent_head'
 try:
  base=n/'base/method3_final/frozen_selection.json'
  report=n/'small_validation_independent/native_validation.json'
  raw=e/'rcnn_raw/cache_manifest.json'
  r=m.read(report); tool=m.profile_tool(base)
  s=n/label/'frozen_selection.json'
  if not s.exists():
   if r['accepted']:tool.freeze(report,base,raw,s.parent)
   else:m.freeze_diagnostic(tool,report,base,raw,s.parent)
  c=m.read(s);f=Path(c['head_checkpoint']['path'])
  pick=Path((r['selected'] or r['diagnostic_best'])['checkpoint'])
  assert m.sha(f)==m.sha(pick) and 'transferred_method4' not in str(pick)
  test=tool.evaluate(s,n/(label+'_test'))
  x=m.read(test)
  assert x['status']=='complete'
  manifest=n/(label+'_test/dataset.json')
  if not manifest.exists():raise RuntimeError("missing test manifest")
  states[mode]=dict(status='complete',gate_passed=r['accepted'],selection=str(s),checkpoint_sha256=m.sha(f),manifest=str(manifest),receipt=str(test),epoch=c['selected_epoch'])
 except Exception:states[mode]=dict(status='failed',traceback=traceback.format_exc())
 (d/'m3_independent_head_status.json').write_text(json.dumps(states,indent=2),encoding='utf8')

