#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Interpret numeric X11 observer records without claiming Steam/UI health.

Read-only PRIVATE artifact analysis. No device, shell, network or guest action.
Before/after files must be two copies of one append-only observation stream.
The paired refresh mode checks a single X11 sample against the named native
receipt and its startup/health identity. The caller supplies private files
read from one verified device. Neither mode verifies physical UI.
"""
import argparse
import hashlib
import json
import re
from pathlib import Path

MAX_BYTES = 2097152
MAX_CLOCK = 9223372036854775807
ROW_KEYS = set('schema status error requests begin_mono_ms root root_width root_height focus revert_to children_total children_recorded focus_extra elapsed_ms atomic_snapshot Steam_UI_qualified root_attributes windows_bottom_to_top_then_extra_focus'.split())
FOCUS_TREE_KEYS = {'focus_root_child', 'focus_tree_queries', 'focus_tree_error'}
WINDOW_KEYS = set('id x_error attributes_valid geometry_valid map_state override_redirect class event_mask x y width height'.split())


def integer(value, lower, upper, label):
    if type(value) is not int or not lower <= value <= upper:
        raise ValueError('Invalid numeric field: ' + label)
    return value


def window(value):
    if type(value) is not dict or set(value) != WINDOW_KEYS:
        raise ValueError('Invalid window record fields')
    for key in WINDOW_KEYS:
        lower, upper = (-32768, 32767) if key in ('x', 'y') else (0, 4294967295)
        if key in ('width', 'height'):
            upper = 65535
        elif key in ('attributes_valid', 'geometry_valid', 'override_redirect'):
            upper = 1
        elif key in ('class', 'map_state'):
            upper = 2
        integer(value[key], lower, upper, key)
    if value['geometry_valid'] and not value['attributes_valid']:
        raise ValueError('Geometry without attributes')
    if value['attributes_valid'] and value['class'] not in (1, 2):
        raise ValueError('Invalid valid-window class')


def root_center(value, require_black=False):
    fields = {'sampled_pixels', 'near_white_pixels', 'error'}
    if type(value) is not dict or set(value) not in (fields, fields | {'near_black_pixels'}):
        raise ValueError('Invalid root center record')
    count = integer(value['sampled_pixels'], 0, 64, 'sampled_pixels')
    if count not in (0, 64):
        raise ValueError('Invalid root center sample count')
    white = integer(value['near_white_pixels'], 0, count, 'near_white_pixels')
    black = integer(value.get('near_black_pixels', 0), 0, count, 'near_black_pixels')
    error = integer(value['error'], 0, 4294967295, 'root center error')
    if white + black > count or (count and error):
        raise ValueError('Inconsistent root center result')
    if require_black and (count != 64 or 'near_black_pixels' not in value):
        raise ValueError('Paired refresh requires a complete two-threshold root center sample')
    return value


def row(value):
    if type(value) is not dict or not ROW_KEYS <= value.keys():
        raise ValueError('Unsupported X11 state schema fields')
    extras = value.keys() - ROW_KEYS
    ancestry = extras - {'root_center'}
    if ancestry and ancestry != FOCUS_TREE_KEYS:
        raise ValueError('Unsupported X11 state schema fields')
    if 'root_center' in value:
        root_center(value['root_center'])
    if FOCUS_TREE_KEYS <= extras:
        child = integer(value['focus_root_child'], 0, 4294967295, 'focus root child')
        queries = integer(value['focus_tree_queries'], 0, 8, 'focus tree queries')
        error = integer(value['focus_tree_error'], 0, 65535, 'focus tree error')
        if (not queries and (child or error)) or (child and (error or child <= 1 or child == value['root'])):
            raise ValueError('Invalid focus ancestry observation')
    if value['atomic_snapshot'] is not False or value['Steam_UI_qualified'] is not False:
        raise ValueError('Record claims unsupported atomic/UI qualification')
    for key in ROW_KEYS - {'root_attributes', 'windows_bottom_to_top_then_extra_focus', 'atomic_snapshot', 'Steam_UI_qualified'}:
        integer(value[key], 0, MAX_CLOCK if key in ('begin_mono_ms', 'elapsed_ms') else 4294967295, key)
    if value['schema'] != 1 or value['status'] > 1 or value['revert_to'] > 2 or value['focus_extra'] > 1 or value['requests'] > 72:
        raise ValueError('Unsupported status/schema/request count')
    total, count = value['children_total'], value['children_recorded']
    if total > 65535 or count > 32 or count > total:
        raise ValueError('Invalid bounded child count')
    items = value['windows_bottom_to_top_then_extra_focus']
    if type(items) is not list or len(items) != count + value['focus_extra']:
        raise ValueError('Window count differs from record bounds')
    window(value['root_attributes'])
    for item in items:
        window(item)
    if value['status'] == 0:
        if value['error'] or not value['root'] or count != min(total, 32):
            raise ValueError('Inconsistent successful sample')
        integer(value['root_width'], 1, 65535, 'root_width')
        integer(value['root_height'], 1, 65535, 'root_height')
        root = value['root_attributes']
        if root['id'] != value['root'] or not root['attributes_valid'] or not root['geometry_valid'] or root['x_error']:
            raise ValueError('Successful sample missing root attributes')
        ids = [item['id'] for item in items]
        if len(set(ids)) != len(ids) or any(i <= 1 or i == value['root'] for i in ids):
            raise ValueError('Invalid or repeated child/focus IDs')
        if value['focus_extra'] and items[-1]['id'] != value['focus']:
            raise ValueError('Extra focus does not match focus ID')
    return value


def load_stream(path):
    with Path(path).open('rb') as file:
        raw = file.read(MAX_BYTES + 1)
    if len(raw) > MAX_BYTES:
        raise ValueError('Observer stream exceeds byte cap')
    last = raw.rfind(b'\n') + 1
    complete, trailing = raw[:last], raw[last:]
    if len(trailing) >= 16384:
        raise ValueError('Partial record exceeds row cap')
    lines = complete.splitlines()
    if len(lines) > 120:
        raise ValueError('Observer stream exceeds record cap')
    records = []
    for index, line in enumerate(lines):
        if not line or len(line) >= 16384:
            raise ValueError('Invalid complete record length')
        try:
            records.append(row(json.loads(line)))
        except (ValueError, RecursionError, UnicodeError, TypeError, KeyError):
            # Never echo arbitrary input text/fields from a wrong/private log.
            raise ValueError('Invalid complete observer record at index ' + str(index)) from None
    return dict(raw=raw, complete=complete, records=records, trailing_bytes=len(trailing))


def describe(value):
    if value['status']:
        return dict(status='observer-error', error=value['error'], begin_mono_ms=value['begin_mono_ms'], inference_allowed=False)
    count = value['children_recorded']
    top = value['windows_bottom_to_top_then_extra_focus'][:count]
    visible = [w for w in top if w['attributes_valid'] and w['geometry_valid'] and not w['x_error'] and w['class'] == 1 and w['map_state'] == 2]
    width, height = value['root_width'], value['root_height']
    intersects = [w for w in visible if max(0, w['x']) < min(width, w['x'] + w['width']) and max(0, w['y']) < min(height, w['y'] + w['height'])]
    focus = value['focus']
    focus_kind = 'none' if focus == 0 else 'pointer-root' if focus == 1 else 'root' if focus == value['root'] else 'queried-window'
    focused = next((w for w in value['windows_bottom_to_top_then_extra_focus'] if w['id'] == focus), None)
    # Focus-extra coordinates are relative to an UNKNOWN parent, not the root.
    # Never include that rectangle in root-child coverage or stacking analysis.
    return dict(status='sampled', begin_mono_ms=value['begin_mono_ms'], elapsed_ms=value['elapsed_ms'],
                children_total=value['children_total'], omitted_children=value['children_total'] - count,
                viewable_input_output_root_children=[w['id'] for w in visible],
                intersecting_root_children=[w['id'] for w in intersects],
                topmost_sampled_intersecting_child=intersects[-1]['id'] if intersects else None,
                rectangle_covers_root=[w['id'] for w in intersects if w['x'] <= 0 and w['y'] <= 0 and w['x'] + w['width'] >= width and w['y'] + w['height'] >= height],
                focus=focus, focus_kind=focus_kind,
                focused_window_map_state=focused['map_state'] if focused and focused['attributes_valid'] and not focused['x_error'] else None,
                focused_window_geometry_parent_known=focus in {w['id'] for w in top},
                root_substructure_redirect_selected=bool(value['root_attributes']['event_mask'] & (1 << 20)),
                root_sample_viewable=value['root_attributes']['map_state'] == 2,
                inference_allowed=False,
                **({'root_center': value['root_center']} if 'root_center' in value else {}))


def analyze(before_path, after_path):
    before, after = load_stream(before_path), load_stream(after_path)
    # Bytes of an incomplete prior line must also survive. Counts or filenames
    # alone cannot distinguish rotation/truncation/replacement from append.
    prefix = after['raw'].startswith(before['raw'])
    added = len(after['records']) - len(before['records']) if prefix else 0
    clocks = [r['begin_mono_ms'] for r in after['records']]
    regressed = any(b < a for a, b in zip(clocks, clocks[1:]))
    added_clocks = clocks[len(before['records']):] if prefix else []
    anchored_clocks = ([before['records'][-1]['begin_mono_ms']] if before['records'] else []) + added_clocks
    advanced = added > 0 and all(b > a for a, b in zip(anchored_clocks, anchored_clocks[1:]))
    return dict(scope='Numeric X11 artifact comparison only; NOT current-device/session binding, WM presence, full-frame pixels, input delivery or Steam/game stability',
                before_sha256=hashlib.sha256(before['raw']).hexdigest(), after_sha256=hashlib.sha256(after['raw']).hexdigest(),
                before_complete_rows=len(before['records']), after_complete_rows=len(after['records']),
                before_partial_bytes=before['trailing_bytes'], after_partial_bytes=after['trailing_bytes'],
                stream_prefix_preserved=prefix, new_complete_rows=added, clock_regressed=regressed,
                new_record_time_advanced=advanced,
                new_sample_in_supplied_stream=prefix and advanced and not regressed and bool(after['records']) and after['records'][-1]['status'] == 0,
                latest_before=describe(before['records'][-1]) if before['records'] else None,
                latest_after=describe(after['records'][-1]) if after['records'] else None,
                native_session_bound=False, cause_proven=False, Steam_UI_qualified=False, game_return_qualified=False,
                limits=['Non-atomic samples may race window destruction/map/resize.',
                        'Rectangle intersection is not visible pixels or opaque occlusion; center counts do not give window shape, alpha or content.',
                        'Truncation/replacement, unchanged/duplicated records, partial lines or stalled/regressed time cannot establish freshness.',
                        'Even append and increasing guest monotonic time do not bind this schema to the current native PID/build.',
                        'SubstructureRedirect selection is not proof a working window manager is present.'])



def read_native(path):
    with Path(path).open('rb') as file:
        raw = file.read(65537)
    if len(raw) > 65536:
        raise ValueError('Native receipt exceeds byte cap')
    try:
        value = json.loads(raw)
    except (ValueError, UnicodeError, RecursionError):
        raise ValueError('Invalid native receipt JSON') from None
    if type(value) is not dict:
        raise ValueError('Native receipt must be an object')
    return value, hashlib.sha256(raw).hexdigest()


def launch_identity(receipt, schema, log_field):
    integer(receipt.get('schema'), schema, schema, 'native schema')
    pid = integer(receipt.get('pid'), 1, 2147483647, 'native PID')
    build = receipt.get('build')
    if type(build) is str and re.fullmatch(r'[1-9][0-9]{0,9}', build):
        build = int(build)
    build = integer(build, 1, 2147483647, 'native build')
    log = receipt.get(log_field)
    if type(log) is not str or not re.fullmatch(rf'kernel-{pid}-[0-9]{{1,18}}-[0-9]{{1,9}}\.log', log):
        raise ValueError('Invalid native log identity')
    return build, pid, log


def rfb_root_center(value):
    fields = {'scheme', 'width', 'height', 'generation', 'sampled_pixels', 'near_white_pixels', 'near_black_pixels'}
    if type(value) is not dict or set(value) != fields:
        raise ValueError('Invalid RFB root center record')
    integer(value['scheme'], 1, 1, 'RFB center scheme')
    integer(value['generation'], 0, MAX_CLOCK, 'RFB view generation')
    integer(value['width'], 0, 65535, 'RFB frame width')
    integer(value['height'], 0, 65535, 'RFB frame height')
    root_center(dict(error=0, **{k: value[k] for k in ('sampled_pixels', 'near_white_pixels', 'near_black_pixels')}))
    if value['sampled_pixels'] and (min(value['width'], value['height']) < 8 or not value['generation']):
        raise ValueError('Invalid RFB center frame geometry or generation')
    return value


def compare_root_centers(refresh, sample, decoded_delta):
    before = refresh.get('rfb_root_center_before')
    after = refresh.get('rfb_root_center_after')
    if before is None and after is None:
        return {'observation': 'unavailable'}
    before, after = rfb_root_center(before), rfb_root_center(after)
    integer(after['generation'], before['generation'], MAX_CLOCK, 'RFB final frame generation')
    if not decoded_delta or after['generation'] == before['generation'] or after['sampled_pixels'] != 64:
        return {'observation': 'no_new_complete_frame'}
    if (after['width'], after['height']) != (sample['root_width'], sample['root_height']):
        return {'observation': 'different_dimensions'}
    counts = ('near_white_pixels', 'near_black_pixels')
    guest = sample['root_center']
    after_counts = {k: after[k] for k in counts}
    # A decoded update can repeat the old center counts. A cursor drawn by
    # the VNC server can also change those counts independently of X11 GetImage.
    before_comparable = (before['sampled_pixels'] == 64 and
                         (before['width'], before['height']) == (after['width'], after['height']))
    changed = any(before[k] != after_counts[k] for k in counts) if before_comparable else None
    return {'observation': 'counts_agree' if all(after[k] == guest[k] for k in counts) else 'counts_differ',
            'rfb_center': after_counts, 'rfb_center_counts_changed': changed,
            'width': after['width'], 'height': after['height']}


def analyze_paired(state_path, refresh_path, startup_path, health_path):
    refresh, refresh_hash = read_native(refresh_path)
    startup, startup_hash = read_native(startup_path)
    health, health_hash = read_native(health_path)
    identity = launch_identity(refresh, 2, 'native_log')
    if identity != launch_identity(startup, 1, 'file') or identity != launch_identity(health, 1, 'native_log'):
        raise ValueError('Startup, refresh and health identify different native launches')
    if (refresh.get('observation_complete') is not True or refresh.get('full_refresh_written') is not True
            or refresh.get('ui_verified') is not False):
        raise ValueError('A completed diagnostic refresh write is required')
    integer(refresh.get('x11_request_status'), 0, 0, 'X11 request status')
    sequence = integer(refresh.get('refresh_sequence'), 1, MAX_CLOCK, 'refresh sequence')
    wave = integer(refresh.get('retained_wave'), 1, 4294967295, 'refresh wave')
    retained = health.get('retained_frontend')
    if type(retained) is not dict:
        raise ValueError('Missing retained frontend health')
    integer(retained.get('query_status'), 0, 0, 'retained snapshot query status')
    integer(retained.get('error'), 0, 0, 'retained snapshot error')
    integer(retained.get('wave'), wave, wave, 'current retained wave')

    state_path = Path(state_path)
    directory = refresh.get('x11_request_directory')
    if (type(directory) is not str or not re.fullmatch(r'ideck-x11-request-v1\.[A-Za-z0-9]{8}', directory)
            or state_path.name != 'state.json' or state_path.parent.name != directory):
        raise ValueError('X11 path does not match the unique refresh directory')
    stream = load_stream(state_path)
    if len(stream['records']) != 1 or stream['trailing_bytes']:
        raise ValueError('The paired X11 file must contain one complete sample')
    sample = stream['records'][0]
    if sample['status']:
        raise ValueError('The paired X11 request returned an observer error')
    center = root_center(sample.get('root_center'), require_black=True)
    sent = integer(refresh.get('x11_request_mono_ms'), 1, MAX_CLOCK, 'native trigger time')
    observed = integer(refresh.get('refresh_observed_mono_ms'), sent, MAX_CLOCK, 'RFB observation time')
    health_time = integer(health.get('mono_ms'), observed, MAX_CLOCK, 'fresh native health time')
    begin = integer(sample['begin_mono_ms'], sent, observed, 'paired X11 start time')
    integer(begin + sample['elapsed_ms'], begin, observed, 'paired X11 completion time')

    started_before = integer(refresh.get('updates_started_before'), 0, MAX_CLOCK, 'RFB initial start count')
    started_after = integer(refresh.get('updates_started_after'), started_before, MAX_CLOCK, 'RFB final start count')
    decoded_before = integer(refresh.get('updates_decoded_before'), 0, started_before, 'RFB initial decode count')
    decoded_after = integer(refresh.get('updates_decoded_after'), decoded_before, started_after, 'RFB final decode count')
    return dict(scope='Matched artifact window; X11 center counts and RFB activity, no frame or gameplay qualification',
                build=identity[0], native_pid=identity[1], retained_wave=wave, refresh_sequence=sequence,
                native_launch_artifacts_match=True, guest_sample_in_refresh_window=True,
                x11_request_mono_ms=sent, x11_sample_mono_ms=begin, refresh_observed_mono_ms=observed,
                health_mono_ms=health_time, root_center=center,
                rfb_started_delta=started_after-started_before, rfb_decoded_delta=decoded_after-decoded_before,
                root_center_comparison=compare_root_centers(refresh,sample,decoded_after-decoded_before),
                startup_sha256=startup_hash, health_sha256=health_hash, refresh_sha256=refresh_hash,
                x11_sha256=hashlib.sha256(stream['raw']).hexdigest(),
                physical_input_verified=False, cause_proven=False, Steam_UI_qualified=False, game_return_qualified=False)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('before_or_state', type=Path)
    parser.add_argument('after', type=Path, nargs='?')
    parser.add_argument('--refresh', type=Path, help='Completed native paired-refresh receipt')
    parser.add_argument('--startup', type=Path, help='Current Lab startup receipt')
    parser.add_argument('--health', type=Path, help='Matching Lab health captured after the refresh')
    args = parser.parse_args()
    pair = (args.refresh, args.startup, args.health)
    if any(pair) and (not all(pair) or args.after is not None):
        parser.error('Paired analysis needs state.json and all three native receipts')
    if not any(pair) and args.after is None:
        parser.error('Stream comparison needs before and after files')
    try:
        result = (analyze_paired(args.before_or_state, *pair) if any(pair)
                  else analyze(args.before_or_state, args.after))
        print(json.dumps(result, indent=2))
    except (ValueError, OSError) as error:
        parser.exit(2, str(error) + '\n')
