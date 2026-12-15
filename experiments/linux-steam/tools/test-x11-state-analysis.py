#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Functional artifact-analysis controls, optionally using real Xvfb receipts.

Does not start a runtime, operate a device, or edit an app/rootfs/signed build.
"""
import argparse
import copy
import hashlib
import importlib.util
import json
from pathlib import Path

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('output', type=Path)
p.add_argument('--real-fixture', type=Path, help='Private result of run-x11-state-control.py')
a = p.parse_args()
out = a.output.resolve()
assert str(out).startswith('/Volumes/easystore/') and not out.exists()
out.mkdir(mode=0o700)
source = Path(__file__).with_name('analyze-x11-state.py')
spec = importlib.util.spec_from_file_location('state_analysis', source)
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)
checks = []


def window(i, mapped=2, **fields):
    value = dict(id=i, x_error=0, attributes_valid=1, geometry_valid=1,
                 map_state=mapped, override_redirect=0, **{'class': 1}, event_mask=0,
                 x=0, y=0, width=640, height=480)
    value.update(fields)
    return value


def sample(time=1000):
    return dict(schema=1, status=0, error=0, requests=8, begin_mono_ms=time,
                root=543, root_width=640, root_height=480, focus=2001,
                revert_to=1, children_total=2, children_recorded=2,
                focus_extra=0, elapsed_ms=2, atomic_snapshot=False, Steam_UI_qualified=False,
                root_attributes=window(543),
                windows_bottom_to_top_then_extra_focus=[window(2001), window(2002, 0)])


def encoded(value):
    return json.dumps(value).encode() + b'\n'


def compare(name, before, after):
    first, last = out/(name + '-before.jsonl'), out/(name + '-after.jsonl')
    first.write_bytes(before)
    last.write_bytes(after)
    result = module.analyze(first, last)
    assert result['native_session_bound'] is False and result['Steam_UI_qualified'] is False
    assert result['cause_proven'] is False and result['game_return_qualified'] is False
    checks.append(name)
    return result


initial = sample()
later = sample(31000)
later['focus'] = 2002
later['windows_bottom_to_top_then_extra_focus'] = [window(2001, 0), window(2002)]
before, after = encoded(initial), encoded(initial) + encoded(later)
result = compare('append-map-and-focus', before, after)
assert result['new_sample_in_supplied_stream'] and result['new_complete_rows'] == 1
assert result['latest_after']['focus'] == 2002 and result['latest_after']['viewable_input_output_root_children'] == [2002]
assert not compare('unchanged-is-not-fresh', before, before)['new_sample_in_supplied_stream']
result = compare('duplicate-is-not-fresh', before, before + before)
assert result['new_complete_rows'] == 1 and not result['new_record_time_advanced'] and not result['new_sample_in_supplied_stream']
assert not compare('replacement-is-not-append', before, encoded(later))['stream_prefix_preserved']
result = compare('partial-is-not-a-sample', before, before + encoded(later)[:40])
assert not result['new_sample_in_supplied_stream'] and result['after_partial_bytes'] == 40
result = compare('partial-line-completed', before + encoded(later)[:40], after)
assert result['new_sample_in_supplied_stream'] and result['new_complete_rows'] == 1
result = compare('empty-no-ui-inference', b'', b'')
assert result['latest_after'] is None
result = compare('clock-regression-not-fresh', before, before + encoded(sample(9)))
assert result['clock_regressed'] and not result['new_sample_in_supplied_stream']

focused_child = sample()
focused_child.update(focus=3000, focus_extra=1)
focused_child['windows_bottom_to_top_then_extra_focus'].append(window(3000))
result = compare('nested-focus-not-root-coverage', b'', encoded(focused_child))['latest_after']
assert result['rectangle_covers_root'] == [2001] and not result['focused_window_geometry_parent_known']
gone = sample()
gone['windows_bottom_to_top_then_extra_focus'][0] = window(2001, 0, x_error=3, attributes_valid=0, geometry_valid=0)
result = compare('lost-window-not-known-unmapped', b'', encoded(gone))['latest_after']
assert result['focused_window_map_state'] is None and result['viewable_input_output_root_children'] == []
offscreen = sample()
offscreen['windows_bottom_to_top_then_extra_focus'][0].update(x=-900, width=200)
assert compare('offscreen-rectangle', b'', encoded(offscreen))['latest_after']['intersecting_root_children'] == []
input_only = sample()
input_only['windows_bottom_to_top_then_extra_focus'][0]['class'] = 2
assert compare('input-only-not-render-surface', b'', encoded(input_only))['latest_after']['viewable_input_output_root_children'] == []
for focus, kind in [(0, 'none'), (1, 'pointer-root'), (543, 'root')]:
    special = sample()
    special['focus'] = focus
    assert compare('focus-' + kind, b'', encoded(special))['latest_after']['focus_kind'] == kind
failed = sample()
failed.update(status=1, error=110)
result = compare('probe-error-not-browser-death', b'', encoded(failed))
assert result['latest_after']['status'] == 'observer-error' and not result['new_sample_in_supplied_stream']

for label, change in [
    ('unsupported-qualification', lambda d: d.update(Steam_UI_qualified=True)),
    ('bool-not-integer', lambda d: d.update(status=False)),
    ('wrong-count', lambda d: d.update(children_recorded=3)),
    ('duplicate-id', lambda d: d['windows_bottom_to_top_then_extra_focus'][1].update(id=2001)),
    ('unbounded-windows', lambda d: d.update(children_total=100, children_recorded=100)),
    ('invalid-geometry', lambda d: d['windows_bottom_to_top_then_extra_focus'][0].update(x=-40000)),
    ('missing-schema', lambda d: d.pop('schema')),
    ('unrecognized-fields', lambda d: d.update(unrecognized_metadata='not forwarded')),
]:
    value = copy.deepcopy(initial)
    change(value)
    file = out/(label + '.jsonl')
    file.write_bytes(encoded(value))
    try:
        module.load_stream(file)
    except ValueError as error:
        assert 'not forwarded' not in str(error)
        checks.append(label)
    else:
        raise AssertionError(label)
for label, raw in [('partial-row-cap', b'x' * 16384), ('byte-cap', b'x' * (module.MAX_BYTES + 1)), ('record-cap', before * 121), ('malformed-complete-row', b'{\n')]:
    file = out/(label + '.jsonl')
    file.write_bytes(raw)
    try:
        module.load_stream(file)
    except ValueError:
        checks.append(label)
    else:
        raise AssertionError(label)

real = []
if a.real_fixture:
    fixture = a.real_fixture.resolve()
    records = [(fixture/('state-' + str(i) + '.json')).read_bytes() for i in range(4)]
    ids = json.loads((fixture/'evidence.json').read_text())['ids']
    previous = b''
    for i, data in enumerate(records):
        current = previous + data
        result = compare('real-Xvfb-' + str(i), previous, current)
        value = result['latest_after']
        assert result['new_complete_rows'] == 1 and value['focus'] == ids['b' if i == 1 else 'a']
        assert ids['c'] not in value['viewable_input_output_root_children']
        assert (ids['a'] in value['viewable_input_output_root_children']) == (i != 1)
        assert (ids['b'] in value['viewable_input_output_root_children']) == (i != 3)
        real.append(dict(case=i, source_sha256=hashlib.sha256(data).hexdigest(), analysis=value))
        previous = current

# A paired receipt is one complete X11 sample from the directory selected
# by exactly one native refresh. These files are synthetic identities.
pair = out/'ideck-x11-request-v1.abcd1234'
pair.mkdir()
state = pair/'state.json'
startup_path, health_path, refresh_path = (out/name for name in ('startup.json','health.json','refresh.json'))
log = 'kernel-123-555-10.log'
paired_frame = sample(1010)
paired_frame.update(focus_root_child=2001, focus_tree_queries=1, focus_tree_error=0,
                    root_center=dict(sampled_pixels=64, near_white_pixels=64, near_black_pixels=0, error=0))
startup = dict(schema=1, pid=123, build='144', file=log)
health = dict(schema=1, pid=123, build=144, native_log=log, mono_ms=3000,
              retained_frontend=dict(query_status=0,error=0,wave=2))
refresh = dict(schema=2, pid=123, build='144', native_log=log, observation_complete=True,
               full_refresh_written=True, ui_verified=False, x11_request_status=0, refresh_sequence=1,
               retained_wave=2, x11_request_directory=pair.name, x11_request_mono_ms=1000,
               refresh_observed_mono_ms=2999, updates_started_before=12, updates_decoded_before=12,
               updates_started_after=13, updates_decoded_after=13)

def pair_files(values):
    frame, start, current, update = values
    state.write_bytes(encoded(frame))
    for path, value in ((startup_path,start),(health_path,current),(refresh_path,update)):
        path.write_bytes(encoded(value))

def validate_pair(path=state):
    return module.analyze_paired(path, refresh_path, startup_path, health_path)

inputs = paired_frame, startup, health, refresh
pair_files(inputs)
paired = validate_pair()
assert paired['native_launch_artifacts_match'] and paired['guest_sample_in_refresh_window']
assert paired['root_center']['near_white_pixels'] == 64 and paired['rfb_decoded_delta'] == 1
assert not any(paired[key] for key in ('physical_input_verified','cause_proven','Steam_UI_qualified','game_return_qualified'))
checks.append('paired-complete-frame')
assert paired['root_center_comparison']['observation'] == 'unavailable'
checks.append('paired-dispersed-legacy-counts-ineligible')
baseline = dict(scheme=1, width=paired_frame['root_width'], height=paired_frame['root_height'],
                generation=9, sampled_pixels=64, near_white_pixels=0, near_black_pixels=64)
fresh = dict(baseline, generation=10, near_white_pixels=64, near_black_pixels=0)
for label, first, second, decoded, expected in (
    ('paired-center-agree', baseline, fresh, 13, 'counts_agree'),
    ('paired-center-differ', baseline, dict(fresh, near_white_pixels=32), 13, 'counts_differ'),
    ('paired-center-different-dimensions', baseline, dict(fresh, width=fresh['width']+1), 13, 'different_dimensions'),
    ('paired-center-old-frame', baseline, dict(fresh, generation=9), 13, 'no_new_complete_frame'),
    ('paired-center-no-new-decode', baseline, fresh, 12, 'no_new_complete_frame'),
    ('paired-center-missing-frame', baseline, dict(fresh, sampled_pixels=0, near_white_pixels=0), 13, 'no_new_complete_frame'),
    ('paired-center-invalid-color-count', baseline, dict(fresh, near_black_pixels=1), 13, None),
    ('paired-center-legacy-scheme', baseline, dict(fresh, scheme=0), 13, None),
    ('paired-center-missing-baseline', None, fresh, 13, None),
    ('paired-center-regressed-generation', baseline, dict(fresh, generation=8), 13, None),
):
    change = dict(refresh, rfb_root_center_before=first, rfb_root_center_after=second, updates_decoded_after=decoded)
    pair_files((paired_frame, startup, health, change))
    if expected:
        assert validate_pair()['root_center_comparison']['observation'] == expected, label
    else:
        try:
            validate_pair()
        except ValueError:
            pass
        else:
            raise AssertionError(label)
    checks.append(label)
for label, test_before, expected in (
    ('paired-center-counts-unchanged', dict(fresh, generation=baseline['generation']), False),
    ('paired-center-counts-changed', baseline, True),
    ('paired-center-counts-no-comparable-baseline', dict(baseline, width=baseline['width']+1), None),
):
    change = dict(refresh, rfb_root_center_before=test_before, rfb_root_center_after=fresh,
                  updates_decoded_after=13)
    pair_files((paired_frame, startup, health, change))
    observed = validate_pair()['root_center_comparison']
    assert observed['observation'] == 'counts_agree', label
    assert observed['rfb_center_counts_changed'] is expected, label
    checks.append(label)

different = dict(fresh, near_white_pixels=31, near_black_pixels=32)
change = dict(refresh, rfb_root_center_before=dict(different, generation=baseline['generation']),
              rfb_root_center_after=different, updates_decoded_after=13)
pair_files((paired_frame, startup, health, change))
observed = validate_pair()['root_center_comparison']
assert observed['observation'] == 'counts_differ'
assert observed['rfb_center_counts_changed'] is False
checks.append('paired-center-difference-with-repeated-native-counts')
pair_files(inputs)
legacy = copy.deepcopy(paired_frame)
legacy['root_center'].pop('near_black_pixels')
assert compare('legacy-v3-center-count', b'', encoded(legacy))['latest_after']['root_center']['near_white_pixels'] == 64

for label, change in (
    ('paired-wrong-pid', lambda d: d[1].update(pid=124)),
    ('paired-wrong-build', lambda d: d[2].update(build=141)),
    ('paired-wrong-log', lambda d: d[2].update(native_log='kernel-123-556-10.log')),
    ('paired-wrong-wave', lambda d: d[2]['retained_frontend'].update(wave=3)),
    ('paired-unfresh-health', lambda d: d[2].update(mono_ms=2998)),
    ('paired-wrong-directory', lambda d: d[3].update(x11_request_directory='ideck-x11-request-v1.abcdefgh')),
    ('paired-path-traversal', lambda d: d[3].update(x11_request_directory='../outside')),
    ('paired-no-rfb-write', lambda d: d[3].update(full_refresh_written=False)),
    ('paired-x11-trigger-refused', lambda d: d[3].update(x11_request_status=-6)),
    ('paired-false-ui-flag', lambda d: d[3].update(ui_verified=True)),
    ('paired-sample-before-trigger', lambda d: d[0].update(begin_mono_ms=999)),
    ('paired-sample-after-refresh', lambda d: d[0].update(begin_mono_ms=2998)),
    ('paired-decode-regressed', lambda d: d[3].update(updates_decoded_after=11)),
    ('paired-v3-without-black', lambda d: d[0]['root_center'].pop('near_black_pixels')),
    ('paired-impossible-color-count', lambda d: d[0]['root_center'].update(near_black_pixels=1)),
    ('paired-incomplete-focus-ancestry', lambda d: d[0].pop('focus_tree_queries')),
):
    controlled=copy.deepcopy(inputs)
    change(controlled)
    pair_files(controlled)
    try:
        validate_pair()
    except ValueError:
        checks.append(label)
    else:
        raise AssertionError(label)
pair_files(inputs)
with state.open('ab') as saved:
    saved.write(encoded(paired_frame))
try:
    validate_pair()
except ValueError:
    checks.append('paired-multiple-samples-refused')
else:
    raise AssertionError('paired-multiple-samples-refused')

evidence = dict(scope='HOST private artifact parser/interpretation controls, including existing real Linux Xvfb fixture receipts if provided; NOT new runtime/Air/Steam/UI validation',
                checks=checks, real_Xvfb_artifacts=real, source_sha256=hashlib.sha256(source.read_bytes()).hexdigest())
(out/'evidence.json').write_text(json.dumps(evidence, indent=2) + '\n')
print(json.dumps(dict(passed=len(checks), real_Xvfb_receipts=len(real), scope=evidence['scope'])))
