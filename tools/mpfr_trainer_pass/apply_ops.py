#!/usr/bin/env python3
"""One-shot: apply the Dec 15 trainer pass (ops.py) to src/data/trainers_frlg.party.

Checks every new species, ability and move against the build (species_info, level-up
learnsets, all_learnables.json) and prints what it could not verify.
Do NOT rerun on later builds.
"""
import glob, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
from ops import OPS  # noqa: E402

PARTY = os.path.join(ROOT, 'src/data/trainers_frlg.party')


def const(name):  # "Wooper-Paldea" -> WOOPER_PALDEA, "Self-Destruct" -> SELF_DESTRUCT
    return re.sub(r'[^A-Z0-9]+', '_', name.upper().replace("'", '').replace('.', '')).strip('_')


# species -> abilities, pre-evolution
ABIL, PRE = {}, {}
for f in sorted(glob.glob(os.path.join(ROOT, 'src/data/pokemon/species_info/gen_*_families.h'))):
    cur = None
    for line in open(f):
        m = re.match(r'\s*\[SPECIES_(\w+)\]\s*=', line)
        if m:
            cur = m.group(1)
        m = re.search(r'\.abilities = \{([^}]*)\}', line)
        if m and cur:
            ABIL.setdefault(cur, [a.strip().replace('ABILITY_', '') for a in m.group(1).split(',')])
        for em in re.finditer(r'\{EVO_\w+,\s*[^,]+,\s*SPECIES_(\w+)', line):
            PRE.setdefault(em.group(1), cur)
        m = re.search(r'\.levelUpLearnset = s(\w+)LevelUpLearnset', line)
        if m and cur:
            ABIL.setdefault('_ls_' + cur, m.group(1))
# level-up learnsets
LS = {}
txt = open(os.path.join(ROOT, 'src/data/pokemon/level_up_learnsets/gen_9.h')).read()
for m in re.finditer(r's(\w+)LevelUpLearnset\[\] = \{(.*?)\};', txt, re.S):
    LS[m.group(1)] = [(int(l), mv) for l, mv in re.findall(r'LEVEL_UP_MOVE\(\s*(\d+),\s*MOVE_(\w+)\)', m.group(2))]
LEARN = json.load(open(os.path.join(ROOT, 'src/data/pokemon/all_learnables.json')))
MOVE_NAMES = {}
for f in glob.glob(os.path.join(ROOT, 'src/data/moves_info.h')):
    for m in re.finditer(r'\[MOVE_(\w+)\]\s*=\s*\{\s*\.name = COMPOUND_STRING\("([^"]+)"\)', open(f).read()):
        MOVE_NAMES[m.group(1)] = m.group(2)

warn = []


def levelup(sp):
    return LS.get(ABIL.get('_ls_' + sp, ''), [])


def legal(sp, move):
    s = sp
    while s:
        if 'MOVE_' + move in LEARN.get(s, []) or any(mv == move for _, mv in levelup(s)):
            return True
        s = PRE.get(s)
    return False


def fill_moves(sp, level, given):
    if '+' not in given:
        return list(given)
    moves = [m for m in given if m != '+']
    # Lv1 entries include relearner-only moves, so fill from moves learned after Lv1
    known = [mv for l, mv in levelup(sp) if 1 < l <= level]
    for mv in reversed(known):
        name = MOVE_NAMES.get(mv)
        if len(moves) >= 4:
            break
        if name and const(name) not in [const(x) for x in moves]:
            moves.append(name)
    return moves


def main():
    s = open(PARTY).read()
    blocks = re.split(r'\n(?==== )', s)
    index = {}
    for i, b in enumerate(blocks):
        m = re.match(r'=== TRAINER_(\w+) ===', b)
        if m:
            index[m.group(1)] = i

    def mons(tid):
        if tid not in index:
            sys.exit('no trainer ' + tid)
        return blocks[index[tid]].rstrip('\n').split('\n\n')

    def put(tid, parts):
        blocks[index[tid]] = '\n\n'.join(parts) + '\n'

    def find(parts, tid, species, level=None):
        for i, p in enumerate(parts[1:], 1):
            head = p.split('\n')[0].split('@')[0].strip()
            if head == species and (level is None or re.search(r'^Level: %d$' % level, p, re.M)):
                return i
        sys.exit(f'{tid}: no {species}')

    for op in OPS:
        kind, tid = op[0], op[1]
        parts = mons(tid)
        if kind == 'swap':
            _, _, old, new, level, ability, moves = op
            i = find(parts, tid, old)
            lines = parts[i].split('\n')
            sp = const(new)
            if sp not in ABIL:
                sys.exit('unknown species ' + new)
            old_ability = next((l[9:] for l in lines if l.startswith('Ability: ')), None)
            if ability == 'KEEP':
                ability = old_ability
            if ability is None:
                ability = ABIL[sp][0].replace('_', ' ').title()
            if const(ability) not in ABIL[sp]:
                warn.append(f'{tid}: {new} cannot have {ability} (has {ABIL[sp]})')
            if moves == 'KEEP':
                moves = [l[2:] for l in lines if l.startswith('- ')]
            else:
                moves = fill_moves(sp, level, moves)
            out = [new, 'Ability: ' + ability, 'Level: %d' % level]
            out += [l for l in lines[1:] if not l.startswith(('Ability:', 'Level:', '- '))]
            out += ['- ' + m for m in moves]
            parts[i] = '\n'.join(out)
            for m in moves:
                if not legal(sp, const(m)):
                    warn.append(f'{tid}: {new} cannot learn {m}')
        elif kind == 'move':
            _, _, species, old, new = op
            i = find(parts, tid, species)
            assert ('- ' + old) in parts[i].split('\n'), (tid, species, old)
            parts[i] = '\n'.join(('- ' + new) if l == '- ' + old else l for l in parts[i].split('\n'))
            if not legal(const(species), const(new)):
                warn.append(f'{tid}: {species} cannot learn {new}')
        elif kind == 'moves':
            _, _, species, moves = op
            i = find(parts, tid, species)
            parts[i] = '\n'.join([l for l in parts[i].split('\n') if not l.startswith('- ')] + ['- ' + m for m in moves])
            for m in moves:
                if not legal(const(species), const(m)):
                    warn.append(f'{tid}: {species} cannot learn {m}')
        elif kind == 'level':
            _, _, species, old, new = op
            i = find(parts, tid, species, old)
            parts[i] = parts[i].replace('Level: %d' % old, 'Level: %d' % new)
        put(tid, parts)

    out = '\n'.join(blocks)
    open(PARTY, 'w').write(out if out.endswith('\n') else out + '\n')
    print(len(OPS), 'ops applied')
    for w in warn:
        print('  WARN', w)


if __name__ == '__main__':
    main()
