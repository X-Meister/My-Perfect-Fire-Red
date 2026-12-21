#!/usr/bin/env python3
"""Stamp MB_MPFR_HOVER_FENCE into the FRLG tileset attribute files (idempotent)."""
import os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
from fence_metatiles import FENCE

def behavior_value():
    names = []
    for line in open(os.path.join(ROOT, 'include/constants/metatile_behaviors.h')):
        m = re.match(r'\s*(MB_[A-Z0-9_]+),', line)
        if m:
            names.append(m.group(1))
    return names.index('MB_MPFR_HOVER_FENCE')

def main():
    mb = behavior_value()
    for ts, ids in FENCE.items():
        path = os.path.join(ROOT, 'data/tilesets', ts, 'metatile_attributes.bin')
        data = bytearray(open(path, 'rb').read())
        n = len(data) // 4
        changed = 0
        for m in ids:
            i = m if ts.startswith('primary') else m - 640
            assert 0 <= i < n, (ts, m)
            v = struct.unpack_from('<I', data, i * 4)[0]
            nv = (v & ~0x1FF) | mb
            if nv != v:
                struct.pack_into('<I', data, i * 4, nv); changed += 1
        open(path, 'wb').write(data)
        print(f'{ts}: {len(ids)} tagged, {changed} changed')

if __name__ == '__main__':
    main()
