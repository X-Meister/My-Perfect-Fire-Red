PalletTown_PlayersHouse_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_PlayersHouse_2F_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PalletTown_PlayersHouse_2F_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PalletTown_PlayersHouse_2F_OnFrame
	.byte 0

PalletTown_PlayersHouse_2F_OnTransition::
	call_if_eq VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_EventScript_SetRespawn
	end

PalletTown_PlayersHouse_2F_EventScript_SetRespawn::
	setrespawn HEAL_LOCATION_PALLET_TOWN
	return

PalletTown_PlayersHouse_2F_OnWarp::
	map_script_2 VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_FirstWarpIn
	.2byte 0

PalletTown_PlayersHouse_2F_FirstWarpIn::
	turnobject LOCALID_PLAYER, DIR_NORTH
	setvar VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 1
	end

@ MPFR note 58: pick the difficulty once, right after a new game starts (scene 1 -> 2).
PalletTown_PlayersHouse_2F_OnFrame::
	map_script_2 VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 1, PalletTown_PlayersHouse_2F_EventScript_PickDifficulty
	.2byte 0

PalletTown_PlayersHouse_2F_EventScript_PickDifficulty::
	lockall
	msgbox PalletTown_PlayersHouse_2F_Text_DifficultyIntro, MSGBOX_DEFAULT
	msgbox PalletTown_PlayersHouse_2F_Text_PlayHardMode, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_2F_EventScript_PickNormal
	setflag FLAG_MPFR_HARD_MODE
	msgbox PalletTown_PlayersHouse_2F_Text_HardModeSet, MSGBOX_DEFAULT
	goto PalletTown_PlayersHouse_2F_EventScript_DifficultyDone

PalletTown_PlayersHouse_2F_EventScript_PickNormal::
	clearflag FLAG_MPFR_HARD_MODE
	msgbox PalletTown_PlayersHouse_2F_Text_NormalModeSet, MSGBOX_DEFAULT
PalletTown_PlayersHouse_2F_EventScript_DifficultyDone::
	setvar VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 2
	releaseall
	end

PalletTown_PlayersHouse_2F_Text_DifficultyIntro::
	.string "Choose your challenge.\p"
	.string "NORMAL: each GYM BADGE raises your\n"
	.string "POKéMON's stats in battle.\p"
	.string "HARD: GYM BADGES give no stat\n"
	.string "boosts. This can't be changed later.$"

PalletTown_PlayersHouse_2F_Text_PlayHardMode::
	.string "Play on HARD mode?$"

PalletTown_PlayersHouse_2F_Text_HardModeSet::
	.string "HARD mode it is. Good luck!$"

PalletTown_PlayersHouse_2F_Text_NormalModeSet::
	.string "NORMAL mode it is. Have fun!$"

PalletTown_PlayersHouse_2F_EventScript_NES::
	msgbox PalletTown_PlayersHouse_2F_Text_PlayedWithNES, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_2F_EventScript_Sign::
	msgbox PalletTown_PlayersHouse_2F_Text_PressLRForHelp, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_2F_Text_PlayedWithNES::
	.string "{PLAYER} played a retro game on the\n"
	.string "NES.\p"
	.string "…Okay! It's time to go!$"

PalletTown_PlayersHouse_2F_Text_PressLRForHelp::
	.string "It's a posted notice…\p"
	.string "Press SELECT to use a KEY ITEM you\n"
	.string "registered. You can register up to\l"
	.string "four!$"

