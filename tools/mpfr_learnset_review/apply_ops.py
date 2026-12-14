import re, sys, glob
path = sys.argv[1]
src = open(path).read()
import os
ops_files = sorted(glob.glob(os.path.join(os.path.dirname(os.path.abspath(__file__)), '[0-9]*.txt')))
moves_h = open('include/constants/moves.h').read()
valid = set(re.findall(r'\b(MOVE_[A-Z0-9_]+)\b', moves_h))
arr_re = lambda n: re.compile(r'(static const struct LevelUpMove s%sLevelUpLearnset\[\] = \{\n)(.*?)(    LEVEL_UP_END\n\};)' % re.escape(n), re.S)
entry_re = re.compile(r'LEVEL_UP_MOVE\(\s*(\d+),\s*(MOVE_[A-Z0-9_]+)\)')
log = []; errors = []
for f in ops_files:
    for line in open(f):
        line = line.strip()
        if not line or ':' not in line: continue
        name, rest = line.split(':', 1); name = name.strip()
        m = arr_re(name).search(src)
        if not m: errors.append(f'{f}: no array for {name}'); continue
        entries = [(int(l), mv) for l, mv in entry_re.findall(m.group(2))]
        for op in [o.strip() for o in rest.split(',') if o.strip()]:
            mv, arg = op.rsplit(' ', 1)
            mv = 'MOVE_' + mv.strip()
            if mv not in valid: errors.append(f'{f}: {name} unknown {mv}'); continue
            had = [e for e in entries if e[1] == mv]
            if arg in ('R', 'X'):
                entries = [e for e in entries if e[1] != mv]
                # relearner-only = level 1, placed before existing level-1 moves
                idx = next((i for i, e in enumerate(entries) if e[0] >= 1), len(entries))
                entries.insert(idx, (1, mv))
                log.append(f'{name}: {mv} {had} -> relearner(1)')
            elif arg == 'D':
                entries = [e for e in entries if e[1] != mv]
                log.append(f'{name}: {mv} {had} -> deleted')
            elif arg.startswith('+'):
                lvl = int(arg[1:])
                if (lvl, mv) not in entries: entries.append((lvl, mv))
                log.append(f'{name}: {mv} {had} +{lvl}')
            else:
                lvl = int(arg)
                entries = [e for e in entries if e[1] != mv]
                entries.append((lvl, mv))
                log.append(f'{name}: {mv} {had} -> {lvl}' + ('' if had else ' (NEW)'))
        entries = sorted(entries, key=lambda e: e[0])  # stable
        body = ''.join('    LEVEL_UP_MOVE(%2d, %s),\n' % e for e in entries)
        src = src[:m.start(2)] + body + src[m.end(2):]
open(path, 'w').write(src)
open('/tmp/mpfr_learnset_apply_log.txt', 'w').write('\n'.join(log))
print('\n'.join(errors)); print(len(log), 'ops,', len(errors), 'errors')
