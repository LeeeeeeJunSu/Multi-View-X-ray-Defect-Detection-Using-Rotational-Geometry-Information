from pathlib import Path
import time,json,traceback
d=Path(__file__).resolve().parent
s=(d/'build_report_evidence.py').read_text(encoding='utf-8-sig')
s=s.split('for label in cases:s[',1)[0].replace("stat=o/'report_evidence_status.json'","stat=o/'grouped_full_evidence_status.json'")
head=d/'_grouped_full_evidence_source.py';head.write_text(s,encoding='utf8')
exec(compile(s,str(head),'exec'),globals())
deadline=time.monotonic()+7200
try:
 while time.monotonic()<deadline:
  try:q=read(d/'grouped_m2_sensitivity_status.json')
  except (OSError,ValueError):q={}
  if q.get('status')=='complete':break
  if q.get('status')=='failed':raise RuntimeError(q.get('traceback'))
  time.sleep(10)
 else:raise TimeoutError()
 label='grouped_full'
 routes=('method1/test_exports','method2/sensitivity_test_export','method3/test','method4/test')
 analyze(label,[d/'grouped'/r for r in routes])
 s.update(status='complete');write(stat,s)
except Exception:
 s.update(status='failed',traceback=traceback.format_exc());write(stat,s);raise

