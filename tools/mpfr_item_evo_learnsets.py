#!/usr/bin/env python3
"""D53: stone/item evolutions keep the previous form's level-up moves.

For every EVO_ITEM evolution of a Gen 1-3 family (species_info/gen_1-3_families.h),
the target's Gen 9 level-up learnset gets the source's moves at the same levels
(the source's level-0 evolution moves are skipped). Duplicates keep the earliest
level, except that a move the target only "remembers" at level 1 moves to
the level the source learns it at (so Ninetales learns Flamethrower at 32 like
Vulpix instead of only through the relearner). Targets that share the source's learnset (Happiny -> Chansey) are skipped.
Idempotent: learnsets already marked "MPFR D53" are left alone.
"""
import re, sys, os
root = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
LS = os.path.join(root, 'src/data/pokemon/level_up_learnsets/gen_9.h')

blocks = {}
for g in (1, 2, 3):
    s = open(os.path.join(root, f'src/data/pokemon/species_info/gen_{g}_families.h')).read()
    for m in re.finditer(r'\n    \[(SPECIES_[A-Z0-9_]+)\] =\n    \{(.*?)\n    \},', s, re.S):
        ls = re.search(r'\.levelUpLearnset = (s[A-Za-z0-9_]+)', m.group(2))
        if ls:
            blocks[m.group(1)] = (ls.group(1), m.group(2))

pairs = []
for sp, (ls, body) in blocks.items():
    for e in re.finditer(r'\{EVO_ITEM[A-Z_]*, *ITEM_[A-Z0-9_]+, *(SPECIES_[A-Z0-9_]+)', body):
        dst = e.group(1)
        if dst in blocks and blocks[dst][0] != ls:
            p = (ls, blocks[dst][0])
            if p not in pairs:
                pairs.append(p)

text = open(LS).read()
ARR = r'static const struct LevelUpMove %s\[\] = \{\n(.*?)    LEVEL_UP_END\n\};'

def moves(name):
    m = re.search(ARR % re.escape(name), text, re.S)
    if not m:
        return None, None
    return m, [(int(a), b) for a, b in re.findall(r'LEVEL_UP_MOVE\( *(\d+), (MOVE_[A-Z0-9_]+)\)', m.group(1))]

changed = 0
for src, dst in pairs:
    ms, smoves = moves(src)
    md, dmoves = moves(dst)
    if not ms or not md or 'MPFR D53' in md.group(1):
        continue
    if re.search(r'#if|#else|#endif', ms.group(1) + md.group(1)):
        print('skip (preprocessor inside):', src, dst); continue
    srcLevel = {}
    for lv, mv in smoves:
        if lv > 1 and mv not in srcLevel:
            srcLevel[mv] = lv
    dreal = {mv for lv, mv in dmoves if lv != 1}
    dmoves2 = [(srcLevel[mv], mv) if lv == 1 and mv in srcLevel and mv not in dreal else (lv, mv)
               for lv, mv in dmoves]
    best = {}
    order = []
    for lv, mv in dmoves2 + [(lv, mv) for lv, mv in smoves if lv > 0]:
        if mv not in best:
            order.append(mv); best[mv] = lv
        else:
            best[mv] = min(best[mv], lv)
    merged = sorted(order, key=lambda mv: (best[mv], order.index(mv)))
    if [(best[m], m) for m in merged] == dmoves:
        continue
    body = '    // MPFR D53: also keeps %s moves at the same levels\n' % src
    body += ''.join('    LEVEL_UP_MOVE(%2d, %s),\n' % (best[m], m) for m in merged)
    text = text[:md.start(1)] + body + text[md.end(1):]
    changed += 1
    print('merged', src, '->', dst, len(dmoves), '->', len(merged))
open(LS, 'w').write(text)
print(changed, 'learnsets changed')
