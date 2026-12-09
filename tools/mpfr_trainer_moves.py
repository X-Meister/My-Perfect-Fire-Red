import re,glob
R='/home/user/my-perfect-fire-red/'
L=open(R+'src/data/pokemon/level_up_learnsets/gen_9.h').read()
MI=open(R+'src/data/moves_info.h').read()
SI=''.join(open(f).read() for f in sorted(glob.glob(R+'src/data/pokemon/species_info/gen_*_families.h')))
def val(expr):
    expr=expr.strip()
    m=re.search(r'\?\s*(\w+)',expr)
    return m.group(1) if m else expr
MOVES={}
for m in re.finditer(r'\n    \[MOVE_(\w+)\] =\n    \{(.*?)\n    \},',MI,re.S):
    b=m.group(2)
    g=lambda k:(re.search(r'\.'+k+r' = ([^\n]*),\n',b) or [None,None])[1]
    p=g('power'); t=g('type'); c=g('category'); e=g('effect'); a=g('accuracy')
    MOVES[m.group(1)]=dict(power=int(val(p)) if p and val(p).isdigit() else 0, type=val(t or 'TYPE_NONE'), cat=val(c or ''), eff=val(e or ''), acc=int(val(a)) if a and val(a).isdigit() else 100)
BAD={'SELF_DESTRUCT','EXPLOSION','MEMENTO','HYPER_BEAM','GIGA_IMPACT','DREAM_EATER','FOCUS_PUNCH','SOLAR_BEAM','SOLAR_BLADE','FUTURE_SIGHT','LAST_RESORT','SKULL_BASH','SKY_ATTACK','RAZOR_WIND','BELCH','SYNCHRONOISE','STEEL_BEAM','DOOM_DESIRE','OUTRAGE','THRASH','PETAL_DANCE','UPROAR','BIDE','COUNTER','MIRROR_COAT','METAL_BURST','ENDEAVOR','FLAIL','REVERSAL','SNORE','SPIT_UP','SWALLOW','STOCKPILE','FINAL_GAMBIT','HEAD_SMASH','DOUBLE_EDGE','TAKE_DOWN','SUBMISSION','STRUGGLE','FAKE_OUT','FEINT','BURN_UP','SHELL_TRAP','DIG','DIVE','FLY','BOUNCE','PHANTOM_FORCE','SHADOW_FORCE','MIMIC','POWER_SPLIT','GUARD_SPLIT','POWER_SWAP','GUARD_SWAP','SPEED_SWAP','HEART_SWAP','SKILL_SWAP','COPYCAT','MIRROR_MOVE','SKETCH','TRANSFORM','TELEPORT','SPLASH','CELEBRATE','HOLD_HANDS','LUCKY_CHANT','MUD_SPORT','WATER_SPORT','SWEET_SCENT','GROWL','TAIL_WHIP','LEER','SAND_ATTACK','SMOKESCREEN','FLASH','KINESIS','HARDEN','DEFENSE_CURL','WITHDRAW','STRING_SHOT','SCARY_FACE','CHARM','FEATHER_DANCE','FAKE_TEARS','METAL_SOUND','SCREECH','CHARGE','FOCUS_ENERGY','ODOR_SLEUTH','FORESIGHT','MIRACLE_EYE','POWER_TRICK','GRUDGE','SPITE','CAPTIVATE','ATTRACT','RAGE','PRESENT','NATURAL_GIFT','FLING','ACUPRESSURE','ME_FIRST','ASSIST','METRONOME','SLEEP_TALK','HAPPY_HOUR','LASER_FOCUS','PSYCHO_SHIFT','HEAL_BLOCK','EMBARGO','SAFEGUARD','MIST','HAZE','MEAN_LOOK','BLOCK','SPIDER_WEB','TICKLE','COTTON_SPORE','SWEET_KISS','SUPERSONIC','ROAR','WHIRLWIND','DISABLE','TORMENT','GASTRO_ACID','SOAK','ENTRAINMENT','CONFIDE','TEARFUL_LOOK','NOBLE_ROAR','PLAY_NICE','BABY_DOLL_EYES','RAIN_DANCE','SUNNY_DAY','SANDSTORM','HAIL','SNOWSCAPE','DOUBLE_TEAM','MINIMIZE','ROLLOUT','ICE_BALL','FURY_CUTTER','ECHOED_VOICE','RETALIATE','ROUND','PURSUIT','SMACK_DOWN','PAYBACK','REVENGE','AVALANCHE','BEAT_UP','TRUMP_CARD','WRING_OUT','CRUSH_GRIP','PUNISHMENT','STORED_POWER','POWER_TRIP','ELECTRO_BALL','GYRO_BALL','HEAVY_SLAM','HEAT_CRASH','LOW_KICK','GRASS_KNOT','WATER_SPOUT','ERUPTION','MAGNITUDE','PSYWAVE','NIGHT_SHADE','SEISMIC_TOSS','DRAGON_RAGE','SONIC_BOOM','SUPER_FANG','NATURES_MADNESS','RUINATION','FISSURE','GUILLOTINE','HORN_DRILL','SHEER_COLD','PAIN_SPLIT','CURSE','NIGHTMARE','PERISH_SONG','DESTINY_BOND','HELPING_HAND','FOLLOW_ME','RAGE_POWDER','ALLY_SWITCH','AFTER_YOU','QUASH','INSTRUCT','WIDE_GUARD','QUICK_GUARD','CRAFTY_SHIELD','MAT_BLOCK','ENDURE','DETECT','PROTECT','AROMATHERAPY','HEAL_BELL','GROWTH','WORK_UP','HOWL','MEDITATE','SHARPEN','BELLY_DRUM','CAMOUFLAGE','REFLECT_TYPE','CONVERSION','CONVERSION_2','LOCK_ON','MIND_READER','TELEKINESIS','MAGIC_COAT','SNATCH','RECYCLE','IMPRISON','INGRAIN','AQUA_RING','WISH','HEAL_PULSE','FLORAL_HEALING','LIFE_DEW','PURIFY','STEALTH_ROCK','SPIKES','TOXIC_SPIKES','STICKY_WEB','TRICK_ROOM','WONDER_ROOM','MAGIC_ROOM','GRAVITY','TAILWIND','REFLECT','LIGHT_SCREEN','AURORA_VEIL','ELECTRIC_TERRAIN','GRASSY_TERRAIN','MISTY_TERRAIN','PSYCHIC_TERRAIN','ODOR_SLEUTH','TRICK','SWITCHEROO','BESTOW','YAWN','GLARE','HYPNOSIS','SING','GRASS_WHISTLE','LOVELY_KISS','SPORE','SLEEP_POWDER','STUN_SPORE','POISON_POWDER','POISON_GAS','TOXIC','THUNDER_WAVE','WILL_O_WISP','CONFUSE_RAY','SWAGGER','FLATTER','TEETER_DANCE','ENCORE','TAUNT','SUBSTITUTE','BATON_PASS','PARTING_SHOT','U_TURN','VOLT_SWITCH','FLIP_TURN','REST','SYNTHESIS','MOONLIGHT','MORNING_SUN','RECOVER','SOFT_BOILED','MILK_DRINK','SLACK_OFF','ROOST','SHORE_UP','STRENGTH_SAP','LEECH_SEED','NASTY_PLOT','CALM_MIND','SWORDS_DANCE','DRAGON_DANCE','QUIVER_DANCE','BULK_UP','AGILITY','ROCK_POLISH','AMNESIA','IRON_DEFENSE','ACID_ARMOR','BARRIER','COSMIC_POWER','COIL','SHIFT_GEAR','SHELL_SMASH','AUTOTOMIZE','TAIL_GLOW','COTTON_GUARD','DEFEND_ORDER','HONE_CLAWS','CHARGE_BEAM'}
# useful status moves the auto-filler may add (latest learned first)
GOODSTATUS={'WILL_O_WISP','THUNDER_WAVE','TOXIC','SLEEP_POWDER','STUN_SPORE','SPORE','HYPNOSIS','YAWN','GLARE','LEECH_SEED','SWORDS_DANCE','DRAGON_DANCE','QUIVER_DANCE','BULK_UP','CALM_MIND','NASTY_PLOT','AGILITY','ROCK_POLISH','RECOVER','ROOST','SLACK_OFF','SYNTHESIS','MOONLIGHT','MORNING_SUN','SOFT_BOILED','MILK_DRINK','REFLECT','LIGHT_SCREEN','STEALTH_ROCK','SPIKES','TOXIC_SPIKES','TAUNT','ENCORE','CONFUSE_RAY','PROTECT','SUBSTITUTE','GROWTH','IRON_DEFENSE','AMNESIA','COSMIC_POWER','CURSE','TRICK_ROOM','TAILWIND','PAIN_SPLIT','HEAL_BELL','AROMATHERAPY','STRENGTH_SAP','SHORE_UP','COIL','SHELL_SMASH','HONE_CLAWS','WORK_UP','PERISH_SONG','VOLT_SWITCH','U_TURN','FLIP_TURN','PARTING_SHOT'}
def spconst(name):
    return 'SPECIES_'+name.upper().replace('. ','_').replace('-','_').replace(' ','_').replace("'",'')
def species(name):
    c=spconst(name)
    i=SI.find('\n    ['+c+'] =')
    assert i>=0, name
    j=SI.find('\n    [SPECIES_',i+5)
    b=SI[i:j]
    ty=re.findall(r'TYPE_\w+',re.search(r'\.types = MON_TYPES\(([^)]*)\)',b).group(1))
    ls=re.search(r'\.levelUpLearnset = (\w+)',b).group(1)
    st={}
    for k in ('Attack','SpAttack'):
        e=re.search(r'\.base'+k+r' *= ([^,\n]*)',b).group(1)
        n=re.findall(r'\d+',e.split('?')[-1]) or re.findall(r'\d+',e)
        st[k]=int(n[0]) if n else 50
    return ty,ls,st
def learn(sym,lvl):
    m=re.search(r'static const struct LevelUpMove '+sym+r'\[\] = \{(.*?)\};',L,re.S)
    out=[]
    for a,b in re.findall(r'LEVEL_UP_MOVE\(\s*(\d+),\s*MOVE_(\w+)\)',m.group(1)):
        if int(a)<=lvl and b not in out: out.append(b)
    return out
def pick(name,lvl,named):
    ty,ls,st=species(name)
    phys=st['Attack']>=st['SpAttack']
    cand=learn(ls,lvl)
    def score(mv):
        d=MOVES[mv]; p=d['power']
        if p<=1 or mv in BAD: return 0
        s=p*min(d['acc'],100)/100
        if d['type'] in ty: s*=1.5
        want='DAMAGE_CATEGORY_PHYSICAL' if phys else 'DAMAGE_CATEGORY_SPECIAL'
        if d['cat']!=want: s*=0.75
        return s
    chosen=list(named)
    dmg=sorted([m for m in cand if score(m)>0 and m not in chosen],key=score,reverse=True)
    def types_of(lst): return {MOVES[c]['type'] for c in lst if MOVES[c]['power']>1}
    for t in ty:
        if len(chosen)>=4: break
        best=[m for m in dmg if MOVES[m]['type']==t and m not in chosen and score(m)>=40]
        if best and t not in types_of(chosen): chosen.append(best[0])
    for m in dmg:
        if len(chosen)>=4: break
        if m not in chosen and MOVES[m]['type'] not in types_of(chosen) and score(m)>=40:
            chosen.append(m); break
    if len(chosen)<4 and not any(m in GOODSTATUS for m in chosen):
        for m in reversed(cand):
            if m in GOODSTATUS and m not in chosen: chosen.append(m); break
    for m in dmg:
        if len(chosen)>=4: break
        if m not in chosen and MOVES[m]['type'] not in types_of(chosen): chosen.append(m)
    for m in reversed(cand):
        if len(chosen)>=4: break
        if m not in chosen and m in GOODSTATUS: chosen.append(m)
    for m in dmg:
        if len(chosen)>=4: break
        if m not in chosen: chosen.append(m)
    return chosen[:4]
def movename(c):
    special={'WILL_O_WISP':'Will-O-Wisp','U_TURN':'U-turn','X_SCISSOR':'X-Scissor','DOUBLE_EDGE':'Double-Edge','SELF_DESTRUCT':'Self-Destruct','SOFT_BOILED':'Soft-Boiled','LOCK_ON':'Lock-On','V_CREATE':'V-create','MUD_SLAP':'Mud-Slap','WAKE_UP_SLAP':'Wake-Up Slap','POWER_UP_PUNCH':'Power-Up Punch','TRICK_OR_TREAT':'Trick-or-Treat','FREEZE_DRY':'Freeze-Dry'}
    return special.get(c, ' '.join(w.capitalize() for w in c.split('_')))
