@ My Perfect Fire Red: postgame static legendaries / Paradox Pokemon (table in src/mpfr_statics.c)
MPFR_EventScript_StaticMon::
	lock
	faceplayer
	special MpfrSetupStaticBattle
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_StaticMonEnd
	waitse
	playmoncry VAR_0x8004, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MPFR_EventScript_StaticMonGone
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MPFR_EventScript_StaticMonGone
MPFR_EventScript_StaticMonEnd:
	release
	end

MPFR_EventScript_StaticMonGone:
	special MpfrMarkStaticDone
	goto EventScript_RemoveStaticMon
	end

@ ---- Mythical events: the professors meet you at the spot, then the mythical appears ----
MPFR_EventScript_MansionOak::
	lock
	faceplayer
	msgbox MPFR_Text_MansionOakIntro
	closemessage
	applymovement LOCALID_MPFR_MANSION_OAK, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	setflag FLAG_MPFR_MEW_EVENT_DONE
	clearflag FLAG_MPFR_STATIC_HIDE
	playse SE_M_DETECT
	addobject LOCALID_MPFR_STATIC_MEW
	waitse
	playmoncry SPECIES_MEW, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	applymovement LOCALID_MPFR_MANSION_OAK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_MansionOakOutro
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_MANSION_OAK
	setflag FLAG_MPFR_EVENT_PROF_HIDE
	fadescreen FADE_FROM_BLACK
	release
	end

MPFR_EventScript_ForestElm::
	lock
	faceplayer
	msgbox MPFR_Text_ForestElmIntro
	closemessage
	applymovement LOCALID_MPFR_FOREST_ELM, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	setflag FLAG_MPFR_CELEBI_EVENT_DONE
	clearflag FLAG_MPFR_STATIC_HIDE
	playse SE_M_DETECT
	addobject LOCALID_MPFR_STATIC_CELEBI
	waitse
	playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	applymovement LOCALID_MPFR_FOREST_ELM, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_ForestElmOutro
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_FOREST_ELM
	setflag FLAG_MPFR_EVENT_PROF_HIDE
	fadescreen FADE_FROM_BLACK
	release
	end

MPFR_EventScript_MtMoonBirch::
	lock
	faceplayer
	msgbox MPFR_Text_MtMoonBirchIntro
	closemessage
	applymovement LOCALID_MPFR_MTMOON_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 30
	setflag FLAG_MPFR_JIRACHI_EVENT_DONE
	clearflag FLAG_MPFR_STATIC_HIDE
	playse SE_M_DETECT
	addobject LOCALID_MPFR_STATIC_JIRACHI
	waitse
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	applymovement LOCALID_MPFR_MTMOON_BIRCH, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_MtMoonBirchOutro
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_MTMOON_BIRCH
	setflag FLAG_MPFR_EVENT_PROF_HIDE
	fadescreen FADE_FROM_BLACK
	release
	end

MPFR_Text_MansionOakIntro:
	.string "OAK: Ah, {PLAYER}! You came.\p"
	.string "The scientist who lived here kept a\n"
	.string "journal. He wrote of a POKéMON\l"
	.string "found deep in a jungle in GUIANA:\l"
	.string "MEW.\p"
	.string "They say MEW carries the genes of\n"
	.string "every POKéMON. It's the ancestor\l"
	.string "of them all.\p"
	.string "The scientists brought it here and\n"
	.string "made a new POKéMON from its genes.\l"
	.string "That POKéMON was MEWTWO.\p"
	.string "MEW is shy and rarely seen. But I\n"
	.string "believe it comes back to this lab,\l"
	.string "where its child was born.\p"
	.string "With MEWTWO's power stirring in\n"
	.string "CERULEAN CAVE, I think MEW is\l"
	.string "worried about what became of it.\p"
	.string "…{PLAYER}, do you feel that?$"

MPFR_Text_MansionOakOutro:
	.string "OAK: It's MEW! The ancestor of every\n"
	.string "POKéMON, right in front of us!\p"
	.string "This is your moment, {PLAYER}.\n"
	.string "I'll be waiting back at my lab!$"

MPFR_Text_ForestElmIntro:
	.string "ELM: {PLAYER}! Over here!\p"
	.string "In JOHTO we tell of CELEBI, the\n"
	.string "voice of the forest. It travels\l"
	.string "through time to protect old woods.\p"
	.string "Wherever CELEBI appears, the trees\n"
	.string "and grass grow strong and healthy.\p"
	.string "VIRIDIAN FOREST is one of the\n"
	.string "oldest forests in KANTO. Many\l"
	.string "trainers catch their first bug\l"
	.string "POKéMON here.\p"
	.string "So many young trainers passing\n"
	.string "through… I think CELEBI has come\l"
	.string "to watch over the forest and them.\p"
	.string "It's the same in ILEX FOREST back\n"
	.string "home, where it guards a shrine.\p"
	.string "Shh… Listen…$"

MPFR_Text_ForestElmOutro:
	.string "ELM: CELEBI! It answered the\n"
	.string "forest's call!\p"
	.string "Good luck, {PLAYER}. I'll head back\n"
	.string "to PROF. OAK's lab!$"

MPFR_Text_MtMoonBirchIntro:
	.string "BIRCH: Ha ha! You found me!\p"
	.string "Long ago, a meteor fell right here.\n"
	.string "It's why MT. MOON is full of\l"
	.string "MOON STONES.\p"
	.string "In HOENN we tell of JIRACHI. It\n"
	.string "sleeps for a thousand years, then\l"
	.string "wakes for seven days to grant\l"
	.string "wishes.\p"
	.string "JIRACHI is tied to the stars and\n"
	.string "comets that cross the sky.\p"
	.string "I think it rode a falling star down\n"
	.string "to KANTO. Now the energy in these\l"
	.string "MOON STONES is waking it up.\p"
	.string "And maybe the wishes of all the\n"
	.string "trainers in KANTO helped, too!\p"
	.string "Come on, {PLAYER}. Make a wish\n"
	.string "with me!$"

MPFR_Text_MtMoonBirchOutro:
	.string "BIRCH: JIRACHI! Your wish came\n"
	.string "true!\p"
	.string "Oh, one more thing, {PLAYER}.\n"
	.string "Have you noticed the weather?\p"
	.string "Pouring rain around SEAFOAM\n"
	.string "ISLANDS. A heat wave on ONE\l"
	.string "ISLAND near MT. EMBER.\p"
	.string "In HOENN, that means only one\n"
	.string "thing. KYOGRE of the sea and\l"
	.string "GROUDON of the land are awake!\p"
	.string "KYOGRE must be in the deepest\n"
	.string "pool of SEAFOAM ISLANDS.\p"
	.string "GROUDON must be at the bottom\n"
	.string "of MT. EMBER's RUBY PATH.\p"
	.string "If you catch them both, the sky\n"
	.string "may not stay quiet for long.\l"
	.string "RAYQUAZA keeps those two in check.\p"
	.string "Watch the sky over SEVAULT\n"
	.string "CANYON! See you at OAK's lab!$"
