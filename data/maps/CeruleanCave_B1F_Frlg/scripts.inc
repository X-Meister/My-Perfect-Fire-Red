CeruleanCave_B1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, CeruleanCave_B1F_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCave_B1F_OnTransition
	.byte 0

CeruleanCave_B1F_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, CeruleanCave_B1F_EventScript_TryRemoveMewtwo
	end

CeruleanCave_B1F_EventScript_TryRemoveMewtwo::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

CeruleanCave_B1F_OnTransition::
	call_if_unset FLAG_FOUGHT_MEWTWO, CeruleanCave_B1F_EventScript_ShowMewtwo
	call MPFR_EventScript_SetRowanVisibility
	end

CeruleanCave_B1F_EventScript_ShowMewtwo::
	clearflag FLAG_HIDE_MEWTWO
	return

CeruleanCave_B1F_EventScript_Mewtwo::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	message CeruleanCave_B1F_Text_Mew
	waitmessage
	waitmoncry
	delay 20
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	special MpfrSetupMewtwoBattle @ MPFR: Lv70, Mewtwonite X, Mega Mewtwo X in battle
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_SMART_WILD_AI_FLAG @ MPFR
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, CeruleanCave_B1F_EventScript_DefeatedMewtwo
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, CeruleanCave_B1F_EventScript_RanFromMewtwo
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, CeruleanCave_B1F_EventScript_RanFromMewtwo
	setflag FLAG_FOUGHT_MEWTWO
	release
	end

CeruleanCave_B1F_EventScript_DefeatedMewtwo::
	setflag FLAG_FOUGHT_MEWTWO
	goto EventScript_RemoveStaticMon
	end

CeruleanCave_B1F_EventScript_RanFromMewtwo::
	setvar VAR_0x8004, SPECIES_MEWTWO
	goto EventScript_MonFlewAway
	end

CeruleanCave_B1F_Text_Mew::
	.string "Mew!$"


@ My Perfect Fire Red: Professor Rowan, final boss (user team). Appears after Oak, Elm and Birch
@ are beaten (FLAG_MPFR_PROFS_DONE), guards Mewtwo's chamber, heals you first, one time only.
MPFR_EventScript_SetRowanVisibility::
	setflag FLAG_MPFR_HIDE_ROWAN
	goto_if_unset FLAG_MPFR_PROFS_DONE, Common_EventScript_NopReturn
	goto_if_defeated TRAINER_PROF_ROWAN_FINAL_BOSS, Common_EventScript_NopReturn
	clearflag FLAG_MPFR_HIDE_ROWAN
	return

MPFR_EventScript_ProfRowan::
	lock
	faceplayer
	msgbox MPFR_Text_RowanIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_RowanDecline
	msgbox MPFR_Text_RowanHeal
	special HealPlayerParty
	playfanfare MUS_HEAL
	waitfanfare
	msgbox MPFR_Text_RowanChallenge
	trainerbattle_no_intro TRAINER_PROF_ROWAN_FINAL_BOSS, MPFR_Text_RowanDefeat
	msgbox MPFR_Text_RowanFarewell
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_CERULEAN_CAVE_ROWAN
	setflag FLAG_MPFR_HIDE_ROWAN
	fadescreen FADE_FROM_BLACK
	release
	end

MPFR_EventScript_RowanDecline::
	msgbox MPFR_Text_RowanDecline
	release
	end

MPFR_Text_RowanIntro::
	.string "ROWAN: So you are {PLAYER}.\n"
	.string "I am ROWAN, from the SINNOH region.\p"
	.string "OAK sent for ELM and BIRCH.\n"
	.string "Nobody sent for me.\p"
	.string "My POKéMON brought me here. They\n"
	.string "sensed a strange energy around\l"
	.string "this world, and I trusted them.\p"
	.string "But since we arrived, they have\n"
	.string "stopped caring about the energy.\p"
	.string "They sensed an exceptionally\n"
	.string "strong TRAINER. They want to test\l"
	.string "themselves against you. Ready?$"

MPFR_Text_RowanHeal::
	.string "Then your POKéMON shall face me\n"
	.string "at their best.$"

MPFR_Text_RowanChallenge::
	.string "ROWAN: Time, space and antimatter.\n"
	.string "Let us begin!$"

MPFR_Text_RowanDefeat::
	.string "Hmph! Splendid.\n"
	.string "Truly splendid!$"

MPFR_Text_RowanFarewell::
	.string "ROWAN: Hmm. Now I understand\n"
	.string "their interest.\p"
	.string "The strange energy brought us to\n"
	.string "KANTO. Your strength gave us a\l"
	.string "reason to stay.\p"
	.string "One more thing, {PLAYER}. I was not\n"
	.string "the only one who came.\p"
	.string "Another TRAINER of rare skill\n"
	.string "followed the same signs here.\p"
	.string "I suspect research alone will not\n"
	.string "satisfy her curiosity.\p"
	.string "Sooner or later, she will want to\n"
	.string "test KANTO's new CHAMPION herself.$"

MPFR_Text_RowanDecline::
	.string "ROWAN: Then go. Return when you are\n"
	.string "ready to give it your all.$"
