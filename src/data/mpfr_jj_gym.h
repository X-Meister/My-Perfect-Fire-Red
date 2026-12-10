//
// DO NOT MODIFY THIS FILE! It is auto-generated from src/data/mpfr_jj_gym.party
//
// If you want to modify this file see expansion PR #7154
//

#line 1 "src/data/mpfr_jj_gym.party"

#line 1
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V1_TAKASHI] =
    {
#line 2
        .trainerName = _("TAKASHI"),
#line 3
        .trainerClass = TRAINER_CLASS_BLACK_BELT_FRLG,
#line 4
        .trainerPic = TRAINER_PIC_BLACK_BELT_FRLG,
#line 5
        .gender = TRAINER_GENDER_MALE,
#line 6
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 7
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 8
        .aiFlags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 10
            .species = SPECIES_MACHAMP,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 14
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 13
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 11
            .ability = ABILITY_GUTS,
#line 12
            .lvl = 56,
            .ball = POKEBALL_COUNT,
#line 15
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 16
                MOVE_LOW_SWEEP,
                MOVE_STRENGTH,
                MOVE_BULK_UP,
                MOVE_KNOCK_OFF,
            },
            },
            {
#line 21
            .species = SPECIES_CHARIZARD,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 25
            .ev = TRAINER_PARTY_EVS(0, 4, 0, 252, 252, 0),
#line 24
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 22
            .ability = ABILITY_BLAZE,
#line 23
            .lvl = 56,
            .ball = POKEBALL_COUNT,
#line 26
            .nature = NATURE_NAIVE,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 27
                MOVE_FLAMETHROWER,
                MOVE_AIR_SLASH,
                MOVE_DRAGON_CLAW,
                MOVE_SLASH,
            },
            },
        },
    },
#line 32
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V1_YUJI] =
    {
#line 33
        .trainerName = _("YUJI"),
#line 34
        .trainerClass = TRAINER_CLASS_COOLTRAINER_FRLG,
#line 35
        .trainerPic = TRAINER_PIC_COOLTRAINER_M_FRLG,
#line 36
        .gender = TRAINER_GENDER_MALE,
#line 37
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 38
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 39
        .aiFlags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 41
            .species = SPECIES_GYARADOS,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 45
            .ev = TRAINER_PARTY_EVS(0, 4, 0, 252, 252, 0),
#line 44
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 42
            .ability = ABILITY_INTIMIDATE,
#line 43
            .lvl = 56,
            .ball = POKEBALL_COUNT,
#line 46
            .nature = NATURE_NAIVE,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 47
                MOVE_AQUA_TAIL,
                MOVE_HURRICANE,
                MOVE_CRUNCH,
                MOVE_DRAGON_DANCE,
            },
            },
            {
#line 52
            .species = SPECIES_ARCANINE,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 56
            .ev = TRAINER_PARTY_EVS(4, 252, 0, 252, 0, 0),
#line 55
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 53
            .ability = ABILITY_INTIMIDATE,
#line 54
            .lvl = 57,
            .ball = POKEBALL_COUNT,
#line 57
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 58
                MOVE_FLARE_BLITZ,
                MOVE_PLAY_ROUGH,
                MOVE_AGILITY,
                MOVE_EXTREME_SPEED,
            },
            },
        },
    },
#line 63
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V1_ATSUSHI] =
    {
#line 64
        .trainerName = _("ATSUSHI"),
#line 65
        .trainerClass = TRAINER_CLASS_BLACK_BELT_FRLG,
#line 66
        .trainerPic = TRAINER_PIC_BLACK_BELT_FRLG,
#line 67
        .gender = TRAINER_GENDER_MALE,
#line 68
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 69
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 70
        .aiFlags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 72
            .species = SPECIES_HITMONLEE,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 76
            .ev = TRAINER_PARTY_EVS(4, 252, 0, 252, 0, 0),
#line 75
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 73
            .ability = ABILITY_RECKLESS,
#line 74
            .lvl = 56,
            .ball = POKEBALL_COUNT,
#line 77
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 78
                MOVE_CLOSE_COMBAT,
                MOVE_MEGA_KICK,
                MOVE_BLAZE_KICK,
                MOVE_SUCKER_PUNCH,
            },
            },
            {
#line 83
            .species = SPECIES_DRAGONITE,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 87
            .ev = TRAINER_PARTY_EVS(4, 252, 0, 252, 0, 0),
#line 86
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 84
            .ability = ABILITY_INNER_FOCUS,
#line 85
            .lvl = 57,
            .ball = POKEBALL_COUNT,
#line 88
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 89
                MOVE_DRAGON_RUSH,
                MOVE_WING_ATTACK,
                MOVE_AQUA_TAIL,
                MOVE_AGILITY,
            },
            },
        },
    },
#line 94
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V1_JASON] =
    {
#line 95
        .trainerName = _("JASON"),
#line 96
        .trainerClass = TRAINER_CLASS_TAMER_FRLG,
#line 97
        .trainerPic = TRAINER_PIC_TAMER_FRLG,
#line 98
        .gender = TRAINER_GENDER_MALE,
#line 99
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 100
        .battleType = TRAINER_BATTLE_TYPE_DOUBLES,
#line 101
        .aiFlags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 3,
        .party = (const struct TrainerMon[])
        {
            {
#line 103
            .species = SPECIES_NIDOKING,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 107
            .ev = TRAINER_PARTY_EVS(0, 252, 0, 252, 4, 0),
#line 106
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 104
            .ability = ABILITY_POISON_POINT,
#line 105
            .lvl = 56,
            .ball = POKEBALL_COUNT,
#line 108
            .nature = NATURE_NAIVE,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 109
                MOVE_POISON_JAB,
                MOVE_EARTH_POWER,
                MOVE_MEGAHORN,
                MOVE_TOXIC,
            },
            },
            {
#line 114
            .species = SPECIES_NIDOQUEEN,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 118
            .ev = TRAINER_PARTY_EVS(252, 4, 0, 0, 252, 0),
#line 117
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 115
            .ability = ABILITY_POISON_POINT,
#line 116
            .lvl = 56,
            .ball = POKEBALL_COUNT,
#line 119
            .nature = NATURE_QUIET,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 120
                MOVE_SLUDGE_WAVE,
                MOVE_EARTH_POWER,
                MOVE_SUPERPOWER,
                MOVE_TOXIC,
            },
            },
            {
#line 125
            .species = SPECIES_RHYDON,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 129
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 128
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 126
            .ability = ABILITY_LIGHTNING_ROD,
#line 127
            .lvl = 57,
            .ball = POKEBALL_COUNT,
#line 130
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 131
                MOVE_EARTHQUAKE,
                MOVE_STONE_EDGE,
                MOVE_HAMMER_ARM,
                MOVE_HORN_ATTACK,
            },
            },
        },
    },
#line 136
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V1_COLE] =
    {
#line 137
        .trainerName = _("COLE"),
#line 138
        .trainerClass = TRAINER_CLASS_TAMER_FRLG,
#line 139
        .trainerPic = TRAINER_PIC_TAMER_FRLG,
#line 140
        .gender = TRAINER_GENDER_MALE,
#line 141
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 142
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 143
        .aiFlags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 145
            .species = SPECIES_TAUROS,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 149
            .ev = TRAINER_PARTY_EVS(4, 252, 0, 252, 0, 0),
#line 148
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 146
            .ability = ABILITY_INTIMIDATE,
#line 147
            .lvl = 56,
            .ball = POKEBALL_COUNT,
#line 150
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 151
                MOVE_RAGING_BULL,
                MOVE_ZEN_HEADBUTT,
                MOVE_WORK_UP,
                MOVE_ASSURANCE,
            },
            },
            {
#line 156
            .species = SPECIES_KANGASKHAN,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 160
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 159
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 157
            .ability = ABILITY_SCRAPPY,
#line 158
            .lvl = 57,
            .ball = POKEBALL_COUNT,
#line 161
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 162
                MOVE_HEADBUTT,
                MOVE_CRUNCH,
                MOVE_STOMP,
                MOVE_SUCKER_PUNCH,
            },
            },
        },
    },
#line 167
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V1_KIYO] =
    {
#line 168
        .trainerName = _("KIYO"),
#line 169
        .trainerClass = TRAINER_CLASS_BLACK_BELT_FRLG,
#line 170
        .trainerPic = TRAINER_PIC_BLACK_BELT_FRLG,
#line 171
        .gender = TRAINER_GENDER_MALE,
#line 172
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 173
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 174
        .aiFlags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 176
            .species = SPECIES_HARIYAMA,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 180
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 179
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 177
            .ability = ABILITY_THICK_FAT,
#line 178
            .lvl = 56,
            .ball = POKEBALL_COUNT,
#line 181
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 182
                MOVE_CLOSE_COMBAT,
                MOVE_KNOCK_OFF,
                MOVE_BULK_UP,
                MOVE_BRINE,
            },
            },
            {
#line 187
            .species = SPECIES_AERODACTYL,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 191
            .ev = TRAINER_PARTY_EVS(4, 252, 0, 252, 0, 0),
#line 190
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 188
            .ability = ABILITY_ROCK_HEAD,
#line 189
            .lvl = 57,
            .ball = POKEBALL_COUNT,
#line 192
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 193
                MOVE_STONE_EDGE,
                MOVE_WING_ATTACK,
                MOVE_CRUNCH,
                MOVE_AGILITY,
            },
            },
        },
    },
#line 198
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V1_SAMUEL] =
    {
#line 199
        .trainerName = _("SAMUEL"),
#line 200
        .trainerClass = TRAINER_CLASS_COOLTRAINER_FRLG,
#line 201
        .trainerPic = TRAINER_PIC_COOLTRAINER_M_FRLG,
#line 202
        .gender = TRAINER_GENDER_MALE,
#line 203
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 204
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 205
        .aiFlags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 207
            .species = SPECIES_ALAKAZAM,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 210
            .ev = TRAINER_PARTY_EVS(4, 0, 0, 252, 252, 0),
#line 212
            .iv = TRAINER_PARTY_IVS(31, 0, 31, 31, 31, 31),
#line 208
            .ability = ABILITY_SYNCHRONIZE,
#line 209
            .lvl = 57,
            .ball = POKEBALL_COUNT,
#line 211
            .nature = NATURE_TIMID,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 213
                MOVE_PSYCHIC,
                MOVE_CALM_MIND,
                MOVE_RECOVER,
                MOVE_REFLECT,
            },
            },
            {
#line 218
            .species = SPECIES_SNORLAX,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 222
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 221
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 219
            .ability = ABILITY_THICK_FAT,
#line 220
            .lvl = 57,
            .ball = POKEBALL_COUNT,
#line 223
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 224
                MOVE_BODY_SLAM,
                MOVE_HIGH_HORSEPOWER,
                MOVE_AMNESIA,
                MOVE_HAMMER_ARM,
            },
            },
        },
    },
#line 229
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V1_WARREN] =
    {
#line 230
        .trainerName = _("WARREN"),
#line 231
        .trainerClass = TRAINER_CLASS_COOLTRAINER_FRLG,
#line 232
        .trainerPic = TRAINER_PIC_COOLTRAINER_M_FRLG,
#line 233
        .gender = TRAINER_GENDER_MALE,
#line 234
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 235
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 236
        .aiFlags = AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 238
            .species = SPECIES_SALAMENCE,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 242
            .ev = TRAINER_PARTY_EVS(4, 252, 0, 252, 0, 0),
#line 241
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 239
            .ability = ABILITY_INTIMIDATE,
#line 240
            .lvl = 57,
            .ball = POKEBALL_COUNT,
#line 243
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 244
                MOVE_DRAGON_CLAW,
                MOVE_DUAL_WINGBEAT,
                MOVE_CRUNCH,
                MOVE_PROTECT,
            },
            },
            {
#line 249
            .species = SPECIES_METAGROSS,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 253
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 252
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 250
            .ability = ABILITY_CLEAR_BODY,
#line 251
            .lvl = 58,
            .ball = POKEBALL_COUNT,
#line 254
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 255
                MOVE_METEOR_MASH,
                MOVE_ZEN_HEADBUTT,
                MOVE_HAMMER_ARM,
                MOVE_HONE_CLAWS,
            },
            },
        },
    },
#line 260
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V2_TAKASHI] =
    {
#line 261
        .trainerName = _("TAKASHI"),
#line 262
        .trainerClass = TRAINER_CLASS_BLACK_BELT_FRLG,
#line 263
        .trainerPic = TRAINER_PIC_BLACK_BELT_FRLG,
#line 264
        .gender = TRAINER_GENDER_MALE,
#line 265
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 266
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 267
        .aiFlags = AI_FLAG_SMART_TRAINER,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 269
            .species = SPECIES_SABLEYE,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 269
            .heldItem = ITEM_LEFTOVERS,
#line 273
            .ev = TRAINER_PARTY_EVS(252, 0, 128, 0, 0, 128),
#line 272
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 270
            .ability = ABILITY_PRANKSTER,
#line 271
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 274
            .nature = NATURE_CAREFUL,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 275
                MOVE_WILL_O_WISP,
                MOVE_KNOCK_OFF,
                MOVE_RECOVER,
                MOVE_FOUL_PLAY,
            },
            },
            {
#line 280
            .species = SPECIES_MUK,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 280
            .heldItem = ITEM_BLACK_SLUDGE,
#line 284
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 283
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 281
            .ability = ABILITY_POISON_TOUCH,
#line 282
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 285
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 286
                MOVE_POISON_JAB,
                MOVE_KNOCK_OFF,
                MOVE_DRAIN_PUNCH,
                MOVE_PROTECT,
            },
            },
        },
    },
#line 291
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V2_YUJI] =
    {
#line 292
        .trainerName = _("YUJI"),
#line 293
        .trainerClass = TRAINER_CLASS_COOLTRAINER_FRLG,
#line 294
        .trainerPic = TRAINER_PIC_COOLTRAINER_M_FRLG,
#line 295
        .gender = TRAINER_GENDER_MALE,
#line 296
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 297
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 298
        .aiFlags = AI_FLAG_SMART_TRAINER,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 300
            .species = SPECIES_MURKROW,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 300
            .heldItem = ITEM_EVIOLITE,
#line 304
            .ev = TRAINER_PARTY_EVS(252, 0, 4, 0, 0, 252),
#line 303
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 301
            .ability = ABILITY_PRANKSTER,
#line 302
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 305
            .nature = NATURE_CAREFUL,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 306
                MOVE_TAUNT,
                MOVE_FOUL_PLAY,
                MOVE_THUNDER_WAVE,
                MOVE_ROOST,
            },
            },
            {
#line 311
            .species = SPECIES_WEEZING,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 311
            .heldItem = ITEM_ROCKY_HELMET,
#line 314
            .ev = TRAINER_PARTY_EVS(252, 0, 252, 0, 4, 0),
#line 316
            .iv = TRAINER_PARTY_IVS(31, 0, 31, 31, 31, 31),
#line 312
            .ability = ABILITY_LEVITATE,
#line 313
            .lvl = 64,
            .ball = POKEBALL_COUNT,
#line 315
            .nature = NATURE_BOLD,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 317
                MOVE_SLUDGE_BOMB,
                MOVE_WILL_O_WISP,
                MOVE_PAIN_SPLIT,
                MOVE_TOXIC_SPIKES,
            },
            },
        },
    },
#line 322
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V2_ATSUSHI] =
    {
#line 323
        .trainerName = _("ATSUSHI"),
#line 324
        .trainerClass = TRAINER_CLASS_BLACK_BELT_FRLG,
#line 325
        .trainerPic = TRAINER_PIC_BLACK_BELT_FRLG,
#line 326
        .gender = TRAINER_GENDER_MALE,
#line 327
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 328
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 329
        .aiFlags = AI_FLAG_SMART_TRAINER,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 331
            .species = SPECIES_BRELOOM,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 331
            .heldItem = ITEM_FOCUS_SASH,
#line 335
            .ev = TRAINER_PARTY_EVS(4, 252, 0, 252, 0, 0),
#line 334
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 332
            .ability = ABILITY_TECHNICIAN,
#line 333
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 336
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 337
                MOVE_SPORE,
                MOVE_MACH_PUNCH,
                MOVE_BULLET_SEED,
                MOVE_ROCK_TOMB,
            },
            },
            {
#line 342
            .species = SPECIES_HYPNO,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 342
            .heldItem = ITEM_LEFTOVERS,
#line 345
            .ev = TRAINER_PARTY_EVS(252, 0, 0, 0, 4, 252),
#line 347
            .iv = TRAINER_PARTY_IVS(31, 0, 31, 31, 31, 31),
#line 343
            .ability = ABILITY_INSOMNIA,
#line 344
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 346
            .nature = NATURE_CALM,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 348
                MOVE_HYPNOSIS,
                MOVE_PSYCHIC,
                MOVE_THUNDER_WAVE,
                MOVE_NASTY_PLOT,
            },
            },
        },
    },
#line 353
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V2_JASON] =
    {
#line 354
        .trainerName = _("JASON"),
#line 355
        .trainerClass = TRAINER_CLASS_TAMER_FRLG,
#line 356
        .trainerPic = TRAINER_PIC_TAMER_FRLG,
#line 357
        .gender = TRAINER_GENDER_MALE,
#line 358
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 359
        .battleType = TRAINER_BATTLE_TYPE_DOUBLES,
#line 360
        .aiFlags = AI_FLAG_SMART_TRAINER,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 3,
        .party = (const struct TrainerMon[])
        {
            {
#line 362
            .species = SPECIES_ARBOK,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 362
            .heldItem = ITEM_SITRUS_BERRY,
#line 366
            .ev = TRAINER_PARTY_EVS(252, 4, 0, 0, 0, 252),
#line 365
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 363
            .ability = ABILITY_INTIMIDATE,
#line 364
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 367
            .nature = NATURE_CAREFUL,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 368
                MOVE_GLARE,
                MOVE_BREAKING_SWIPE,
                MOVE_GUNK_SHOT,
                MOVE_PROTECT,
            },
            },
            {
#line 373
            .species = SPECIES_MR_MIME,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 373
            .heldItem = ITEM_LIGHT_CLAY,
#line 376
            .ev = TRAINER_PARTY_EVS(252, 0, 0, 252, 4, 0),
#line 378
            .iv = TRAINER_PARTY_IVS(31, 0, 31, 31, 31, 31),
#line 374
            .ability = ABILITY_FILTER,
#line 375
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 377
            .nature = NATURE_TIMID,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 379
                MOVE_REFLECT,
                MOVE_LIGHT_SCREEN,
                MOVE_FAKE_OUT,
                MOVE_PSYCHIC,
            },
            },
            {
#line 384
            .species = SPECIES_PERSIAN,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 384
            .heldItem = ITEM_SILK_SCARF,
#line 388
            .ev = TRAINER_PARTY_EVS(0, 252, 0, 252, 0, 4),
#line 387
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 385
            .ability = ABILITY_TECHNICIAN,
#line 386
            .lvl = 64,
            .ball = POKEBALL_COUNT,
#line 389
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 390
                MOVE_FAKE_OUT,
                MOVE_DOUBLE_EDGE,
                MOVE_KNOCK_OFF,
                MOVE_PROTECT,
            },
            },
        },
    },
#line 395
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V2_COLE] =
    {
#line 396
        .trainerName = _("COLE"),
#line 397
        .trainerClass = TRAINER_CLASS_TAMER_FRLG,
#line 398
        .trainerPic = TRAINER_PIC_TAMER_FRLG,
#line 399
        .gender = TRAINER_GENDER_MALE,
#line 400
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 401
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 402
        .aiFlags = AI_FLAG_SMART_TRAINER,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 404
            .species = SPECIES_ARIADOS,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 404
            .heldItem = ITEM_FOCUS_SASH,
#line 408
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 407
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 405
            .ability = ABILITY_INSOMNIA,
#line 406
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 409
            .nature = NATURE_ADAMANT,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 410
                MOVE_STICKY_WEB,
                MOVE_TOXIC_THREAD,
                MOVE_POISON_JAB,
                MOVE_SUCKER_PUNCH,
            },
            },
            {
#line 415
            .species = SPECIES_CROBAT,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 415
            .heldItem = ITEM_BLACK_SLUDGE,
#line 419
            .ev = TRAINER_PARTY_EVS(252, 4, 0, 252, 0, 0),
#line 418
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 416
            .ability = ABILITY_INFILTRATOR,
#line 417
            .lvl = 64,
            .ball = POKEBALL_COUNT,
#line 420
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 421
                MOVE_TAUNT,
                MOVE_CROSS_POISON,
                MOVE_U_TURN,
                MOVE_ROOST,
            },
            },
        },
    },
#line 426
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V2_KIYO] =
    {
#line 427
        .trainerName = _("KIYO"),
#line 428
        .trainerClass = TRAINER_CLASS_BLACK_BELT_FRLG,
#line 429
        .trainerPic = TRAINER_PIC_BLACK_BELT_FRLG,
#line 430
        .gender = TRAINER_GENDER_MALE,
#line 431
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 432
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 433
        .aiFlags = AI_FLAG_SMART_TRAINER,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 435
            .species = SPECIES_DUSCLOPS,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 435
            .heldItem = ITEM_EVIOLITE,
#line 438
            .ev = TRAINER_PARTY_EVS(252, 0, 128, 0, 0, 128),
#line 440
            .iv = TRAINER_PARTY_IVS(31, 0, 31, 0, 31, 31),
#line 436
            .ability = ABILITY_FRISK,
#line 437
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 439
            .nature = NATURE_SASSY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 441
                MOVE_WILL_O_WISP,
                MOVE_NIGHT_SHADE,
                MOVE_PAIN_SPLIT,
                MOVE_TRICK_ROOM,
            },
            },
            {
#line 446
            .species = SPECIES_HARIYAMA,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 446
            .heldItem = ITEM_FLAME_ORB,
#line 449
            .ev = TRAINER_PARTY_EVS(252, 252, 0, 0, 0, 4),
#line 451
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 0, 31, 31),
#line 447
            .ability = ABILITY_GUTS,
#line 448
            .lvl = 64,
            .ball = POKEBALL_COUNT,
#line 450
            .nature = NATURE_BRAVE,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 452
                MOVE_FAKE_OUT,
                MOVE_CLOSE_COMBAT,
                MOVE_KNOCK_OFF,
                MOVE_FACADE,
            },
            },
        },
    },
#line 457
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V2_SAMUEL] =
    {
#line 458
        .trainerName = _("SAMUEL"),
#line 459
        .trainerClass = TRAINER_CLASS_COOLTRAINER_FRLG,
#line 460
        .trainerPic = TRAINER_PIC_COOLTRAINER_M_FRLG,
#line 461
        .gender = TRAINER_GENDER_MALE,
#line 462
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 463
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 464
        .aiFlags = AI_FLAG_SMART_TRAINER,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 466
            .species = SPECIES_GENGAR,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 466
            .heldItem = ITEM_LIFE_ORB,
#line 469
            .ev = TRAINER_PARTY_EVS(4, 0, 0, 252, 252, 0),
#line 471
            .iv = TRAINER_PARTY_IVS(31, 0, 31, 31, 31, 31),
#line 467
            .ability = ABILITY_CURSED_BODY,
#line 468
            .lvl = 64,
            .ball = POKEBALL_COUNT,
#line 470
            .nature = NATURE_TIMID,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 472
                MOVE_SHADOW_BALL,
                MOVE_SLUDGE_BOMB,
                MOVE_HYPNOSIS,
                MOVE_DESTINY_BOND,
            },
            },
            {
#line 477
            .species = SPECIES_JYNX,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 477
            .heldItem = ITEM_FOCUS_SASH,
#line 480
            .ev = TRAINER_PARTY_EVS(4, 0, 0, 252, 252, 0),
#line 482
            .iv = TRAINER_PARTY_IVS(31, 0, 31, 31, 31, 31),
#line 478
            .ability = ABILITY_DRY_SKIN,
#line 479
            .lvl = 63,
            .ball = POKEBALL_COUNT,
#line 481
            .nature = NATURE_TIMID,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 483
                MOVE_LOVELY_KISS,
                MOVE_ICE_BEAM,
                MOVE_PSYCHIC,
                MOVE_NASTY_PLOT,
            },
            },
        },
    },
#line 488
    [DIFFICULTY_NORMAL][MPFR_JJGYM_V2_WARREN] =
    {
#line 489
        .trainerName = _("WARREN"),
#line 490
        .trainerClass = TRAINER_CLASS_COOLTRAINER_FRLG,
#line 491
        .trainerPic = TRAINER_PIC_COOLTRAINER_M_FRLG,
#line 492
        .gender = TRAINER_GENDER_MALE,
#line 493
        .encounterMusic = TRAINER_ENCOUNTER_MUSIC_SERIOUS,
#line 494
        .battleType = TRAINER_BATTLE_TYPE_SINGLES,
#line 495
        .aiFlags = AI_FLAG_SMART_TRAINER,
#line 0
        .multiTeamSize = MULTI_TEAM_SIZE_FULL,
        .partySize = 2,
        .party = (const struct TrainerMon[])
        {
            {
#line 497
            .species = SPECIES_WOBBUFFET,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 497
            .heldItem = ITEM_SITRUS_BERRY,
#line 500
            .ev = TRAINER_PARTY_EVS(252, 0, 4, 0, 0, 252),
#line 502
            .iv = TRAINER_PARTY_IVS(31, 0, 31, 31, 31, 31),
#line 498
            .ability = ABILITY_SHADOW_TAG,
#line 499
            .lvl = 64,
            .ball = POKEBALL_COUNT,
#line 501
            .nature = NATURE_CALM,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 503
                MOVE_COUNTER,
                MOVE_MIRROR_COAT,
                MOVE_ENCORE,
                MOVE_DESTINY_BOND,
            },
            },
            {
#line 508
            .species = SPECIES_WEAVILE,
            .gender = TRAINER_MON_RANDOM_GENDER,
#line 508
            .heldItem = ITEM_LIFE_ORB,
#line 512
            .ev = TRAINER_PARTY_EVS(4, 252, 0, 252, 0, 0),
#line 511
            .iv = TRAINER_PARTY_IVS(31, 31, 31, 31, 31, 31),
#line 509
            .ability = ABILITY_PRESSURE,
#line 510
            .lvl = 65,
            .ball = POKEBALL_COUNT,
#line 513
            .nature = NATURE_JOLLY,
            .dynamaxLevel = MAX_DYNAMAX_LEVEL,
            .moves = {
#line 514
                MOVE_KNOCK_OFF,
                MOVE_ICE_SHARD,
                MOVE_TRIPLE_AXEL,
                MOVE_SWORDS_DANCE,
            },
            },
        },
    },
