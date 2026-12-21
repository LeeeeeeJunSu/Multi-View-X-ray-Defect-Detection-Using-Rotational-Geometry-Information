"""합성 X-ray 시편의 중심과 투영을 다시 채점한다. Python 3.8 이상, 표준 라이브러리만 사용.

python -B -X utf8 recompute.py
파일 생성, 네트워크 접속, 모델 실행 없이 저장한 좌표와 픽셀 경계에서 시작한다.
"""
import collections
import csv
import hashlib
import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parent
DATA = ROOT / "data"


def check(ok, topic):
    if not ok:
        raise ValueError("자료 불일치 " + str(topic))


def read(name):
    return json.loads((DATA / name).read_text(encoding="utf-8-sig"))


def read_case_data():
    # 브라우저에서도 같은 자료를 연다. 스크립트 실행 없이 JSON 부분만 읽는다.
    content = (DATA / "objects.js").read_text(encoding="utf-8")
    marker = "window.XRAY="
    check(content.startswith(marker) and content.endswith(";"), "objects.js")
    return json.loads(content[len(marker):-1])


def match(candidates):
    # 중심은 반지름으로 나눈 거리가 짧은 순, 면적은 IoU가 큰 순이다.
    # 동률이면 정답과 예측의 저장 순서로 결정한다.
    chosen, used = {}, set()
    for _, i, j in sorted(candidates):
        if i not in chosen and j not in used:
            chosen[i] = j
            used.add(j)
    return chosen


def centers(gt, pred):
    edges = []
    for i, truth in enumerate(gt):
        for j, point in enumerate(pred):
            d = math.dist(truth["xyz"], point["xyz"])
            radius = truth["mm"] / 2
            if d <= radius:
                edges.append((d / radius, i, j))
    return match(edges)


def raster(loops):
    """픽셀 변을 따른 직각 다각형을 행 단위로 복원한다. 구멍도 보존한다."""
    rows = collections.defaultdict(list)
    for loop in loops:
        check(len(loop) >= 4, "경계점 수")
        for (x, y), (u, v) in zip(loop, loop[1:] + loop[:1]):
            check(0 <= x <= 256 and 0 <= y <= 256 and (x == u or y == v), "경계 좌표")
            if y == v:
                continue
            for line in range(min(y, v), max(y, v)):
                rows[line].append(x)
    pixels = set()
    for y, points in rows.items():
        points.sort()
        check(len(points) % 2 == 0, "열린 경계")
        for lo, hi in zip(points[::2], points[1::2]):
            pixels.update(range(y * 256 + lo, y * 256 + hi))
    return pixels


def bound(mask):
    x = [p % 256 for p in mask]
    y = [p // 256 for p in mask]
    return min(x), min(y), max(x) + 1, max(y) + 1


def rectangle(mask):
    if not mask:
        return set()
    l, t, r, b = bound(mask)
    return {y * 256 + x for y in range(t, b) for x in range(l, r)}


def score_view(truth, polygons, box):
    gt = [rectangle(m) if box else m for m in truth if m]
    pred = [raster(p) for p in polygons]
    pred = [rectangle(m) if box else m for m in pred if m]
    candidates = []
    for i, a in enumerate(gt):
        for j, b in enumerate(pred):
            iou = len(a & b) / len(a | b)
            if iou >= (0.50 if box else 0.70):
                candidates.append((-iou, i, j))
    tp = len(match(candidates))
    return tp, len(pred) - tp, len(gt) - tp


def f1(t):
    tp, fp, fn = t
    return 2 * tp / (2 * tp + fp + fn)


def project(pt, angle, cam):
    x, y, z = pt
    sn, cs = math.sin(math.radians(angle)), math.cos(math.radians(angle))
    factor = cam["entrance_sdd"] / (cam["sod"] - x * sn + y * cs)
    return (127.5 + (x * cs + y * sn) * factor / cam["pitch"][0],
            127.5 + z * factor / cam["pitch"][1])


def main():
    dataset, tables = read_case_data(), read("test.json")
    sel, history = read("selections.json"), read("training.json")
    case = dataset["cases"]
    codes = list(tables)
    check(dataset["scores"] == tables and len(codes) == 16, "16조건")
    check(dataset["val"] == {c: v["validation"] for c, v in sel["settings"].items()}, "검증표")
    train, val, test = [set(sel["splits"][s]["volumes"]) for s in ("train", "validation", "test")]
    check(len(train) == 60 and len(val) == len(test) == 20 and test == set(case), "시편 구분")
    check(len(train | val | test) == 100, "중복 시편")
    check(len(history) == 14 and sum(len(t["rows"]) for t in history.values()) == 560, "학습 이력")
    gt_maps, count = {}, collections.Counter()
    for key, row in case.items():
        file = ROOT / "viewer" / "images" / (key + ".png")
        check(hashlib.sha256(file.read_bytes()).hexdigest() == row["image_sha"], file.name)
        check(len(row["truth"]) == 18 and len(row["original_sha"]) == 18, "18방향")
        count.update(x["mm"] for x in row["gt"])
        gt_maps[key] = [[raster(p) for p in frame] for frame in row["truth"]]
        for v, frame in enumerate(gt_maps[key]):
            check(len(frame) == len(row["gt"]), (key, v))
            for i, shape in enumerate(frame):
                target = row["gt"][i]
                l, t, r, b = bound(shape)
                check([l, t, r, b] == target["bounds"][v], "정답 범위")
                u, w = project(target["xyz"], v * 20, dataset["camera"])
                check(max(abs((l+r)/2-u-.5), abs((t+b)/2-w-.5)) <= .65, "정답 투영")
    check(count == {2:18, 4:22, 6:12}, "시험 지름")
    with (DATA / "scores.csv").open(encoding="utf-8-sig", newline="") as f:
        values = {r[0]:r for r in list(csv.reader(f))[1:]}
    with (DATA / "pore_matches.csv").open(encoding="utf-8-sig", newline="") as f:
        pairs = {r[0]:r for r in list(csv.reader(f))[1:]}
    check(len(values) == 16 and len(pairs) == 52, "CSV")
    matches = {}
    print("조건  시편     2 mm      중심 TP/FP/FN   F1       투영 TP/FP/FN   F1")
    for idx, code in enumerate(codes):
        ref = tables[code]
        ci, pi = [0, 0, 0], [0, 0, 0]
        presence = [0, 0, 0, 0]
        hits = collections.Counter()
        for key, specimen in case.items():
            gt, out = specimen["gt"], specimen["out"][code]
            pred = out["objects"]
            pairs3d = centers(gt, pred)
            matches[key,code] = pairs3d
            n = len(pairs3d)
            check({str(i):j for i,j in pairs3d.items()} == {i:x[0] for i,x in out["pairs"].items()}, (key,code,"중심 대응"))
            for i, obj in enumerate(gt):
                val_csv = pairs[key + "-" + str(i).zfill(2)][idx+2]
                if i in pairs3d:
                    hits[obj["mm"]] += 1
                    distance = math.dist(obj["xyz"], pred[pairs3d[i]]["xyz"])
                    check(abs(distance-out["pairs"][str(i)][1]) <= 1e-6 and abs(distance-float(val_csv)) <= 1e-6, "거리")
                else:
                    check(val_csv == "미검출", "미검출")
            cn = [n, len(pred)-n, len(gt)-n]
            check(out["centers"] == cn, "시편별 중심")
            ci = [a+b for a,b in zip(ci, cn)]
            found = False
            check(len(out["projected"]) == 18, "예측 시점")
            for v, polygons in enumerate(out["projected"]):
                tp, fp, fn = score_view(gt_maps[key][v], polygons, code[-1] == "3")
                found = found or tp+fp > 0
                check(out["projection"][v] == [tp, fp, fn], (key, v, code, "투영"))
                pi = [pi[0]+tp, pi[1]+fp, pi[2]+fn]
            check(found == out["visible"], "시편 판정")
            presence[{(True,True):0,(False,True):1,(True,False):2,(False,False):3}[bool(gt),found]] += 1
        by_mm = [hits[d] for d in (2, 4, 6)]
        correct = presence[0]+presence[3]
        check(presence == ref["presence"] and correct == ref["correct"], "시편 합계")
        check(ci == ref["center"] and pi == ref["projection"] and by_mm == ref["by_mm"], "검출 합계")
        check(abs(f1(ci)-ref["center_f1"]) < 1e-10 and abs(f1(pi)-ref["proj_f1"]) < 1e-10, "F1")
        line = values[code]
        check([int(x) for x in line[1:8]] == [correct, *by_mm, *ci] and list(map(int,line[10:13])) == pi, "CSV 합계")
        check(abs(float(line[8])-f1(ci)) < 1e-6 and abs(float(line[13])-f1(pi)) < 1e-6, "CSV F1")
        print(f"{code}   {correct}/20   {by_mm[0]:2d}/18      {ci[0]:2d}/{ci[1]:2d}/{ci[2]:2d}      {f1(ci):.3f}    {pi[0]:3d}/{pi[1]:3d}/{pi[2]:3d}     {f1(pi):.3f}")
    for pair, expected in read("transitions.json").items():
        a,b = pair.split("_")
        for size, target in expected.items():
            result = dict(both=0, gained=0, lost=0, neither=0)
            for key, specimen in case.items():
                for i, gt in enumerate(specimen["gt"]):
                    if int(size) != gt["mm"]:
                        continue
                    before, after = i in matches[key,a], i in matches[key,b]
                    result[("neither","gained","lost","both")[2*before+after]] += 1
            check(result == target, ("변화",pair,size))
    print("일치. 시편 20개, 기공 52개, 정답 투영 936개, 16조건의 시점별 결과 5,760개")
    print("M3은 박스 IoU 0.50, M1과 M2 및 M4는 윤곽 IoU 0.70을 적용했습니다.")


if __name__ == "__main__":
    main()
