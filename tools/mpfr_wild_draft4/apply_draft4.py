#!/usr/bin/env python3
"""One-shot: apply the Paradox Kanto Draft 4 wild plan (spec.py) to src/data/wild_encounters.json.

Edits only the maps/tables in spec.py, FireRed and LeafGreen entries alike.
Do NOT rerun on later builds: it would overwrite hand edits made after 2026-12-15.
Writes a report of slot-fit deviations and level choices to stdout.
"""
import glob, json, os, re, sys
from functools import lru_cache

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
from spec import MAPS, GRASS, ROCK_SMASH, SURF, FISHING, RADAR, RADAR_WATER  # noqa: E402

JSON = os.path.join(ROOT, 'src', 'data', 'wild_encounters.json')
LAND_RATES = [20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1]
FIVE_RATES = [60, 30, 5, 4, 1]
BABIES = {'PICHU', 'CLEFFA', 'IGGLYBUFF', 'TOGEPI', 'TYROGUE', 'SMOOCHUM', 'ELEKID', 'MAGBY', 'AZURILL',
          'WYNAUT', 'BUDEW', 'CHINGLING', 'BONSLY', 'MIME_JR', 'HAPPINY', 'MUNCHLAX', 'MANTYKE'}

# ---- evolution data (pre-evolution, method, level) from species_info ----
PRE = {}
SPECIES = set()
for f in sorted(glob.glob(os.path.join(ROOT, 'src/data/pokemon/species_info/gen_*_families.h'))):
    cur = None
    for line in open(f):
        m = re.match(r'\s*\[SPECIES_(\w+)\]\s*=', line)
        if m:
            cur = m.group(1)
            SPECIES.add(cur)
        for em in re.finditer(r'\{(EVO_\w+),\s*([^,]+),\s*SPECIES_(\w+)', line):
            PRE.setdefault(em.group(3), (cur, em.group(1), em.group(2).strip()))

notes = []


def levels_for(sp, band, override=None):
    if override:
        return override
    lo, hi = band
    pre = PRE.get(sp)
    if not pre or pre[0] in BABIES:
        return (lo, hi)
    _, method, param = pre
    if method == 'EVO_LEVEL' and param.isdigit() and int(param) > 0:
        mn = max(lo, int(param))
    else:
        mn = max(lo, (lo + hi + 1) // 2)  # item/friendship/etc: upper half of the band
    if mn > hi:
        notes.append(f'  {sp}: evolves at {mn}, above band max {hi}; set to Lv{hi}')
        mn = hi
    return (mn, hi)


def fit(targets, rates):
    """Assign every slot to a species so per-species totals are as close as possible
    to the targets (min total abs error); every species gets at least one slot.
    Ties go to the plan's listed order: species listed first keep their share."""
    n = len(rates)
    full = (1 << n) - 1
    sums = [sum(rates[i] for i in range(n) if m >> i & 1) for m in range(1 << n)]

    @lru_cache(None)
    def best(k, mask):
        if k == len(targets):
            return (0, ()) if mask == 0 else (10 ** 9, ())
        res = (10 ** 9, ())
        sub = mask
        while sub:
            e = abs(sums[sub] - targets[k]) * (1000 + len(targets) - k)
            if e < res[0]:
                r = best(k + 1, mask & ~sub)
                if e + r[0] < res[0]:
                    res = (e + r[0], (sub,) + r[1])
            sub = (sub - 1) & mask
        return res

    err, subs = best(0, full)
    owner = [None] * n
    for k, sub in enumerate(subs):
        for i in range(n):
            if sub >> i & 1:
                owner[i] = k
    return owner, [sums[s] for s in subs]


def build_table(name, kind, band, entries, rates, cur_mons=None):
    targets = [e[1] for e in entries]
    assert sum(targets) == 100, (name, kind, sum(targets))
    owner, got = fit(targets, rates)
    for e, g in zip(entries, got):
        if g != e[1]:
            notes.append(f'  {name} {kind}: {e[0]} {e[1]}% -> {g}% (fixed slot rates)')
    mons = []
    for i, k in enumerate(owner):
        e = entries[k]
        sp = e[0]
        if band is None:
            b = (cur_mons[i]['min_level'], cur_mons[i]['max_level'])
            lv = b
        else:
            lv = levels_for(sp, band, e[2] if len(e) > 2 else None)
        mons.append({'min_level': lv[0], 'max_level': lv[1], 'species': 'SPECIES_' + sp})
    return mons


def check(sp):
    if sp not in SPECIES:
        sys.exit(f'unknown species {sp}')


def main():
    data = json.load(open(JSON))
    encs = data['wild_encounter_groups'][0]['encounters']
    by_label = {e['base_label']: e for e in encs}
    touched = set()

    def entries_for(key):
        out = []
        for m in MAPS[key]:
            for ver in ('FireRed', 'LeafGreen'):
                lab = 's%s_%s' % (m, ver)
                if lab not in by_label:
                    sys.exit('missing ' + lab)
                out.append(by_label[lab])
        return out

    for key, (band, entries) in GRASS.items():
        [check(e[0]) for e in entries]
        for enc in entries_for(key):
            enc['land_mons']['mons'] = build_table(key, 'grass', band, entries, LAND_RATES)
            touched.add(enc['base_label'])
    for key, (band, entries) in ROCK_SMASH.items():
        [check(e[0]) for e in entries]
        for enc in entries_for(key):
            enc['rock_smash_mons']['mons'] = build_table(key, 'rock smash', band, entries, FIVE_RATES)
            touched.add(enc['base_label'])
    for key, (band, entries) in SURF.items():
        [check(e[0]) for e in entries]
        for enc in entries_for(key):
            enc['water_mons']['mons'] = build_table(key, 'surf', band, entries, FIVE_RATES, enc['water_mons']['mons'])
            touched.add(enc['base_label'])
    for key, species in FISHING.items():
        [check(s) for s in species]
        for enc in entries_for(key):
            for m, s in zip(enc['fishing_mons']['mons'], species):
                m['species'] = 'SPECIES_' + s
            touched.add(enc['base_label'])
    for key, (band, species) in RADAR.items():
        [check(s) for s in species]
        for enc in entries_for(key):
            hm = enc.setdefault('hidden_mons', {'encounter_rate': 0, 'mons': []})
            cur = hm['mons']
            new = []
            for i, s in enumerate(species):
                b = band or ((cur[i]['min_level'], cur[i]['max_level']) if i < len(cur) else
                             (cur[0]['min_level'], cur[0]['max_level']))
                lv = levels_for(s, b)
                new.append({'min_level': lv[0], 'max_level': lv[1], 'species': 'SPECIES_' + s})
            hm['mons'] = new
            rate = 1 if key in RADAR_WATER else 0
            if hm.get('encounter_rate') != rate:
                notes.append(f"  {key} radar: list type changed to {'water' if rate else 'land'}")
                hm['encounter_rate'] = rate
            touched.add(enc['base_label'])

    with open(JSON, 'w') as f:
        json.dump(data, f, indent=2)
        f.write('\n')
    print(f'{len(touched)} map entries (FR+LG) changed')
    seen = set()
    for n in notes:
        if n not in seen:
            seen.add(n)
            print(n)


if __name__ == '__main__':
    main()
