"""Extract 3D models and game tables from the unpacked HETZER.EXE into data/hetzer_data.json.

Model sets in the EXE are pre-rotated: 16 orientations (0..15 = 0..168.75 deg relative facing),
each stored in view space as (x = lateral*4, y = up*4, z = depth/32).
Orientation 0 has the model's forward axis along +x, orientation 8 along +z (depth).
We rebuild one canonical model in world units:
    fwd  = o0.x / 4   (fine)
    up   = o0.y / 4
    left = -o8.x / 4  (fine; o0.z*32 is the same value at 32-unit precision)
Local axes: +fwd = object heading, +left = heading + 90deg (CCW), +up = up.
"""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dsdump import DS, u8, s16, u16, s16s, model

MODEL_SETS = {
    'obstacle': 0x17c2,
    'blitz': 0x20d0,
    'linx': 0x2b4a,
    'heli': 0x4174,
    'pike_hull': 0x4a02,
    'pike_turret': 0x53e2,
    'hq_base': 0x59b2,
    'hq_antenna': 0x5e52,
}
SHELL_FRAMES = [u16(0x2c2a + 2 * i) for i in range(4)]
DEBRIS_FRAMES = [u16(0x5ff2 + 2 * i) for i in range(4)]


def canonical(base):
    v0, e0, _, _ = model(base)
    v8, e8, _, _ = model(base + 8 * 6)
    assert e0 == e8
    verts, worst = [], 0
    for a, b in zip(v0, v8):
        fwd, up, left = a[0] / 4, a[1] / 4, -b[0] / 4
        worst = max(worst, abs(a[2] * 32 - left), abs(b[2] * 32 - fwd))
        verts.append([fwd, up, left])
    return {'verts': verts, 'edges': [list(e) for e in e0], 'max_coarse_diff': worst}


def main():
    out = {'_doc': __doc__}
    out['models'] = {k: canonical(v) for k, v in MODEL_SETS.items()}
    out['models']['shell_frames'] = [canonical(b) for b in SHELL_FRAMES]
    out['models']['debris_frames'] = [canonical(b) for b in DEBRIS_FRAMES]

    t = out['tables'] = {}
    t['sin256'] = [u8(0x1fe + i) for i in range(128)]   # sin(i*pi/128)*256, clipped to 255
    t['obstacles_xy'] = [[s16(0x1322 + 4 * i) << 5, s16(0x1324 + 4 * i) << 5] for i in range(8)]
    t['missions'] = []
    for r in range(8):
        b = 0x5450 + r * 0x14
        n = s16(b)
        t['missions'].append({'hq': [[s16(b + 4 + 4 * i), s16(b + 6 + 4 * i)] for i in range(n)]})
    # Per game level (0..6)
    t['blitz_reload'] = [s16(0x18a2 + 2 * i) for i in range(7)]
    t['linx_reload'] = [s16(0x21b0 + 2 * i) for i in range(7)]
    t['pike_reload'] = [s16(0x41d4 + 2 * i) for i in range(7)]
    t['hq_spawn_interval'] = [u8(0x5442 + 2 * i) for i in range(7)]
    t['level_score'] = [5000, 10000, 15000, 20000, 30000, 40000]   # hard-coded in add_score
    # Collision half-size by relative angle (64 entries for 0..90 deg)
    t['hitbox'] = {
        'obstacle': s16s(0x1822, 64), 'blitz': s16s(0x2130, 64), 'linx': s16s(0x2baa, 64),
        'pike': s16s(0x4a62, 64), 'hq': s16s(0x5a12, 64), 'player': [0xa0] * 64,
    }
    # Cockpit crack lines (view coords before x*2+0x40, y*2+0x80)
    t['crack_lines'] = [s16s(0xe8 + 8 * i, 4) for i in range(16)]
    # Horizon mountain profile: 128 steps of +1/0/-1 (8 px each), one step per 2 angle units
    t['mountain_steps'] = [s16(0x5eb2 + 2 * i) for i in range(128)]
    # Shell impact particles: 5 frames of (x, y) pairs (scaled <<5 at init), mirrored in x
    t['impact_particles'] = [[s16s(u16(0x2c70 + 4 * i) + 4 * k, 2) for k in range(s16(0x2c6e + 4 * i))]
                             for i in range(5)]
    # Velocity-marker / radar-fan edge offsets (tan-like table, 32 entries)
    t['edge_offset'] = [u8(0x1300 + i) for i in range(32)]

    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'data', 'hetzer_data.json')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w') as f:
        json.dump(out, f, indent=1)
    for k, m in out['models'].items():
        ms = m if isinstance(m, list) else [m]
        print(k, [(len(x['verts']), len(x['edges']), x['max_coarse_diff']) for x in ms])
    print('wrote', path)


if __name__ == '__main__':
    main()
