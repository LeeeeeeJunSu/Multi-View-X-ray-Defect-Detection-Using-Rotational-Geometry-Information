"""Report two independently frozen M2 operating points without recalibration."""
from pathlib import Path
import argparse
import hashlib
import sys

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/"Implement"))
from multiview_rcnn.dataset import read_json,write_json


def asset(path):return {"path":str(path),"sha256":hashlib.sha256(path.read_bytes()).hexdigest()}


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--directory",type=Path,default=ROOT/"Data/output/development_20261112")
    args=parser.parse_args();directory=args.directory.resolve();rows=[];selections=[]
    for folder,label in (("method2_v3","Primary"),("method2_sensitivity","Sensitivity")):
        selection_path=directory/folder/"frozen_selection.json";report_path=directory/folder/"frozen_test_evaluation.json"
        selection=read_json(selection_path);report=read_json(report_path)
        if report.get("status")!="complete" or report["selection_sha256"]!=asset(selection_path)["sha256"]:
            raise ValueError("Both operating points require completed matching frozen TEST reports")
        metrics=report["metrics"];center=metrics["additional_original_ellipsoid_center_matching"]
        small=center["by_diameter_mm"]["2.0"]
        normal_fp=sum(v["additional_original_ellipsoid_center_matching"]["fp"] for v in report["volumes"] if not v["has_defect"])
        rows.append({"label":label,"report":asset(report_path),"selection":asset(selection_path),
                     "center":center,"small_hits":small["matched"],"small_truth":small["truth"],
                     "small_recall":small["matched"]/small["truth"],"normal_center_fp":normal_fp,
                     "volume_count":len(report["volumes"]),"truth_objects":center["tp"]+center["fn"],
                     "strict_f1":metrics["strict_contour_iou07"]["f1"],"native_dice":metrics["native_union_pixels"]["dice"],
                     "volume_ba":metrics["volume_presence"]["balanced_accuracy"],"protocol_sha256":report["protocol_sha256"]})
        selections.append(selection)
    if (rows[0]["protocol_sha256"]!=rows[1]["protocol_sha256"] or rows[0]["small_truth"]!=rows[1]["small_truth"]
            or rows[0]["truth_objects"]!=rows[1]["truth_objects"] or rows[0]["volume_count"]!=rows[1]["volume_count"]):
        raise ValueError("Operating-point TEST cohorts differ")
    expected=dict(selections[0]["profile"]);expected["seed_threshold"]=.2
    if selections[0]["profile"]["seed_threshold"]!=.5 or selections[1]["profile"]!=expected:
        raise ValueError("Only the approved SEG proposal seed may differ")
    if selections[0]["checkpoint"]!=selections[1]["checkpoint"]:
        raise ValueError("Operating points do not use the same checkpoint")
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    output=directory/"reports";output.mkdir(exist_ok=True)
    fig,axes=plt.subplots(2,2,figsize=(10,7),constrained_layout=True)
    panels=(("2 mm original-ellipsoid center recall",lambda r:r["small_recall"]),
            ("All-size center precision",lambda r:r["center"]["precision"]),
            ("All-size center recall",lambda r:r["center"]["recall"]),
            ("Strict contour F1 (IoU >= 0.7)",lambda r:r["strict_f1"]))
    for ax,(title,value) in zip(axes.flat,panels):
        bars=ax.bar([r["label"] for r in rows],[value(r) for r in rows],color=("#3f78ad","#dc9237"),width=.55)
        ax.bar_label(bars,labels=[f"{value(r):.3f}" for r in rows],padding=4)
        ax.set(title=title,ylim=(0,1.12));ax.grid(axis="y",alpha=.2);ax.set_axisbelow(True)
        ax.spines[["top","right"]].set_visible(False)
    fig.suptitle("Method 2: frozen quality / small-defect sensitivity tradeoff\n"
                 f"Same TEST{rows[0]['volume_count']} / {rows[0]['truth_objects']} defects; 2 mm centers {rows[0]['small_hits']}/{rows[0]['small_truth']} -> {rows[1]['small_hits']}/{rows[1]['small_truth']}\n"
                 "Known prior TEST exposure; parameters selected on VALIDATION only",fontsize=12)
    for suffix in ("png","svg"):fig.savefig(output/f"method2_operating_modes.{suffix}",dpi=180)
    plt.close(fig)
    write_json(output/"method2_operating_modes.json",{"status":"complete","profile_difference":{"seed_threshold":[.5,.2]},"modes":rows,
        "primary_recommendation_unchanged":True,"no_test_tuning":True,"test_is_new_blind_cohort":False})
    text=["# 메소드 2: 기본 / 작은 결함 민감도 모드", "",
          "같은 모델을 사용하고 SEG 후보 임계값만 검증에서 고정한 0.5와 0.2로 구분했다. 각각 설정을 동결한 뒤 동일한 TEST 20개를 평가했으며, 시험 결과로 다시 조정하지 않았다. 기존에 확인한 시험 자료이므로 새 외부 비공개 시험은 아니다.","",
          "| 지표 | 기본 | 민감도 |","|---|---:|---:|"]
    for label,fn in (("2mm 중심 검출",lambda r:f"{r['small_hits']}/{r['small_truth']}"),
                     ("전체 중심 TP / FP / FN",lambda r:f"{r['center']['tp']} / {r['center']['fp']} / {r['center']['fn']}"),
                     ("전체 중심 정밀도",lambda r:f"{r['center']['precision']:.4f}"),
                     ("전체 중심 재현율",lambda r:f"{r['center']['recall']:.4f}"),
                     ("전체 중심 F1",lambda r:f"{r['center']['f1']:.4f}"),
                     ("정상 볼륨의 오검출 객체",lambda r:str(r["normal_center_fp"])),
                     ("엄격 contour F1",lambda r:f"{r['strict_f1']:.4f}"),
                     ("Native 전경 Dice",lambda r:f"{r['native_dice']:.4f}")):
        text.append(f"| {label} | {fn(rows[0])} | {fn(rows[1])} |")
    text.extend(("","중심 지표는 예측 중심이 원래 GT 타원체 안에 있는 경우의 일대일 매칭이다. 엄격한 contour 지표와 구분한다. 민감도 모드는 작은 결함을 더 찾는 대신 오검출 객체가 늘어난다. 기본 추천 설정과 네 방법의 주 비교는 유지한다.","",
        "```powershell","python Tools/run-improved-method.py --method 2 --output Data/output/applied_method2_quality",
        "python Tools/run-improved-method.py --method 2 --sensitivity --output Data/output/applied_method2_sensitivity","```","",
        f"![기본과 민감도 비교]({(output/'method2_operating_modes.png').as_posix()})",""))
    (output/"method2_operating_modes.md").write_text("\n".join(text),encoding="utf-8")
    report=output/"final_report.md";link=f"[메소드 2 작은 결함 민감도 비교]({(output/'method2_operating_modes.md').as_posix()})"
    if report.exists() and link not in report.read_text(encoding="utf-8"):
        with report.open("a",encoding="utf-8") as stream:stream.write("\n"+link+"\n")
    print(output/"method2_operating_modes.md")
    for row in rows:print(row["label"],row["small_hits"],row["small_truth"],row["center"])


if __name__=="__main__":main()
