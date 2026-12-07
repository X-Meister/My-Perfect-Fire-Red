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
	.string "journal. He wrote of a POKéMON born\l"
	.string "deep in a jungle in GUIANA.\p"
	.string "He named it MEW. He said it still\n"
	.string "returns to this lab when it senses\l"
	.string "a trainer with a pure heart.\p"
	.string "…{PLAYER}, do you feel that?$"

MPFR_Text_MansionOakOutro:
	.string "OAK: It's MEW! The ancestor of every\n"
	.string "POKéMON, right in front of us!\p"
	.string "This is your moment, {PLAYER}.\n"
	.string "I'll be waiting back at my lab!$"

MPFR_Text_ForestElmIntro:
	.string "ELM: {PLAYER}! Over here!\p"
	.string "This forest feels just like ILEX\n"
	.string "FOREST back home in JOHTO.\p"
	.string "Legends say a POKéMON travels\n"
	.string "through time to protect forests\l"
	.string "like this one. It's called CELEBI.\p"
	.string "Shh… Listen…$"

MPFR_Text_ForestElmOutro:
	.string "ELM: CELEBI! It answered the\n"
	.string "forest's call!\p"
	.string "Good luck, {PLAYER}. I'll head back\n"
	.string "to PROF. OAK's lab!$"

MPFR_Text_MtMoonBirchIntro:
	.string "BIRCH: Ha ha! You found me!\p"
	.string "This crater was made by a falling\n"
	.string "star, you know.\p"
	.string "In HOENN we tell of a POKéMON that\n"
	.string "wakes for seven days every thousand\l"
	.string "years to grant wishes. JIRACHI!\p"
	.string "Come on, {PLAYER}. Make a wish\n"
	.string "with me!$"

MPFR_Text_MtMoonBirchOutro:
	.string "BIRCH: JIRACHI! Your wish came\n"
	.string "true!\p"
	.string "Go on, show it what you've got!\n"
	.string "I'll see you back at OAK's lab!$"
