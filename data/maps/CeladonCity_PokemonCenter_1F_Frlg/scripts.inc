.equ MPFR_RELEARNER_CAUGHT_MONS, 40

CeladonCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

CeladonCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_CELADON_CITY
	end

CeladonCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

CeladonCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox CeladonCity_PokemonCenter_1F_Text_PokeFluteAwakensSleepingMons, MSGBOX_NPC
	end

CeladonCity_PokemonCenter_1F_EventScript_CooltrainerF::
	msgbox CeladonCity_PokemonCenter_1F_Text_RodeHereFromFuchsia, MSGBOX_NPC
	end

CeladonCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox CeladonCity_PokemonCenter_1F_Text_GoToCyclingRoadIfIHadBike, MSGBOX_NPC
	end

CeladonCity_PokemonCenter_1F_Text_PokeFluteAwakensSleepingMons::
	.string "A POKé FLUTE awakens sleeping\n"
	.string "POKéMON. You know that.\p"
	.string "It does so with a sound that only\n"
	.string "they can hear.$"

CeladonCity_PokemonCenter_1F_Text_RodeHereFromFuchsia::
	.string "I rode here from FUCHSIA.\p"
	.string "It's an uphill ride on CYCLING\n"
	.string "ROAD, so I'm exhausted.$"

CeladonCity_PokemonCenter_1F_Text_GoToCyclingRoadIfIHadBike::
	.string "If I had a BIKE, I would go to\n"
	.string "CYCLING ROAD!$"


@ My Perfect Fire Red: Oak's Aide unlocks the summary-screen move relearner once enough species are caught.
CeladonCity_PokemonCenter_1F_EventScript_RelearnerAide::
	lock
	faceplayer
	call CeladonCity_PokemonCenter_1F_EventScript_RelearnerAideInfo
	goto_if_set FLAG_MPFR_RELEARNER_UNLOCKED, CeladonCity_PokemonCenter_1F_EventScript_RelearnerAideExplain
	msgbox CeladonCity_PokemonCenter_1F_Text_RelearnerAideAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Aide_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetFrlgPokedexCount
	buffernumberstring STR_VAR_3, VAR_0x8006
	call CeladonCity_PokemonCenter_1F_EventScript_RelearnerAideInfo
	goto_if_lt VAR_0x8006, MPFR_RELEARNER_CAUGHT_MONS, Aide_EventScript_HaventCaughtEnough
	msgbox CeladonCity_PokemonCenter_1F_Text_RelearnerAideGreat
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	waitfanfare
	setflag FLAG_MPFR_RELEARNER_UNLOCKED
	goto CeladonCity_PokemonCenter_1F_EventScript_RelearnerAideExplain
	end

CeladonCity_PokemonCenter_1F_EventScript_RelearnerAideExplain::
	msgbox CeladonCity_PokemonCenter_1F_Text_RelearnerAideExplain
	release
	end

CeladonCity_PokemonCenter_1F_EventScript_RelearnerAideInfo::
	buffernumberstring STR_VAR_1, MPFR_RELEARNER_CAUGHT_MONS
	bufferstring STR_VAR_2, CeladonCity_PokemonCenter_1F_Text_MoveRelearner
	return

CeladonCity_PokemonCenter_1F_Text_MoveRelearner::
	.string "MOVE RELEARNER$"

CeladonCity_PokemonCenter_1F_Text_RelearnerAideAsk::
	.string "Hi! I'm one of PROF. OAK's AIDES.\p"
	.string "If you've caught {STR_VAR_1} kinds of\n"
	.string "POKéMON, I can set up your POKéDEX\l"
	.string "so your POKéMON can relearn moves.\p"
	.string "Have you caught at least\n"
	.string "{STR_VAR_1} kinds of POKéMON?$"

CeladonCity_PokemonCenter_1F_Text_RelearnerAideGreat::
	.string "Great! You have caught\n"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "There, all set!$"

CeladonCity_PokemonCenter_1F_Text_RelearnerAideExplain::
	.string "Open a POKéMON's SUMMARY and go\n"
	.string "to its MOVES page. Press START\l"
	.string "to relearn moves.\p"
	.string "It can relearn level-up moves,\n"
	.string "EGG MOVES, TM moves and tutor\l"
	.string "moves it's able to learn!$"
