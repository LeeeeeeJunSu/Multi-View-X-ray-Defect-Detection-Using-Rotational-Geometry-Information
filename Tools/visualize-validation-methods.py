"""Render all frozen evaluation predictions without changing models or thresholds."""
from __future__ import annotations
import argparse
import datetime
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy import ndimage

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'Implement'))
from multiview_rcnn.evaluation import evaluate_instances, evaluate_bounding_boxes, aggregate_evaluations


def read(path):
    return json.loads(Path(path).read_text(encoding='utf-8-sig'))


def sha(path):
    h = hashlib.sha256()
    with Path(path).open('rb') as f:
        for block in iter(lambda: f.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()


def load_module(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    sys.modules[name] = module
    spec.loader.exec_module(module)
    return module


def native_mask(path, shape):
    a = np.array(Image.open(path))
    if a.shape != shape or not np.isin(a, [0, 255]).all():
        raise ValueError(f'Expected unchanged native binary mask: {path}')
    return a.astype(bool)


def overlay(mask, color):
    mask = np.asarray(mask, dtype=bool)
    rgba = np.zeros((*mask.shape, 4), np.uint8)
    edge = mask & ~ndimage.binary_erosion(mask, border_value=0)
    rgba[mask] = (*color, 95)
    rgba[edge] = (*color, 255)
    return Image.fromarray(rgba)


def small_previews(dataset, out):
    """Show every physical 2mm ground truth at a fixed angle, with identical crops."""
    cases = []
    partition = dataset['partition']
    for group in dataset['groups']:
        view = next(v for v in group['views'] if v['view_index'] == 0)
        for marker in view['markers']:
            if float(marker['size_mm']) == 2:
                cases.append((group, view, marker))
    font = ImageFont.truetype('C:/Windows/Fonts/segoeui.ttf', 15)
    small = ImageFont.truetype('C:/Windows/Fonts/segoeui.ttf', 13)
    tile, pad, row_height = 192, 10, 234
    pages = []
    for start in range(0, len(cases), 10):
        batch = cases[start:start+10]
        sheet = Image.new('RGB', (5 * (tile + pad) + pad, 86 + row_height * len(batch)), '#f0f2ef')
        draw = ImageDraw.Draw(sheet)
        draw.text((pad, 9), f'{partition.upper()} 2mm / {start+1}–{start+len(batch)} of {len(cases)} / view 0', font=font, fill='#172824')
        draw.text((pad, 32), 'Same32x32 native crop / cyan:GT / orange:prediction / lime:pixel overlap', font=small, fill='#172824')
        for col, name in enumerate(('GT', 'Method1', 'Method2', 'Method3 +small', 'Method4 +small')):
            draw.text((pad+col*(tile+pad), 59), name, font=font, fill='#172824')
        for row, (group, view, marker) in enumerate(batch):
            x0, y0, x1, y1 = marker['bbox']
            left = max(0, min(224, int(round((x0+x1)/2-16))))
            top = max(0, min(224, int(round((y0+y1)/2-16))))
            crop = (left, top, left+32, top+32)
            base = Image.open(out / view['image']).convert('RGBA')
            y = 86 + row*row_height
            draw.text((pad, y), f'{group["volume_id"]} / GT{marker["id"]} / native crop x{left}:{left+32}, y{top}:{top+32}', font=small, fill='#172824')
            for col in range(5):
                rendered = base.copy()
                if col:
                    rendered = Image.alpha_composite(rendered, Image.open(out/view['methods'][str(col)]['overlay']).convert('RGBA'))
                rendered = Image.alpha_composite(rendered, Image.open(out/view['gt']).convert('RGBA'))
                if col:
                    rendered = Image.alpha_composite(rendered, Image.open(out/view['methods'][str(col)]['overlap']).convert('RGBA'))
                rendered = rendered.crop(crop).resize((tile, tile), Image.Resampling.NEAREST)
                sheet.paste(rendered.convert('RGB'), (pad+col*(tile+pad), y+25))
        filename = f'{partition}_2mm_crops_{start//10+1}.png'
        sheet.save(out / filename)
        pages.append((filename, start + 1, start + len(batch)))
    return pages


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, default=ROOT / 'Data/output/validation_visualization_20261112')
    parser.add_argument('--protocol', type=Path, default=ROOT / 'Data/output/development_20261112/protocol.json')
    parser.add_argument('--registry', type=Path)
    parser.add_argument('--prediction-manifests', type=Path, nargs=4, metavar='MANIFEST')
    parser.add_argument('--partition', choices=('validation', 'test'), default='validation')
    parser.add_argument('--angle-period', type=int, choices=(60,))
    args = parser.parse_args()
    out = args.output.resolve()
    partition = args.partition
    protocol_path = args.protocol.resolve()
    protocol = read(protocol_path)
    protocol_sha = sha(protocol_path)
    registry_path = (args.registry or protocol_path.parent / 'improved_methods.json').resolve()
    registry = read(registry_path)
    truth_path = out / 'truth/truth_manifest.json'
    truth = read(truth_path)
    if truth['status'] != 'complete' or truth['partition'] != partition:
        raise ValueError('Truth export must be complete and use the selected partition')
    if truth['protocol_sha256'] != protocol_sha:
        raise ValueError('Truth protocol SHA differs')
    truth_groups = {(g['volume_id'], int(g['photons'])): g for g in truth['groups']}
    if {k[0] for k in truth_groups} != set(protocol[f'{partition}_volume_ids']) or len(truth_groups) != 20:
        raise ValueError('Visualization must contain the exact frozen partition')
    tool = load_module('validation_native_comparison', ROOT / 'Tools/compare-improved-methods.py')
    manifests, exports, provenance = {}, {}, {}
    for method in range(1, 5):
        path = (args.prediction_manifests[method - 1].resolve() if args.prediction_manifests else
                out / f'predictions/method{method}/dataset.json')
        data = read(path)
        key = registry['recommended'][str(method)]
        selected = registry['methods'][key]['selection']
        selection_path = registry_path.parent / selected['path']
        if data['status'] != 'complete' or data['partition'] != partition:
            raise ValueError(f'Method{method}: incomplete predictions or partition mismatch')
        if data['frozen_selection_sha256'] != selected['sha256'] or sha(selection_path) != selected['sha256']:
            raise ValueError(f'Method{method}: predictions differ from the registered frozen model')
        selection = read(selection_path)
        if selection.get('protocol_sha256', selection.get('input_contract', {}).get('protocol_sha256')) != protocol_sha:
            raise ValueError('Prediction profile protocol differs')
        if data.get('inference_gt_annotations_opened') is not False:
            raise ValueError('GT must not be consumed by prediction')
        groups = {(g['volume_id'], int(g['photons'])): g for g in data['groups']}
        if groups.keys() != truth_groups.keys() or any(g['status'] != 'complete' for g in groups.values()):
            raise ValueError('Prediction cohort mismatch')
        manifests[method], exports[method] = path, groups
        provenance[str(method)] = {'profile': key, 'manifest': str(path), 'sha256': sha(path), 'selection': selected}
    assets = out / 'gallery_assets'
    assets.mkdir(exist_ok=True)
    def web(path):
        path = Path(path)
        if not path.is_absolute():
            path = truth_path.parent / path
        return os.path.relpath(path, out).replace('\\', '/')
    dataset = {'schema': f'{partition}_method_gallery_v1', 'partition': partition, 'methods': provenance,
               'group_count': 20, 'view_count': 360, 'groups': [], 'protocol_sha256': protocol_sha,
               'angle_period': args.angle_period}
    all_metrics = {method: {'bbox': [], 'contour': []} for method in range(1, 5)}
    preview_rows = []
    for key, gt_group in sorted(truth_groups.items()):
        volume_id, photons = key
        prepared = {m: tool.predictor(m, exports[m][key], manifests[m].parent)[0] for m in range(1, 5)}
        group = {k: gt_group[k] for k in ('volume_id', 'photons', 'defect_count', 'size_counts')}
        group['views'] = []
        for view in gt_group['views']:
            index = int(view['view_index'])
            shape = tuple(reversed(gt_group['camera']['size']))
            true_instances = []
            markers = []
            for item in view['truth_instances']:
                if not item['visible']:
                    continue
                mask_path = Path(item['mask'])
                if not mask_path.is_absolute():
                    mask_path = truth_path.parent / mask_path
                true_instances.append(native_mask(mask_path, shape))
                markers.append({k: item[k] for k in ('id', 'size_mm', 'bbox')})
            truth_union = tool.union(true_instances, shape)
            stem = f'{volume_id}_{photons}_{index:04d}'
            gt_overlay = assets / f'{stem}_gt.png'
            overlay(truth_union, (32, 219, 222)).save(gt_overlay)
            row = {'view_index': index, 'angle': float(view['gantry_angle_deg']), 'image': web(view['image_display']),
                   'gt': web(gt_overlay), 'markers': markers, 'truth_count': len(true_instances), 'methods': {}}
            if args.angle_period is not None:
                row['angle_group'] = round(row['angle'] % args.angle_period, 6)
            for method in range(1, 5):
                masks = prepared[method](gt_group['camera'], view)
                masks = [np.asarray(a, dtype=bool) for a in masks if np.asarray(a).any()]
                if any(a.shape != shape for a in masks):
                    raise ValueError('Projection changed the native detector shape')
                predicted = tool.union(masks, shape)
                source_view = next((v for v in exports[method][key].get('views', []) if v['view_index'] == index), None)
                if source_view is not None:
                    mask_path = manifests[method].parent / source_view['detection_mask']
                    if not np.array_equal(predicted, native_mask(mask_path, shape)):
                        raise ValueError('Reconstructed masks differ from the frozen native export')
                path = assets / f'{stem}_m{method}.png'
                overlay(predicted, (255, 118, 72)).save(path)
                intersection_path = assets / f'{stem}_m{method}_overlap.png'
                overlay(predicted & truth_union, (169, 239, 89)).save(intersection_path)
                bbox = evaluate_bounding_boxes(true_instances, masks, .5)
                contour = evaluate_instances(true_instances, masks, .7)
                for name, values in (('bbox', bbox), ('contour', contour)):
                    all_metrics[method][name].append(values)
                pixels = tool.pixel_metrics(tool.pixel_counts(truth_union, predicted))
                row['methods'][str(method)] = {'overlay': web(path), 'overlap': web(intersection_path), 'objects': len(masks),
                    'bbox': {k: bbox[k] for k in ('tp', 'fp', 'fn', 'f1')},
                    'contour': {k: contour[k] for k in ('tp', 'fp', 'fn', 'f1')}, 'dice': pixels['dice'],
                    'truth_pixels': int(truth_union.sum()), 'prediction_pixels': int(predicted.sum())}
            group['views'].append(row)
        if len(group['views']) != 18 or len({v['view_index'] for v in group['views']}) != 18:
            raise ValueError('Every volume must have precisely18 unique views')
        dataset['groups'].append(group)
        if group['defect_count']:
            preview_rows.append((group, group['views'][0]))
        print(f'Visualization {len(dataset["groups"])}/20 {volume_id}', flush=True)
    dataset['summary'] = {str(m): {k: aggregate_evaluations(v) for k, v in all_metrics[m].items()} for m in all_metrics}
    # Include every defective volume at the first acquisition angle.
    font_path = Path('C:/Windows/Fonts/segoeui.ttf')
    font = ImageFont.truetype(str(font_path), 18)
    small = ImageFont.truetype(str(font_path), 14)
    tile, pad, header = 256, 12, 58
    sheet = Image.new('RGB', (5 * (tile + pad) + pad, 58 + len(preview_rows) * (tile + header)), '#f0f2ef')
    draw = ImageDraw.Draw(sheet)
    draw.text((pad, 15), f'{partition.upper()} / {len(preview_rows)} defective volumes / view 0 / cyan: GT  orange: prediction  lime: overlap', font=font, fill='#172824')
    for n, (group, view) in enumerate(preview_rows):
        base = Image.open(out / view['image']).convert('RGBA')
        for col, name in enumerate(('GT', 'Method1', 'Method2', 'Method3 +small', 'Method4 +small')):
            x, y = pad + col * (tile + pad), 58 + n * (tile + header)
            label = group['volume_id'] + ' / ' + name if col == 0 else name
            draw.text((x, y + 5), label, font=small, fill='#172824')
            rendered = base.copy()
            if col:
                rendered = Image.alpha_composite(rendered, Image.open(out / view['methods'][str(col)]['overlay']).convert('RGBA'))
            rendered = Image.alpha_composite(rendered, Image.open(out / view['gt']).convert('RGBA'))
            if col:
                rendered = Image.alpha_composite(rendered, Image.open(out / view['methods'][str(col)]['overlap']).convert('RGBA'))
            sheet.paste(rendered.convert('RGB'), (x, y + 35))
    preview_name = f'{partition}_all_defective_preview.png'
    sheet.save(out / preview_name)
    crop_links = ' · '.join(f'<a href="{filename}">2mm 확대 {first}–{last}</a>'
                             for filename, first, last in small_previews(dataset, out))
    data_json = json.dumps(dataset, ensure_ascii=False, separators=(',', ':')).replace('</', '<\\/')
    (out / 'gallery_data.json').write_text(json.dumps(dataset, ensure_ascii=False, indent=2), encoding='utf-8')
    template = (ROOT / 'Tools/validation-gallery.html').read_text(encoding='utf-8')
    title = '60° 각도 그룹 재학습 · 메소드 1–4' if args.angle_period else '메소드 1–4 검출 비교'
    page = (template.replace('__GALLERY_TITLE__', title).replace('__GALLERY_PARTITION__', partition.upper())
            .replace('__GALLERY_PREVIEW__', preview_name).replace('__GALLERY_CROPS__', crop_links)
            .replace('/*__GALLERY_DATA__*/null', data_json))
    (out / 'index.html').write_text(page, encoding='utf-8')
    (out / 'visualization_receipt.json').write_text(json.dumps({'status': 'complete',
        'created_at': datetime.datetime.now(datetime.timezone.utc).isoformat(), 'partition': partition,
        'volumes': len(dataset['groups']), 'views': sum(len(g['views']) for g in dataset['groups']),
        'method_panels': 1440, 'all_normal_and_defective_included': True, 'models_or_thresholds_changed': False,
        'gt_display_only': True, 'prediction_union_matches_native_export': True,
        'protocol': {'path': str(protocol_path), 'sha256': protocol_sha}, 'prediction_sources': provenance,
        'truth_manifest': {'path': str(truth_path), 'sha256': sha(truth_path)},
        'html_sha256': sha(out / 'index.html'), 'data_sha256': sha(out / 'gallery_data.json')}, indent=2), encoding='utf-8')
    print('Complete:', out / 'index.html')


if __name__ == '__main__':
    main()
