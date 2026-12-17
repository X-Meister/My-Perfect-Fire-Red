#!/usr/bin/env python3
"""Paradox Kanto Pokedex exporter.

Reads the built ROM + ELF (make firered RELEASE=1) and the repo's map/script data,
and writes data.json for the Pokedex page (tools/mpfr_pokedex/page/index.html).

    make firered RELEASE=1 -j$(nproc)
    python3 tools/mpfr_pokedex/export.py [out_dir]

Species, stats, abilities, evolutions and level-up moves come from the ROM itself, so the
page always matches the build. Locations come from src/data/wild_encounters.json (FireRed
tables), the static table in src/mpfr_statics.c, roamers in src/roamer.c, in-game trades
(src/data/trade.h) and gift/static commands in the FireRed map scripts. Items come from
item balls (not the returning sparkles or hidden items), marts and giveitem gifts, plus
wild held items. EXTRA_* below are the few sources the parser can't see.
"""
import json, os, re, struct, subprocess, sys, collections

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'tools', 'mpfr_pokedex', 'page')
ROM = open(os.path.join(ROOT, 'pokefirered-release.gba'), 'rb').read()
ELF = os.path.join(ROOT, 'pokefirered-release.elf')

def rd(path):
    return open(os.path.join(ROOT, path), encoding='utf-8', errors='replace').read()

# ---------------------------------------------------------------- struct layout (compiled by gcc)
def layout():
    s = '/tmp/mpfr_pokedex_layout.s'
    cmd = ['arm-none-eabi-gcc', '-iquote', 'include', '-I', 'tools/agbcc/include', '-DMODERN=1', '-DTESTING=0',
           '-DFIRERED', '-DRELEASE', '-std=gnu17', '-mthumb', '-mthumb-interwork', '-O2', '-mabi=apcs-gnu',
           '-mtune=arm7tdmi', '-march=armv4t', '-S', 'tools/mpfr_pokedex/layout.c', '-o', s]
    subprocess.run(cmd, cwd=ROOT, check=True)
    out, cur = {}, None
    names = re.findall(r'const int (\w+) =', rd('tools/mpfr_pokedex/layout.c').replace('O(', 'X('))
    for l in open(s).read().splitlines():
        m = re.match(r'^(\w+):', l)
        if m: cur = m.group(1); continue
        m = re.match(r'\s+\.word\s+(-?\d+)', l)
        if m and cur and cur not in out: out[cur] = int(m.group(1))
        if m and cur: LISTS.setdefault(cur, []).append(int(m.group(1)))
    return collections.defaultdict(int, out)   # zero-valued constants land in .bss
LISTS = {}
L = layout()

SYMS = {}
for line in subprocess.run(['arm-none-eabi-nm', ELF], capture_output=True, text=True).stdout.splitlines():
    p = line.split()
    if len(p) == 3: SYMS[p[2]] = int(p[0], 16)

def off(addr): return addr - 0x08000000
def u8(a): return ROM[off(a)]
def u16(a): return struct.unpack_from('<H', ROM, off(a))[0]
def u32(a): return struct.unpack_from('<I', ROM, off(a))[0]

# ---------------------------------------------------------------- charmap
CH = {}
for l in rd('charmap.txt').splitlines():
    m = re.match(r"^'(.+)'\s*=\s*([0-9A-F]{2})\s*$", l)
    if m and int(m.group(2), 16) not in CH:
        c = m.group(1).replace("\\'", "'")
        CH[int(m.group(2), 16)] = c
CH[0x00] = ' '
SPECIAL = {0xFE: ' ', 0xFA: ' ', 0xFB: ' ', 0xB4: "'", 0xB0: '...', 0xB5: '♂', 0xB6: '♀', 0xBA: '/', 0x53: 'PK', 0x54: 'MN'}
def text(addr, maxlen=400):
    out = []
    a = off(addr)
    for i in range(maxlen):
        b = ROM[a + i]
        if b == 0xFF: break
        if b == 0xFC:  # control code: skip it and its arg
            break
        out.append(SPECIAL.get(b, CH.get(b, '')))
    return re.sub(r'\s+', ' ', ''.join(out)).strip()

# ---------------------------------------------------------------- enums from headers
def enum_values(src, enum_name):
    m = re.search(r'enum\s+(?:__attribute__\(\(\w+\)\)\s+)?' + enum_name + r'\s*\{(.*?)\};', src, re.S)
    vals, n = {}, 0
    for item in re.sub(r'//[^\n]*|/\*.*?\*/', '', m.group(1), flags=re.S).split(','):
        item = item.strip()
        if not item or item.startswith('#'): continue
        if '=' in item:
            k, v = [x.strip() for x in item.split('=', 1)]
            try: n = int(v, 0)
            except ValueError: n = vals.get(v, n)
        else: k = item
        vals[k] = n; n += 1
    return {v: k for k, v in vals.items()}
PK = rd('include/constants/pokemon.h')
EVO_METHOD = enum_values(PK, 'EvolutionMethods')
EVO_COND = enum_values(PK, 'EvolutionConditions')
COND_END = max(EVO_COND)  # CONDITIONS_END is the enum's last entry

SPECIES = {}  # id -> constant
for k, v in re.findall(r'^\s*(SPECIES_\w+)\s*=\s*(\d+),', rd('include/constants/species.h'), re.M):
    SPECIES.setdefault(int(v), k)
CONST2ID = {v: k for k, v in SPECIES.items()}
for k, v in re.findall(r'^\s*(SPECIES_\w+)\s*=\s*(SPECIES_\w+),', rd('include/constants/species.h'), re.M):
    if v in CONST2ID: CONST2ID.setdefault(k, CONST2ID[v])   # aliases like SPECIES_CASTFORM
MAPSEC_ITEMS = {}

# ---------------------------------------------------------------- ROM tables
def type_name(t): return text(SYMS['gTypesInfo'] + t * L['size_TypeInfo'] + L['off_TypeInfo_name'], 10).title()
def move_name(m): return text(u32(SYMS['gMovesInfo'] + m * L['size_MoveInfo'] + L['off_MoveInfo_name']), 20)
def ability_name(a): return text(SYMS['gAbilitiesInfo'] + a * L['size_AbilityInfo'] + L['off_AbilityInfo_name'], 20)
def ability_desc(a): return text(u32(SYMS['gAbilitiesInfo'] + a * L['size_AbilityInfo'] + L['off_AbilityInfo_description']), 120)
def item_base(i): return SYMS['gItemsInfo'] + i * L['size_ItemInfo']
def item_name(i): return text(u32(item_base(i) + L['off_ItemInfo_name']), 24)
def item_desc(i):
    p = u32(item_base(i) + L['off_ItemInfo_description'])
    return text(p, 120) if 0x08000000 <= p < 0x0A000000 else ''
def item_price(i): return u32(item_base(i) + L['off_ItemInfo_price'])

ITEMS = {}
for k, v in re.findall(r'^\s*(ITEM_\w+)\s*=\s*(\d+),', rd('include/constants/items.h'), re.M):
    ITEMS.setdefault(k, int(v))
for k, v in re.findall(r'^\s*#define\s+(ITEM_\w+)\s+(ITEM_\w+)\s*$', rd('include/constants/items.h'), re.M):
    if v in ITEMS: ITEMS.setdefault(k, ITEMS[v])
MOVES = {}
for k, v in re.findall(r'^\s*(MOVE_\w+)\s*=\s*(\d+),', rd('include/constants/moves.h'), re.M):
    MOVES.setdefault(k, int(v))

FORM_WORDS = {'ALOLA': 'Alolan', 'GALAR': 'Galarian', 'HISUI': 'Hisuian', 'PALDEA': 'Paldean'}
SKIP_FORMS = ('_MEGA', '_GMAX', '_PRIMAL', '_POWERED', '_TOTEM', '_BATTLE_BOND', '_ETERNAMAX', '_ULTRA')
def form_label(const, name):
    rest = const[len('SPECIES_'):]
    for k, w in FORM_WORDS.items():
        if rest.endswith('_' + k) or ('_' + k + '_') in rest:
            return w
    return ''

def species(sid):
    b = SYMS['gSpeciesInfo'] + sid * L['size_SpeciesInfo']
    if u8(b + L['off_SpeciesInfo_baseHP']) == 0: return None
    st = [u8(b + L['off_SpeciesInfo_baseHP'] + i) for i in range(6)]  # HP Atk Def Spe SpA SpD
    ty = [u8(b + L['off_SpeciesInfo_types'] + i * L['size_Type']) for i in range(2)]
    ab = [u16(b + L['off_SpeciesInfo_abilities'] + i * L['size_Ability']) for i in range(3)]
    name = text(b + L['off_SpeciesInfo_speciesName'], 13)
    dex = u16(b + L['off_SpeciesInfo_height'] - 2)
    lp = u32(b + L['off_SpeciesInfo_levelUpLearnset'])
    moves = []
    if lp:
        a = lp
        for _ in range(200):
            mv = u16(a + L['off_LevelUpMove_move']); lv = u16(a + L['off_LevelUpMove_level'])
            if mv == 0xFFFF: break
            moves.append([lv, move_name(mv)])
            a += L['size_LevelUpMove']
    evos = []
    ep = u32(b + L['off_SpeciesInfo_evolutions'])
    if ep:
        a = ep
        for _ in range(20):
            meth = u16(a + L['off_Evolution_method'])
            if meth == 0xFFFF: break
            par = u16(a + L['off_Evolution_param']); tgt = u16(a + L['off_Evolution_targetSpecies'])
            cp = u32(a + L['off_Evolution_params']); conds = []
            if cp:
                c = cp
                for _ in range(8):
                    cond = u16(c)
                    if cond == COND_END or cond == 0xFFFF: break
                    conds.append((cond, u16(c + 2), u16(c + 4), u16(c + 6)))
                    c += 8
            evos.append((meth, par, tgt, conds))
            a += L['size_Evolution']
    held = (u16(b + L['off_SpeciesInfo_itemCommon']), u16(b + L['off_SpeciesInfo_itemRare']))
    pic = (u32(b + L['off_SpeciesInfo_frontPic']), u32(b + L['off_SpeciesInfo_palette']))
    return dict(stats=st, types=ty, abilities=ab, name=name, dex=dex, moves=moves, evos=evos, held=held, pic=pic,
                catch=u8(b + L['off_SpeciesInfo_catchRate']))

ALL = {}
for sid, const in SPECIES.items():
    if sid == 0 or const in ('SPECIES_EGG',): continue
    info = species(sid)
    if info: ALL[sid] = dict(info, const=const)

def disp(sid):
    s = ALL[sid]; f = form_label(s['const'], s['name'])
    return (f + ' ' + s['name']) if f else s['name']

GENDER = {0x00: 'male', 0xFE: 'female'}
def evo_text(meth, par, conds):
    m = EVO_METHOD.get(meth, '')
    parts = []
    if m == 'EVO_LEVEL': parts.append(f'Level {par}' if par > 1 else 'Level up')
    elif m == 'EVO_ITEM': parts.append(f'Use {item_name(par)}')
    elif m == 'EVO_TRADE': parts.append('Trade')
    elif m == 'EVO_LEVEL_BATTLE_ONLY': parts.append(f'Level {par} (in battle)')
    elif m == 'EVO_BATTLE_END': parts.append('After a battle')
    elif m == 'EVO_SPIN': parts.append('Spin around')
    elif m == 'EVO_SCRIPT_TRIGGER': parts.append('Special event')
    elif m == 'EVO_SPLIT_FROM_EVO': parts.append('Appears when it evolves, with a free party slot and a Poké Ball')
    else: parts.append(m.replace('EVO_', '').replace('_', ' ').title())
    for c, a1, a2, a3 in conds:
        cn = EVO_COND.get(c, '')
        if cn == 'IF_MIN_FRIENDSHIP': parts.append('high friendship')
        elif cn == 'IF_GENDER': parts.append(GENDER.get(a1, '') + ' only')
        elif cn == 'IF_HOLD_ITEM': parts.append(f'holding {item_name(a1)}')
        elif cn == 'IF_KNOWS_MOVE': parts.append(f'knowing {move_name(a1)}')
        elif cn == 'IF_USED_MOVE_X_TIMES': parts.append(f'after using {move_name(a1)} {a2} times')
        elif cn == 'IF_SPECIES_IN_PARTY': parts.append(f'with {disp(a1) if a1 in ALL else "?"} in the party')
        elif cn == 'IF_TYPE_IN_PARTY': parts.append(f'with a {type_name(a1)}-type in the party')
        elif cn == 'IF_ATK_GT_DEF': parts.append('Attack > Defense')
        elif cn == 'IF_ATK_EQ_DEF': parts.append('Attack = Defense')
        elif cn == 'IF_ATK_LT_DEF': parts.append('Attack < Defense')
        elif cn == 'IF_CRITICAL_HITS_GE': parts.append(f'after {a1} critical hits in one battle')
        elif cn == 'IF_RECOIL_DAMAGE_GE': parts.append(f'after taking {a1} recoil damage')
        elif cn == 'IF_CURRENT_DAMAGE_GE': parts.append(f'after losing {a1} HP')
        elif cn == 'IF_MIN_BEAUTY': parts.append('high Beauty')
        elif cn == 'IF_AMPED_NATURE': parts.append('Amped natures')
        elif cn == 'IF_LOW_KEY_NATURE': parts.append('Low Key natures')
        elif cn.startswith('IF_PID'): parts.append('depends on personality (random)')
        elif cn == 'IF_WEATHER': parts.append('in rain or fog')
        elif cn == 'IF_DEFEAT_X_WITH_ITEMS': parts.append(f'after defeating {a3} {disp(a1) if a1 in ALL else "?"} holding {item_name(a2)}')
        elif cn == 'IF_BAG_ITEM_COUNT': parts.append(f'with {a2} {item_name(a1)} in the bag')
        elif cn == 'IF_MIN_OVERWORLD_STEPS': parts.append(f'after walking {a1} steps with it')
        elif cn == 'IF_IN_MAP' or cn == 'IF_IN_MAPSEC': parts.append('in a special place')
        elif cn: parts.append(cn.replace('IF_', '').replace('_', ' ').lower())
    return ', '.join(p for p in parts if p)

# ---------------------------------------------------------------- map names
MAPS = {}   # MAP_ID -> dir
for d in os.listdir(os.path.join(ROOT, 'data/maps')):
    p = os.path.join(ROOT, 'data/maps', d, 'map.json')
    if d.endswith('_Frlg') and os.path.exists(p):
        MAPS[json.load(open(p))['id']] = d
WORD = {'Pokemon': 'Pokémon', 'Ssanne': 'S.S. Anne', 'Mt': 'Mt.', 'Digletts': "Diglett's", 'Copycats': "Copycat's",
        'Oaks': "Oak's", 'Rivals': "Rival's", 'Players': "Player's", 'Bills': "Bill's"}
def pretty_dir(d):
    d = re.sub(r'_Frlg$', '', d)
    out = []
    for part in d.split('_'):
        words = re.findall(r'[A-Z]?[a-z]+|[A-Z]+(?![a-z])|\d+[A-Z]?F?|\d+', part)
        for w in words:
            m = re.match(r'^Route(\d+)$', part)
            out.append(WORD.get(w, w))
    s = ' '.join(out)
    s = re.sub(r'Route (\d+)', r'Route \1', s)
    s = re.sub(r'\b(One|Two|Three|Four|Five|Six|Seven) Island (?!Harbor|House|Mart|Pokémon|Loreleis|Joyful|Unused|Port)(?=\w)', '', s) if not re.match(r'^(One|Two|Three|Four|Five|Six|Seven) Island$', s) else s
    s = re.sub(r'Room\s?\d+$', '', s).strip()
    s = s.replace('Route ', 'Route ').replace('  ', ' ')
    return s
def map_name(map_id): return pretty_dir(MAPS[map_id]) if map_id in MAPS else map_id
def region_of(d):
    if re.match(r'^(One|Two|Three|Four|Five|Six|Seven)Island|^MtEmber|^NavelRock|^BirthIsland', d): return 'Sevii Islands'
    return 'Kanto'

# ---------------------------------------------------------------- locations
LOC = collections.defaultdict(list)   # species id -> [ {r,p,m,l,c,n} ]
def add_loc(sid, region, place, how, lv='', pct='', note=''):
    if sid not in ALL: return
    e = dict(r=region, p=place, m=how, l=str(lv), c=pct, n=note)
    if e not in LOC[sid]: LOC[sid].append(e)

wild = json.load(open(os.path.join(ROOT, 'src/data/wild_encounters.json')))
grp = wild['wild_encounter_groups'][0]
rates = {f['type']: f['encounter_rates'] for f in grp['fields']}
METH = {'land_mons': 'Grass / cave', 'water_mons': 'Surfing', 'rock_smash_mons': 'Rock Smash'}
acc = collections.OrderedDict()
room_count = collections.Counter()
for e in grp['encounters']:
    if 'FireRed' not in e.get('base_label', '') or e['map'] not in MAPS: continue
    room_count[map_name(e['map'])] += 1
for e in grp['encounters']:
    if 'FireRed' not in e.get('base_label', '') or e['map'] not in MAPS: continue
    place = map_name(e['map']); reg = region_of(MAPS[e['map']])
    for k, v in e.items():
        if not k.endswith('_mons'): continue
        mons = v['mons']
        if k == 'fishing_mons':
            for gname, idx in (('Old Rod', range(0, 2)), ('Good Rod', range(2, 5)), ('Super Rod', range(5, 10))):
                tot = sum(rates[k][i] for i in idx)
                for i in idx:
                    mo = mons[i]; key = (reg, place, gname, mo['species'])
                    r = acc.setdefault(key, [0, 99, 0]); r[0] += rates[k][i] * 100 / tot
                    r[1] = min(r[1], mo['min_level']); r[2] = max(r[2], mo['max_level'])
        elif k == 'hidden_mons':
            how = 'Poké Radar (water)' if v.get('encounter_rate') == 1 else 'Poké Radar'
            tot = sum(rates[k])
            for i, mo in enumerate(mons):
                if mo['species'] == 'SPECIES_NONE': continue
                key = (reg, place, how, mo['species'])
                r = acc.setdefault(key, [0, 99, 0]); r[0] += rates[k][i] * 100 / tot
                r[1] = min(r[1], mo['min_level']); r[2] = max(r[2], mo['max_level'])
        else:
            tot = sum(rates[k])
            for i, mo in enumerate(mons):
                key = (reg, place, METH[k], mo['species'])
                r = acc.setdefault(key, [0, 99, 0]); r[0] += rates[k][i] * 100 / tot
                r[1] = min(r[1], mo['min_level']); r[2] = max(r[2], mo['max_level'])
for (reg, place, how, sp), (p, a, b) in acc.items():
    p = p / room_count[place]
    add_loc(CONST2ID.get(sp), reg, place, how, a if a == b else f'{a}-{b}', (round(p) if p >= 1 else round(p, 1)))

# statics table (src/mpfr_statics.c)
for m in re.finditer(r'\{\s*MAPID\((MAP_\w+)\),\s*(SPECIES_\w+),\s*(\d+),\s*(TRUE|FALSE),\s*(\w+),\s*(\w+)', rd('src/mpfr_statics.c')):
    mid, sp, lv, paradox, r1, r2 = m.groups()
    note = []
    for r in (r1, r2):
        if r.startswith('SPECIES_') and r != 'SPECIES_NONE': note.append(f'needs {disp(CONST2ID[r])} caught')
    if paradox == 'TRUE': note.append('3 perfect IVs')
    note.append('after the Hall of Fame')
    add_loc(CONST2ID.get(sp), region_of(MAPS.get(mid, '')), map_name(mid), 'Paradox encounter' if paradox == 'TRUE' else 'Legendary encounter', lv, '', ', '.join(note))
# postgame starter lines (src/mpfr_statics.c, MpfrMaybeStarterEncounter)
st = rd('src/mpfr_statics.c')
pct = int(re.search(r'#define MPFR_STARTER_LINE_PERCENT (\d+)', st).group(1))
LINES = {}
for name, body in re.findall(r'struct MpfrStarterLine (\w+)\[\]\s*=\s*\{(.*?)\n\};', st, re.S):
    LINES[name] = re.findall(r'\{\s*\{\s*(\w+),\s*(\w+),\s*(\w+)\s*\},\s*(\w+),\s*\{\s*(\d+),\s*(\d+),\s*(\d+)\s*\},\s*\{\s*(\d+),\s*(\d+),\s*(\d+)\s*\}', body)
for mid, surf, lname in re.findall(r'\{\s*MAPID\((MAP_\w+)\),\s*(TRUE|FALSE),\s*(\w+)\s*\}', st):
    for ln in LINES.get(lname, []):
        sp = list(ln[:3]); alt = ln[3]; lo = ln[4:7]; hi = ln[7:10]
        for k in range(3):
            share = pct / 3
            finals = [sp[k]] + ([alt] if k == 2 and alt != 'SPECIES_NONE' else [])
            for f in finals:
                add_loc(CONST2ID.get(f), region_of(MAPS.get(mid, '')), map_name(mid), 'Surfing' if surf == 'TRUE' else 'Grass / cave',
                        f'{lo[k]}-{hi[k]}', round(share / len(finals), 1), 'after the Hall of Fame')
# roamers
m = re.search(r'sMpfrRoamers\[\]\s*=\s*\{([^}]*)\}', rd('src/roamer.c'))
if m:
    for sp in re.findall(r'SPECIES_\w+', m.group(1)):
        add_loc(CONST2ID.get(sp), 'Kanto', 'Roaming Kanto', 'Roaming', '', '', 'released after your first Champion win')
# trades
tr = rd('src/data/trade.h')
TRADES = {}
for m in re.finditer(r'\[(INGAME_TRADE_\w+)\]\s*=\s*\{(.*?)\n\s*\},', tr, re.S):
    sp = re.search(r'\.species\s*=\s*(SPECIES_\w+)', m.group(2)); rq = re.search(r'\.requestedSpecies\s*=\s*(SPECIES_\w+)', m.group(2))
    if sp and rq: TRADES[m.group(1)] = (sp.group(1), rq.group(1))
# map scripts
GIFT_SKIP = ('SPECIES_NONE',)
for d in sorted(MAPS.values()):
    p = os.path.join(ROOT, 'data/maps', d, 'scripts.inc')
    if not os.path.exists(p): continue
    src = open(p, encoding='utf-8', errors='replace').read()
    place = pretty_dir(d); reg = region_of(d)
    for t in re.findall(r'setvar VAR_0x8008, (INGAME_TRADE_\w+)', src):
        if t in TRADES:
            sp, rq = TRADES[t]
            add_loc(CONST2ID.get(sp), reg, place, 'Trade', '', '', f'trade your {disp(CONST2ID[rq])}')
    for cmd, sp, lv in re.findall(r'^\s*(givemon|giveegg|setwildbattle|seteventmon|setvar (?:VAR_TEMP_1|VAR_0x8009),)\s*(SPECIES_\w+)(?:,\s*(\d+))?', src, re.M):
        if sp in GIFT_SKIP: continue
        how = {'giveegg': 'Egg gift', 'setwildbattle': 'Static encounter', 'seteventmon': 'Static encounter'}.get(cmd, 'Gift')
        if 'GameCorner' in d: how = 'Game Corner prize'
        if 'PokemonLab_ExperimentRoom' in d or (d == 'Route4_Frlg' and cmd.startswith('setvar')): how = 'Fossil revival'
        add_loc(CONST2ID.get(sp), reg, place, how, lv or '')
# ---- sources the parser can't see (keep short; update when the game changes)
EXTRA_LOCATIONS = [
    ('SPECIES_BULBASAUR', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Kanto region'),
    ('SPECIES_CHARMANDER', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Kanto region'),
    ('SPECIES_SQUIRTLE', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Kanto region'),
    ('SPECIES_CHIKORITA', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Johto region'),
    ('SPECIES_CYNDAQUIL', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Johto region'),
    ('SPECIES_TOTODILE', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Johto region'),
    ('SPECIES_TREECKO', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Hoenn region'),
    ('SPECIES_TORCHIC', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Hoenn region'),
    ('SPECIES_MUDKIP', 'Kanto', "Professor Oak's Lab", 'Starter', 5, 'pick the Hoenn region'),
]
for sp, reg, place, how, lv, note in EXTRA_LOCATIONS:
    add_loc(CONST2ID.get(sp), reg, place, how, lv, '', note)

# ---------------------------------------------------------------- which species to list
evo_to = collections.defaultdict(list); evo_from = collections.defaultdict(list)
for sid, s in ALL.items():
    for meth, par, tgt, conds in s['evos']:
        if tgt in ALL and EVO_METHOD.get(meth) != 'EVO_NONE':
            how = evo_text(meth, par, conds)
            if 'special place' in how: continue   # map/region-locked (Hoenn/Alola maps): not possible in this game
            if (tgt, how) not in evo_to[sid]: evo_to[sid].append((tgt, how))
            if (sid, how) not in evo_from[tgt]: evo_from[tgt].append((sid, how))
listed = set(LOC)
changed = True
while changed:
    changed = False
    for sid in list(listed):
        for t, _ in evo_to[sid] + evo_from[sid]:
            if t not in listed and not any(ALL[t]['const'].endswith(f) or f + '_' in ALL[t]['const'] for f in SKIP_FORMS):
                listed.add(t); changed = True

# ---------------------------------------------------------------- items
ITEM_SRC = collections.defaultdict(list)
def add_item(const, how, place, note=''):
    if const not in ITEMS or const in ('ITEM_NONE',): return
    e = dict(m=how, p=place, n=note)
    if e not in ITEM_SRC[const]: ITEM_SRC[const].append(e)
# item-ball scripts: label -> item (finditem)
FIND = {}
SCRIPT_SRC = {}
for root in ('data/scripts', 'data/maps'):
    for dp, _, fs in os.walk(os.path.join(ROOT, root)):
        for f in fs:
            if f.endswith('.inc'):
                SCRIPT_SRC[os.path.relpath(os.path.join(dp, f), ROOT)] = open(os.path.join(dp, f), encoding='utf-8', errors='replace').read()
for path, src in SCRIPT_SRC.items():
    for lab, it in re.findall(r'^(\w+)::?\s*\n\s*finditem (ITEM_\w+)', src, re.M):
        FIND[lab] = it
for mid, d in MAPS.items():
    j = json.load(open(os.path.join(ROOT, 'data/maps', d, 'map.json')))
    for o in j.get('object_events', []):
        if o.get('graphics_id') == 'OBJ_EVENT_GFX_ITEM_BALL' and o.get('script') in FIND:
            add_item(FIND[o['script']], 'Item ball', pretty_dir(d))
# marts: list label -> items; conditions from goto_if lines that lead to the pokemart's script
COND_WORDS = [(r'FLAG_SYS_GAME_CLEAR', 'after becoming Champion'), (r'VAR_MPFR_TRIO_STAGE, 4', 'after the Paradox story opens'),
              (r'VAR_MAP_SCENE_TWO_ISLAND', 'after helping out on Two Island')]
def mart_condition(src, script_label):
    for line in src.splitlines():
        if re.search(r'goto_if\w*\s.*\b' + re.escape(script_label) + r'\b', line):
            m = re.search(r'goto_if_ge VAR_RESULT, (\d+),', line)
            if m: return f'with {m.group(1)}+ badges'
            for pat, words in COND_WORDS:
                if re.search(pat, line): return words
    return ''
def mart_place(path):
    m = re.match(r'data/maps/(\w+)/scripts.inc', path)
    if m: return pretty_dir(m.group(1))
    return {'data/scripts/mpfr_mega_stones.inc': 'Indigo Plateau Pokémon Center (Mega Stone seller)',
            'data/scripts/mpfr_tms.inc': 'Indigo Plateau Pokémon Center (postgame aide)'}.get(path, '')
def frlg_script(path):
    if 'debug' in path: return False
    if path.startswith('data/maps/') and not path.split('/')[2].endswith('_Frlg'): return False
    if path.startswith('data/scripts/') and not os.path.basename(path).startswith('mpfr_'): return False
    return True
for path, src in SCRIPT_SRC.items():
    if not frlg_script(path): continue
    for lab in re.findall(r'^\s*pokemart (\w+)', src, re.M):
        m = re.search(r'^' + re.escape(lab) + r'::?\s*\n((?:\s*\.2byte \w+\s*\n)+)', src, re.M)
        if not m: continue
        place = mart_place(path)
        if not place: continue
        # script label that runs this pokemart
        before = src[:src.find('pokemart ' + lab)]
        sl = re.findall(r'^(\w+)::?\s*$', before, re.M)
        cond = mart_condition(src, sl[-1]) if sl else ''
        if place.startswith('Indigo') and 'Postgame' in lab: cond = 'after becoming Champion'
        for it in re.findall(r'\.2byte (ITEM_\w+)', m.group(1)):
            add_item(it, 'Shop', place, cond)
# extra Poke Balls every ball-selling mart adds by badge count (src/shop_criteria.c)
for it, badges in re.findall(r'\{\s*(ITEM_\w+),\s*(\d+)\s*\}', rd('src/shop_criteria.c')):
    add_item(it, 'Shop', 'Any Poké Mart that sells Poké Balls', f'with {badges}+ badges' if int(badges) else '')
# gifts (giveitem); a gift inside a shared script file is placed at the map whose NPC runs it
LABEL_MAP = {}
for mid, d in MAPS.items():
    j = json.load(open(os.path.join(ROOT, 'data/maps', d, 'map.json')))
    for o in j.get('object_events', []) + j.get('bg_events', []) + j.get('coord_events', []):
        if o.get('script'): LABEL_MAP.setdefault(o['script'], pretty_dir(d))
def labels_before(src, pos): return re.findall(r'^(\w+)::?\s*$', src[:pos], re.M)
def place_of_label(lab, depth=0):
    if lab in LABEL_MAP: return LABEL_MAP[lab]
    if depth > 3: return ''
    for path, src in SCRIPT_SRC.items():
        for mm in re.finditer(r'(?:goto|call)\w*[^\n]*\b' + re.escape(lab) + r'\b', src):
            if path.startswith('data/maps/'): return pretty_dir(path.split('/')[2])
            ls = labels_before(src, mm.start())
            if ls and ls[-1] != lab:
                p = place_of_label(ls[-1], depth + 1)
                if p: return p
    return ''
for path, src in SCRIPT_SRC.items():
    if 'debug' in path: continue
    if path.startswith('data/maps/') and not path.split('/')[2].endswith('_Frlg'): continue
    if path.startswith('data/scripts/') and not os.path.basename(path).startswith('mpfr_'): continue
    for mm in re.finditer(r'^\s*(?:giveitem|giveitem_msg \w+,)\s*(ITEM_\w+)', src, re.M):
        if path.startswith('data/maps/'): place = pretty_dir(path.split('/')[2])
        else:
            ls = labels_before(src, mm.start()); place = place_of_label(ls[-1]) if ls else ''
        if place: add_item(mm.group(1), 'Gift', place)
# wild held items
for sid in listed:
    s = ALL[sid]; common, rare = s['held']
    if sid not in LOC: continue
    for it_id, pct in ((common, '50%'), (rare, '5%')):
        if it_id:
            const = next((k for k, v in ITEMS.items() if v == it_id), None)
            if const and (common != rare or pct == '50%'):
                add_item(const, 'Held by wild Pokémon', disp(sid), pct if common != rare else '100%')

# ---------------------------------------------------------------- tidy
for sid, ls in LOC.items():
    LOC[sid] = [e for e in ls if not (not e['l'] and e['m'] in ('Gift', 'Fossil revival', 'Static encounter') and
                any(o is not e and o['p'] == e['p'] and (o['l'] or o['m'] != e['m']) for o in ls))]
for const, ls in ITEM_SRC.items():
    ITEM_SRC[const] = [e for e in ls if not (e['n'] and any(o['m'] == e['m'] and o['p'] == e['p'] and not o['n'] for o in ls))]

# ---------------------------------------------------------------- pictures (game sprites, packed into two sheets)
from PIL import Image
ADDR2SYM = {}
for k, v in SYMS.items(): ADDR2SYM.setdefault(v, k)
GBA_STYLE = re.search(r'define P_GBA_STYLE_SPECIES_GFX\s+TRUE', rd('include/config/pokemon.h')) is not None
GFX = {}   # symbol -> source file
for hdr in ('src/data/graphics/pokemon.h', 'src/data/graphics/items.h'):
    for sym, path in re.findall(r'(\w+)\[\]\s*=\s*INCGFX_U(?:16|32)\("([^"]+)"', rd(hdr)):
        if sym in GFX and ('_gba.' in path) != GBA_STYLE: continue
        GFX[sym] = path
def read_pal(path):
    if path.endswith('.png'): im = Image.open(os.path.join(ROOT, path)); return [tuple(im.getpalette()[i*3:i*3+3]) for i in range(16)]
    lines = open(os.path.join(ROOT, path)).read().split('\n')[3:]
    return [tuple(int(x) for x in l.split()[:3]) for l in lines if l.strip()]
def sprite(pic_addr, pal_addr, size):
    ps, qs = ADDR2SYM.get(pic_addr), ADDR2SYM.get(pal_addr)
    if ps not in GFX or qs not in GFX: return None
    im = Image.open(os.path.join(ROOT, GFX[ps]))
    if im.mode != 'P': return None
    im = im.crop((0, 0, size, size)); pal = read_pal(GFX[qs])
    out = Image.new('RGBA', (size, size)); px = im.load(); op = out.load()
    for y in range(size):
        for x in range(size):
            i = px[x, y]
            if i and i < len(pal): op[x, y] = pal[i] + (255,)
    return out
def sheet(keys, size, name):
    cache, tiles = {}, []
    idx = {}
    for k, (pic, pal) in keys.items():
        if (pic, pal) not in cache:
            img = sprite(pic, pal, size)
            cache[(pic, pal)] = len(tiles) if img else -1
            if img: tiles.append(img)
        idx[k] = cache[(pic, pal)]
    cols = 24
    sh = Image.new('RGBA', (cols * size, max(1, -(-len(tiles) // cols)) * size))
    for n, t in enumerate(tiles): sh.paste(t, ((n % cols) * size, (n // cols) * size))
    os.makedirs(OUT, exist_ok=True); sh.save(os.path.join(OUT, name))
    return idx, len(tiles)
# TMs/HMs: one disc picture, coloured by the move's type (src/item_icon.c), named with their move
TH = rd('include/constants/tms_hms.h')
tm_moves = re.findall(r'F\((\w+)\)', TH[TH.find('FOREACH_TM('):TH.find('FOREACH_HM(')])
hm_moves = re.findall(r'F\((\w+)\)', TH[TH.find('FOREACH_HM('):TH.find('FOREACH_TMHM(')])
MOVE_TYPE = {}
for mv, body in re.findall(r'\[(MOVE_\w+)\]\s*=\s*\{(.*?)\n    \},', rd('src/data/moves_info.h'), re.S):
    t = re.search(r'\.type\s*=\s*(TYPE_\w+)', body)
    if t: MOVE_TYPE[mv] = t.group(1)
TMHM_ID = dict(zip([f'ITEM_TM{n:02d}' for n in range(1, len(tm_moves) + 1)] + [f'ITEM_HM{n:02d}' for n in range(1, len(hm_moves) + 1)], LISTS['tmhm_moves']))
TYPE_IDS = {v: k for k, v in enum_values(rd('include/constants/pokemon.h'), 'Type').items()}
TMHM = {}   # item const -> (move const, is_hm)
for n, mv in enumerate(tm_moves, 1): TMHM[f'ITEM_TM{n:02d}'] = ('MOVE_' + mv, False)
for n, mv in enumerate(hm_moves, 1): TMHM[f'ITEM_HM{n:02d}'] = ('MOVE_' + mv, True)
def item_pic(c):
    if c in TMHM:
        mv, hm = TMHM[c]; t = TYPE_IDS.get(MOVE_TYPE.get(mv, 'TYPE_NORMAL'), 1)
        return (SYMS['gItemIcon_HM' if hm else 'gItemIcon_TM'], u32(SYMS['gTypesInfo'] + t * L['size_TypeInfo'] + L['off_TypeInfo_paletteTMHM']))
    return (u32(item_base(ITEMS[c]) + L['off_ItemInfo_iconPic']), u32(item_base(ITEMS[c]) + L['off_ItemInfo_iconPalette']))
MON_PIC, n_mon = sheet({sid: ALL[sid]['pic'] for sid in listed}, 64, 'mons.png')
ITEM_PIC, n_item = sheet({c: item_pic(c) for c in ITEM_SRC}, 24, 'items.png')

# ---------------------------------------------------------------- write
abil_cache = {}
def ab(a):
    if a not in abil_cache: abil_cache[a] = [ability_name(a), ability_desc(a)]
    return a
out_species = []
for sid in sorted(listed, key=lambda s: (ALL[s]['dex'], s)):
    s = ALL[sid]
    abs_ = [ab(a) for a in s['abilities']]
    out_species.append(dict(
        id=sid, n=disp(sid), d=s['dex'],
        t=[type_name(t) for t in dict.fromkeys(s['types'])],
        s=s['stats'],
        a=[abs_[0], abs_[1] if abs_[1] != abs_[0] else 0, abs_[2]],
        e=[[t, how] for t, how in evo_to[sid] if t in listed],
        f=[[t, how] for t, how in evo_from[sid] if t in listed],
        m=s['moves'], l=LOC.get(sid, []), i=MON_PIC[sid],
    ))
out_items = []
for const, srcs in ITEM_SRC.items():
    i = ITEMS[const]
    nm = item_name(i)
    if const in TMHM: nm += ' ' + move_name(TMHM_ID[const])
    out_items.append(dict(n=nm, d=item_desc(i), src=srcs, i=ITEM_PIC[const]))
out_items.sort(key=lambda x: x['n'])
data = dict(species=out_species, items=out_items,
            abilities={str(k): v for k, v in abil_cache.items()},
            built=subprocess.run(['git', 'log', '-1', '--format=%h %cs'], cwd=ROOT, capture_output=True, text=True).stdout.strip())
os.makedirs(OUT, exist_ok=True)
json.dump(data, open(os.path.join(OUT, 'data.json'), 'w'), ensure_ascii=False, separators=(',', ':'))
print(f'{len(out_species)} species ({n_mon} sprites), {len(out_items)} items ({n_item} icons) -> {OUT}/data.json')
