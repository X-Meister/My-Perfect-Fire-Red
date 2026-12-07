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
	setwildbattle SPECIES_MEWTWO, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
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
	.string "OAK, ELM and BIRCH all spoke of you.\n"
	.string "I came to see for myself.\p"
	.string "Beyond me sleeps a POKéMON born of\n"
	.string "human ambition.\p"
	.string "Show me that your bond with POKéMON\n"
	.string "is stronger than that. Ready?$"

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
	.string "ROWAN: OAK was right about you.\p"
	.string "The world holds far more POKéMON than\n"
	.string "any one region. Keep exploring,\l"
	.string "{PLAYER}. I'll be watching.$"

MPFR_Text_RowanDecline::
	.string "ROWAN: Then go. Return when you are\n"
	.string "ready to give it your all.$"
