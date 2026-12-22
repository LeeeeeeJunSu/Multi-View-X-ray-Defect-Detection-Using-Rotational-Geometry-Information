"""합성 X-ray 시편의 중심과 투영을 다시 채점한다. Python 3.8 이상, 표준 라이브러리만 사용.

python -B -X utf8 recompute.py
파일 생성, 네트워크 접속, 모델 실행 없이 저장한 좌표와 픽셀 경계에서 시작한다.
"""
import collections
import hashlib
import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parent
DATA = ROOT / "data"


def check(ok, topic):
    if not ok:
        raise ValueError("자료 불일치 " + str(topic))


# 중복 표를 배포하지 않고, 원래 시험 점수표와 거리표의 데이터 행을 대조한다.
# 두 표 모두 머리글을 제외하고 행 구분을 LF로 통일한 UTF-8 본문의 SHA-256이다.
SCORES_SHA256 = "278fcd6c9fcc275115c8fe71accdd35f9a498c1a8ab90703b2e81ac9bb24e2fe"
PAIRS_SHA256 = "dfa4f601576c82cf868f8ae43a91c3c0126133d581ccbc44901dd2cd0c257715"
RESULTS_SHA256 = "3037389927cbcc7d0a2760df181b4d95fb27e2ad84fc615a74c82f49a2b47497"


def check_rows(rows, expected, name):
    lines = [",".join(map(str, row)) for row in rows]
    actual = hashlib.sha256("\n".join(lines).encode("utf-8")).hexdigest()
    check(actual == expected, name)


def read_case_data():
    # 뷰어와 같은 파일을 읽되 자바스크립트는 실행하지 않는다.
    raw = (DATA / "results.js").read_bytes()
    check(hashlib.sha256(raw).hexdigest() == RESULTS_SHA256, "결과·설정 파일")
    content = raw.decode("utf-8")
    marker = "window.XRAY="
    check(content.startswith(marker) and content.endswith(";"), "results.js")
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
    dataset = read_case_data()
    tables, sel = dataset["scores"], dataset["selection"]
    case = dataset["cases"]
    codes = list(tables)
    check(len(codes) == 16 and set(codes) == set(sel["settings"]) == set(dataset["val"]), "16조건")
    for c in codes:
        v = dataset["val"][c]
        check(sum(v["by_mm"]) == v["center"][0] == 61 - v["center"][2], (c, "검증표"))
        check(abs(f1(v["center"]) - v["center_f1"]) < 1e-10, (c, "검증 F1"))
    layout = dataset["atlas"]
    image = (DATA / "views.webp").read_bytes()
    check(hashlib.sha256(image).hexdigest() == layout["sha256"], "영상 파일")
    check(image[:4] == b"RIFF" and image[8:16] == b"WEBPVP8L", "무손실 WebP")
    check(sorted(s["slot"] for s in case.values()) == list(range(20)), "시편별 영상 위치")
    train, val, test = [set(sel["splits"][s]["volumes"]) for s in ("train", "validation", "test")]
    check(len(train) == 60 and len(val) == len(test) == 20 and test == set(case), "시편 구분")
    check(len(train | val | test) == 100, "중복 시편")
    gt_maps, count = {}, collections.Counter()
    for key, row in case.items():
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
    scores = []
    # 시험 기공별 행에 조건 순서대로 판정과 거리를 누적한다.
    distances = {(k, i): [f"{k}-{i:02d}", g["mm"]]
                 for k, sample in case.items() for i, g in enumerate(sample["gt"])}
    check(len(distances) == 52, "기공별 거리")
    matches = {}
    print("조건  시편     2 mm      중심 TP/FP/FN   F1       투영 TP/FP/FN   F1")
    for code in codes:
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
                if i in pairs3d:
                    hits[obj["mm"]] += 1
                    distance = math.dist(obj["xyz"], pred[pairs3d[i]]["xyz"])
                    saved = out["pairs"][str(i)][1]
                    check(abs(distance - saved) <= 1e-6, "거리")
                    distances[key, i].append(f"{saved:.6f}")
                else:
                    distances[key, i].append("미검출")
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
        metric = "박스 0.50" if code[-1] == "3" else "윤곽 0.70"
        scores.append([code, correct, *by_mm, *ci, f"{f1(ci):.6f}",
                       metric, *pi, f"{f1(pi):.6f}"])
        print(f"{code}   {correct}/20   {by_mm[0]:2d}/18      {ci[0]:2d}/{ci[1]:2d}/{ci[2]:2d}      {f1(ci):.3f}    {pi[0]:3d}/{pi[1]:3d}/{pi[2]:3d}     {f1(pi):.3f}")
    check_rows(scores, SCORES_SHA256, "시험 점수표")
    check_rows(distances.values(), PAIRS_SHA256, "조건별 거리표")
    for pair, expected in dataset["transitions"].items():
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
