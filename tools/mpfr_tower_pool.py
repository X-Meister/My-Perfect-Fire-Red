#!/usr/bin/env python3
"""My Perfect Fire Red: build the Battle Tower set pool.
Usage: mpfr_tower_pool.py tower_pool.txt  -> writes src/data/mpfr_tower_mons.h
Pool format: see the header of tower_pool.txt. Trainers keep Emerald names/classes; their
mon sets are rebuilt here from the tiers, themed by facility class (deterministic)."""
import re, sys, random, os, struct, subprocess
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/'
def C(prefix, name):
    n = name.replace("'", '').replace('.', '').replace('é', 'E').replace('♀', '_F').replace('♂', '_M')
    n = re.sub(r'[^A-Za-z0-9]+', '_', n).strip('_').upper()
    return prefix + n
EV = {'A': (4,252,0,0,0,252), 'S': (4,0,0,252,0,252), 'PA': (252,252,0,0,4,0),
      'PS': (252,0,0,252,4,0), 'PD': (252,0,252,0,4,0), 'SD': (252,0,4,0,252,0)}
# TRAINER_PARTY_EVS order is HP, Atk, Def, Spe, SpA, SpD
def evs(code):
    hp, at, df, sa, sd, sp = EV[code]
    return 'TRAINER_PARTY_EVS(%d, %d, %d, %d, %d, %d)' % (hp, at, df, sp, sa, sd)
SPECIAL_SPECIES = {'Tauros-Paldea-Aqua': 'SPECIES_TAUROS_PALDEA_AQUA', 'Mr. Mime': 'SPECIES_MR_MIME',
                   'Mr. Rime': 'SPECIES_MR_RIME', "Sirfetch'd": 'SPECIES_SIRFETCHD', 'Porygon-Z': 'SPECIES_PORYGON_Z',
                   'Dudunsparce': 'SPECIES_DUDUNSPARCE_TWO_SEGMENT'}
def parse(path):
    tiers = {}; cur = None
    for ln in open(path, encoding='utf-8'):
        ln = ln.split('#')[0].strip()
        if not ln: continue
        m = re.match(r'\[(T\d)\]', ln)
        if m: cur = m.group(1); tiers[cur] = []; continue
        head, abil, nat, ev, moves = [x.strip() for x in ln.split('|')]
        sp, item = [x.strip() for x in head.split('@')]
        mv = [x.strip() for x in moves.split('/')]
        tiers[cur].append(dict(name=sp, species=SPECIAL_SPECIES.get(sp, C('SPECIES_', sp)), item=C('ITEM_', item),
                               ability=C('ABILITY_', abil), nature=C('NATURE_', nat), ev=ev,
                               moves=[C('MOVE_', x) for x in mv]))
    return tiers
def constants():
    txt = ''
    for f in ['include/constants/species.h', 'include/constants/items.h', 'include/constants/abilities.h', 'include/constants/moves.h', 'include/constants/pokemon.h']:
        txt += open(R + f).read()
    return set(re.findall(r'\b((?:SPECIES|ITEM|ABILITY|MOVE|NATURE)_[A-Z0-9_]+)\b', txt))
# facility class -> preferred types (TYPE_ names)
THEME = {
 'BUG_CATCHER': ['BUG'], 'BUG_MANIAC': ['BUG', 'POISON'], 'SAILOR': ['WATER', 'FIGHTING'], 'FISHERMAN': ['WATER'],
 'SWIMMER_M': ['WATER'], 'SWIMMER_F': ['WATER'], 'TUBER_M': ['WATER'], 'TUBER_F': ['WATER', 'FAIRY'],
 'SWIMMING_TRIATHLETE_M': ['WATER'], 'SWIMMING_TRIATHLETE_F': ['WATER'], 'KINDLER': ['FIRE'],
 'HIKER': ['ROCK', 'GROUND'], 'RUIN_MANIAC': ['ROCK', 'GROUND', 'STEEL'], 'BIRD_KEEPER': ['FLYING'],
 'DRAGON_TAMER': ['DRAGON'], 'PSYCHIC_M': ['PSYCHIC'], 'PSYCHIC_F': ['PSYCHIC', 'FAIRY'], 'HEX_MANIAC': ['GHOST', 'DARK'],
 'BLACK_BELT': ['FIGHTING'], 'BATTLE_GIRL': ['FIGHTING'], 'EXPERT_M': ['FIGHTING', 'STEEL'], 'EXPERT_F': ['FIGHTING', 'PSYCHIC'],
 'AROMA_LADY': ['GRASS', 'FAIRY'], 'PICNICKER': ['GRASS', 'NORMAL'], 'GUITARIST': ['ELECTRIC'], 'PARASOL_LADY': ['WATER', 'FAIRY'],
 'NINJA_BOY': ['DARK', 'POISON', 'BUG'], 'BEAUTY': ['FAIRY', 'WATER'], 'COLLECTOR': ['DRAGON', 'ROCK'], 'POKEMANIAC': ['DRAGON', 'GROUND'],
 'CAMPER': ['GROUND', 'FIRE'], 'CYCLING_TRIATHLETE_M': ['ELECTRIC', 'STEEL'], 'CYCLING_TRIATHLETE_F': ['ELECTRIC', 'FLYING'],
 'RUNNING_TRIATHLETE_M': ['FIGHTING', 'NORMAL'], 'RUNNING_TRIATHLETE_F': ['FIGHTING', 'FLYING'], 'GENTLEMAN': ['STEEL', 'NORMAL'],
 'LADY': ['FAIRY', 'NORMAL'], 'RICH_BOY': ['NORMAL', 'STEEL'], 'SCHOOL_KID_M': ['PSYCHIC', 'ELECTRIC'], 'SCHOOL_KID_F': ['GRASS', 'PSYCHIC'],
 'PKMN_RANGER_M': ['GRASS', 'GROUND'], 'PKMN_RANGER_F': ['GRASS', 'WATER'], 'POKEFAN_M': ['NORMAL', 'ELECTRIC'], 'POKEFAN_F': ['NORMAL', 'FAIRY'],
}
TYPES = ['NONE','NORMAL','FIGHTING','FLYING','POISON','GROUND','ROCK','BUG','GHOST','STEEL','MYSTERY','FIRE','WATER','GRASS','ELECTRIC','PSYCHIC','ICE','DRAGON','DARK','FAIRY','STELLAR']
def rom_species_info():
    sys.path.insert(0, R + 'tools'); 
    s = open(R + 'include/constants/species.h').read(); vals = {}; cur = -1
    for m in re.finditer(r'^\s*(SPECIES_[A-Z0-9_]+)\s*(?:=\s*([^,]+))?,', s, re.M):
        n, v = m.group(1), m.group(2)
        if v is None: cur += 1
        else:
            v = v.strip(); cur = int(v, 0) if re.match(r'^(0x)?[0-9a-fA-F]+$', v) else vals[v]
        vals[n] = cur
    out = subprocess.check_output(['arm-none-eabi-nm', '-S', R + 'pokefirered.elf']).decode()
    addr = int([l for l in out.splitlines() if l.endswith(' gSpeciesInfo')][0].split()[0], 16)
    rom = open(R + 'pokefirered.gba', 'rb').read(); base = addr - 0x08000000
    info = {}
    for n, i in vals.items():
        o = base + i * 264
        info[n] = (rom[o] > 0, {TYPES[rom[o + 6]], TYPES[rom[o + 7]]})
    return info
def trainers():
    t = open(R + 'src/data/battle_frontier/battle_frontier_trainers.h').read()
    return re.findall(r'\[(FRONTIER_TRAINER_[A-Z0-9_]+)\] = \{\s*\.facilityClass = FACILITY_CLASS_([A-Z0-9_]+)', t)
def tier_mix(i):
    if i < 100: return [('T1', 8), ('T2', 2)]
    if i < 160: return [('T1', 2), ('T2', 8)]
    if i < 220: return [('T2', 2), ('T3', 8)]  # SUPER tier starts at trainer 160
    if i < 260: return [('T3', 6), ('T4', 4)]
    return [('T3', 3), ('T4', 7)]
def main():
    tiers = parse(sys.argv[1]); known = constants(); info = rom_species_info()
    mons = []; idx = {}
    bad = []
    for t in ['T1', 'T2', 'T3', 'T4']:
        idx[t] = []
        for m in tiers[t]:
            for k in [m['species'], m['item'], m['ability'], m['nature']] + m['moves']:
                if k not in known: bad.append((m['name'], k))
            if m['species'] in info and not info[m['species']][0]: bad.append((m['name'], 'DISABLED ' + m['species']))
            idx[t].append(len(mons)); mons.append(m)
    if bad:
        for b in bad: print('BAD', b)
        sys.exit(1)
    rng = random.Random(20261207)
    tr = trainers(); assert len(tr) == 300, len(tr)
    sets = []
    for i, (tid, cls) in enumerate(tr):
        theme = set(THEME.get(cls, []))
        chosen = []
        for t, n in tier_mix(i):
            pool = idx[t][:]
            themed = [j for j in pool if info.get(mons[j]['species'], (1, set()))[1] & theme]
            rng.shuffle(pool); rng.shuffle(themed)
            want = (n + 1) // 2 if theme else 0
            pick = []
            def ok(j, strict):
                cur = chosen + pick
                if j in cur or any(mons[k]['species'] == mons[j]['species'] for k in cur): return False
                return not strict or all(mons[k]['item'] != mons[j]['item'] for k in cur)
            for j in themed:
                if len(pick) >= want: break
                if ok(j, True): pick.append(j)
            for strict in (True, False):
                for j in pool:
                    if len(pick) >= n: break
                    if ok(j, strict): pick.append(j)
            chosen += pick
        # need >= 4 distinct species and items for doubles picks
        assert len({mons[j]['species'] for j in chosen}) >= 6 and len({mons[j]['item'] for j in chosen}) >= 5, (tid, chosen)
        sets.append((tid, chosen))
    o = ['// Generated by tools/mpfr_tower_pool.py from tower_pool.txt. Do not edit by hand.', '']
    o.append('const struct TrainerMon gMpfrTowerMons[] =\n{')
    for j, m in enumerate(mons):
        o.append('    [%d] = { // %s' % (j, m['name']))
        o.append('        .species = %s,' % m['species'])
        o.append('        .moves = {%s},' % ', '.join(m['moves'] + ['MOVE_NONE'] * (4 - len(m['moves']))))
        o.append('        .heldItem = %s,' % m['item'])
        o.append('        .ability = %s,' % m['ability'])
        o.append('        .ev = %s,' % evs(m['ev']))
        o.append('        .nature = %s,' % m['nature'])
        o.append('        .ball = BALL_POKE,')
        o.append('    },')
    o.append('};\n')
    for tid, ch in sets:
        o.append('static const u16 sMpfrSet_%s[] = {%s, 0xFFFF};' % (tid, ', '.join(map(str, ch))))
    o.append('\nconst u16 *const gMpfrTowerTrainerMonSets[FRONTIER_TRAINERS_COUNT] =\n{')
    for tid, ch in sets:
        o.append('    [%s] = sMpfrSet_%s,' % (tid, tid))
    o.append('};')
    open(R + 'src/data/mpfr_tower_mons.h', 'w').write('\n'.join(o) + '\n')
    print('sets', len(mons), {t: len(v) for t, v in idx.items()})
main()
