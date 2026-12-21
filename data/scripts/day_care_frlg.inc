Route5_PokemonDayCare_EventScript_DaycareMan::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, IsThereMonInRoute5Daycare
	goto_if_eq VAR_RESULT, TRUE, Route5_PokemonDayCare_EventScript_CheckOnMon
	msgbox Route5_PokemonDayCare_Text_WantMeToRaiseMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route5_PokemonDayCare_EventScript_TryGiveMon
	msgbox MPFR_Text_DaycareIncenseHint
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_TryGiveMon::
	@ MPFR note 44: pick from the PC boxes or the party
	msgbox Route5_PokemonDayCare_Text_WhichMonShouldIRaise
	hidemoneybox
	chooseboxmon SELECT_PC_MON_DAYCARE
	waitstate
	showmoneybox 0, 0
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, Route5_PokemonDayCare_EventScript_ComeAgain
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_eq VAR_RESULT, 0, Route5_PokemonDayCare_EventScript_OnlyOneAliveMonInParty
	specialvar VAR_0x8005, GetSelectedMonNicknameAndSpecies
	msgbox Route5_PokemonDayCare_Text_LookAfterMonForAWhile
	waitse
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
	msgbox Route5_PokemonDayCare_Text_ComeSeeMeInAWhile
	waitmoncry
	special PutMonInRoute5Daycare
	callnative UpdateFollowingPokemon
	@ MPFR note 69: show it in the pen right away
	specialvar VAR_RESULT, MpfrGetRoute5DaycareGfx
	clearflag FLAG_TEMP_1
	addobject LOCALID_MPFR_DAYCARE_PEN_MON
	incrementgamestat GAME_STAT_USED_DAYCARE
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_ComeAgain::
	msgbox Route5_PokemonDayCare_Text_ComeAnytimeYouLike
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_OnlyOneMonInParty::
	msgbox Route5_PokemonDayCare_Text_OnlyHaveOneMonWithYou
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_OnlyOneAliveMonInParty::
	msgbox Route5_PokemonDayCare_Text_WhatWillYouBattleWith
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_CheckOnMon::
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetNumLevelsGainedForRoute5DaycareMon
	copyvar VAR_0x8009, VAR_RESULT @ MPFR D52: remember for the relearn offer
	call_if_ne VAR_RESULT, 0, Route5_PokemonDayCare_EventScript_MonHasGrownByXLevels
	call_if_eq VAR_RESULT, 0, Route5_PokemonDayCare_EventScript_NotEnoughTime
	special GetCostToWithdrawRoute5DaycareMon
	msgbox Route5_PokemonDayCare_Text_OweMeXForMonsReturn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route5_PokemonDayCare_EventScript_TryRetrieveMon
	goto Route5_PokemonDayCare_EventScript_ComeAgain
	end

Route5_PokemonDayCare_EventScript_MonHasGrownByXLevels::
	msgbox Route5_PokemonDayCare_Text_MonHasGrownByXLevels
	return

Route5_PokemonDayCare_EventScript_NotEnoughTime::
	msgbox Route5_PokemonDayCare_Text_MonNeedsToSpendMoreTime
	return

Route5_PokemonDayCare_EventScript_TryRetrieveMon::
	@ MPFR note 71: a full party is fine, the Pokemon goes to the PC
	specialvar VAR_RESULT, IsEnoughForCostInVar0x8005
	goto_if_eq VAR_RESULT, TRUE, Route5_PokemonDayCare_EventScript_RetrieveMon
	msgbox Route5_PokemonDayCare_Text_DontHaveEnoughMoney
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_RetrieveMon::
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, TakePokemonFromRoute5Daycare
	goto_if_eq VAR_RESULT, SPECIES_NONE, Route5_PokemonDayCare_EventScript_BoxesFull
	special SubtractMoneyFromVar0x8005
	updatemoneybox
	removeobject LOCALID_MPFR_DAYCARE_PEN_MON
	setflag FLAG_TEMP_1
	copyvar VAR_0x8008, VAR_RESULT
	goto_if_eq VAR_0x800A, 1, Route5_PokemonDayCare_EventScript_RetrieveMonToBox
	getpartysize
	subvar VAR_RESULT, 1
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	copyvar VAR_RESULT, VAR_0x8008
	msgbox Route5_PokemonDayCare_Text_ThankYouHeresMon
	textcolor NPC_TEXT_COLOR_NEUTRAL
	waitse
	playmoncry VAR_RESULT, CRY_MODE_NORMAL
	msgbox Route5_PokemonDayCare_Text_PlayerGotMonBack
	call EventScript_RestorePrevTextColor
	waitmoncry
	goto_if_ne VAR_0x8009, 0, MPFR_EventScript_Route5DaycareRelearn
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

@ MPFR D52: after it gained levels, the Day-Care Man can help it remember a level-up move (free)
MPFR_EventScript_Route5DaycareRelearn::
	msgbox MPFR_Text_Route5DaycareRememberMove, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Route5_PokemonDayCare_EventScript_CloseMoneyBox
	hidemoneybox
	getpartysize
	subvar VAR_RESULT, 1
	copyvar VAR_0x8004, VAR_RESULT
	setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_Route5DaycareNothingToRelearn
	msgbox MPFR_Text_Route5DaycareWhichMove
	special TeachMoveRelearnerMove
	waitstate
	release
	end

MPFR_EventScript_Route5DaycareNothingToRelearn::
	msgbox MPFR_Text_Route5DaycareNothingToRelearn
	release
	end

MPFR_Text_Route5DaycareRememberMove:
	.string "Did it forget a move you liked?\n"
	.string "I can help it remember.$"

MPFR_Text_Route5DaycareWhichMove:
	.string "Which move should it remember?$"

MPFR_Text_Route5DaycareNothingToRelearn:
	.string "Hm, it doesn't seem to have any\n"
	.string "moves to remember.$"

@ MPFR note 71: party was full, the Pokemon went to a PC box (nickname in STR_VAR_1, box in STR_VAR_2)
Route5_PokemonDayCare_EventScript_RetrieveMonToBox::
	msgbox Route5_PokemonDayCare_Text_ThankYouHeresMon
	textcolor NPC_TEXT_COLOR_NEUTRAL
	waitse
	playmoncry VAR_RESULT, CRY_MODE_NORMAL
	msgbox Route5_PokemonDayCare_Text_SentToBox
	call EventScript_RestorePrevTextColor
	waitmoncry
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_BoxesFull::
	msgbox Route5_PokemonDayCare_Text_BoxesFull
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_NoRoomInParty::
	msgbox Route5_PokemonDayCare_Text_YouveGotNoRoomForIt
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox
	end

Route5_PokemonDayCare_EventScript_CloseMoneyBox::
	hidemoneybox
	release
	end

MPFR_Text_DaycareIncenseHint::
	.string "Come again.\p"
	.string "Oh, and remember: a baby's egg\n"
	.string "needs no incense these days.\l"
	.string "Breed SNORLAX and you get MUNCHLAX!\p"
	.string "Two POKéMON? Try the DAY CARE on\n"
	.string "FOUR ISLAND.$"
