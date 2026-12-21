@ Handled by data/scripts/day_care.inc

Route5_PokemonDayCare_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route5_PokemonDayCare_OnTransition
	.byte 0

@ MPFR note 69: the Pokemon left here wanders in the pen at the top left
Route5_PokemonDayCare_OnTransition:
	setflag FLAG_TEMP_1
	specialvar VAR_RESULT, MpfrGetRoute5DaycareGfx
	goto_if_eq VAR_RESULT, FALSE, Route5_PokemonDayCare_OnTransition_End
	clearflag FLAG_TEMP_1
Route5_PokemonDayCare_OnTransition_End:
	end

Route5_PokemonDayCare_EventScript_PenMon::
	lock
	faceplayer
	specialvar VAR_RESULT, MpfrGetRoute5DaycareGfx
	msgbox Route5_PokemonDayCare_Text_PenMon
	release
	end

Route5_PokemonDayCare_Text_PenMon::
	.string "It's enjoying its stay at the\n"
	.string "DAY-CARE.$"

Route5_PokemonDayCare_Text_WantMeToRaiseMon::
	.string "I run the DAY-CARE service.\p"
	.string "Would you like me to raise one of\n"
	.string "your POKéMON?$"

Route5_PokemonDayCare_Text_ComeAgain::
	.string "Come again.$"

Route5_PokemonDayCare_Text_WhichMonShouldIRaise::
	.string "Which POKéMON should I raise?$"

Route5_PokemonDayCare_Text_ComeAnytimeYouLike::
	.string "Fine.\n"
	.string "Come anytime you like.$"

Route5_PokemonDayCare_Text_LookAfterMonForAWhile::
	.string "Fine, I'll look after your\n"
	.string "{STR_VAR_1} for a while.$"

Route5_PokemonDayCare_Text_ComeSeeMeInAWhile::
	.string "Come see me in a while.$"

Route5_PokemonDayCare_Text_MonNeedsToSpendMoreTime::
	.string "You're back already?\p"
	.string "Your {STR_VAR_1} needs to spend\n"
	.string "some more time with me.$"

Route5_PokemonDayCare_Text_OweMeXForMonsReturn::
	.string "You owe me ¥{STR_VAR_2} for the return\n"
	.string "of this POKéMON.$"

Route5_PokemonDayCare_Text_ThankYouHeresMon::
	.string "Thank you!\n"
	.string "Here's your POKéMON.$"

Route5_PokemonDayCare_Text_PlayerGotMonBack::
	.string "{PLAYER} got {STR_VAR_1} back\n"
	.string "from the DAY-CARE MAN.$"

Route5_PokemonDayCare_Text_OnlyHaveOneMonWithYou::
	.string "Oh? You only have one POKéMON\n"
	.string "with you.$"

Route5_PokemonDayCare_Text_WhatWillYouBattleWith::
	.string "If you leave me that POKéMON,\n"
	.string "what will you battle with?$"

Route5_PokemonDayCare_Text_MonHasGrownByXLevels::
	.string "Your {STR_VAR_1} has grown a lot.\n"
	.string "Yes, quite a lot, I'd say.\p"
	.string "Let me see…\n"
	.string "By level, it's grown by {STR_VAR_2}.\p"
	.string "Aren't I great?$"

Route5_PokemonDayCare_Text_YouveGotNoRoomForIt::
	.string "You can't take this POKéMON back\n"
	.string "if you've got no room for it.$"

@ MPFR note 71
Route5_PokemonDayCare_Text_SentToBox::
	.string "Your party is full, so {STR_VAR_3}\n"
	.string "was sent to BOX “{STR_VAR_2}.”$"

Route5_PokemonDayCare_Text_BoxesFull::
	.string "Your party and your BOXES are all\n"
	.string "full. I'll keep looking after it.$"

Route5_PokemonDayCare_Text_DontHaveEnoughMoney::
	.string "You don't have enough money.$"

Route5_PokemonDayCare_Text_WantMeToTakeALookAtYours::
	.string "きみの\n"
	.string "みてみるかね？$"

Route5_PokemonDayCare_Text_CantAcceptMonWithHM::
	.string "わるいけど　ひでんのわざを　もった\n"
	.string "ポケモンは　あずかれないなぁ$"
