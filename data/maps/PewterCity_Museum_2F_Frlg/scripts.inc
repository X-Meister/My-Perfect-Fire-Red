PewterCity_Museum_2F_Frlg_MapScripts::
	.byte 0

PewterCity_Museum_2F_EventScript_Man::
	msgbox PewterCity_Museum_1F_Text_WhatsSpecialAboutMoonStone, MSGBOX_NPC
	end

PewterCity_Museum_2F_EventScript_OldMan::
	msgbox PewterCity_Museum_1F_Text_BoughtColorTVForMoonLanding, MSGBOX_NPC
	end

PewterCity_Museum_2F_EventScript_Scientist::
	msgbox PewterCity_Museum_1F_Text_RunningSpaceExhibitThisMonth, MSGBOX_NPC
	end

PewterCity_Museum_2F_EventScript_LittleGirl::
	msgbox PewterCity_Museum_1F_Text_AskedDaddyToCatchPikachu, MSGBOX_NPC
	end

PewterCity_Museum_2F_EventScript_BaldingMan::
	msgbox PewterCity_Museum_1F_Text_PikachuSoonIPromise, MSGBOX_NPC
	end

PewterCity_Museum_2F_EventScript_SpaceShuttle::
	msgbox PewterCity_Museum_1F_Text_SpaceShuttle, MSGBOX_SIGN
	end

PewterCity_Museum_2F_EventScript_MoonStone::
	lockall
	msgbox PewterCity_Museum_1F_Text_MeteoriteThatFellOnMtMoon
	special MpfrHasPartyDeoxys
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Museum_2F_EventScript_MoonStoneEnd
	msgbox MPFR_Text_DeoxysReactsToMeteorite
	dynmultichoice 0, 0, TRUE, 5, 0, DYN_MULTICHOICE_CB_NONE, MPFR_Text_DeoxysNormal, MPFR_Text_DeoxysAttack, MPFR_Text_DeoxysDefense, MPFR_Text_DeoxysSpeed, MPFR_Text_DeoxysLeave
	goto_if_ge VAR_RESULT, 4, PewterCity_Museum_2F_EventScript_MoonStoneEnd
	copyvar VAR_0x8004, VAR_RESULT
	special MpfrSetDeoxysForm
	playse SE_M_DETECT
	waitse
	msgbox MPFR_Text_DeoxysChangedForm
PewterCity_Museum_2F_EventScript_MoonStoneEnd:
	releaseall
	end

MPFR_Text_DeoxysReactsToMeteorite:
	.string "DEOXYS is reacting to the\n"
	.string "meteorite!\p"
	.string "Which FORME should it take?$"

MPFR_Text_DeoxysChangedForm:
	.string "DEOXYS changed its FORME!$"

MPFR_Text_DeoxysNormal:
	.string "NORMAL FORME$"
MPFR_Text_DeoxysAttack:
	.string "ATTACK FORME$"
MPFR_Text_DeoxysDefense:
	.string "DEFENSE FORME$"
MPFR_Text_DeoxysSpeed:
	.string "SPEED FORME$"
MPFR_Text_DeoxysLeave:
	.string "LEAVE IT$"

Text_SeismicTossTeach::
	.string "The secrets of space…\n"
	.string "The mysteries of earth…\p"
	.string "There are so many things about\n"
	.string "which we know so little.\p"
	.string "But that should spur us to study\n"
	.string "harder, not toss in the towel.\p"
	.string "The only thing you should toss…\p"
	.string "Well, how about SEISMIC TOSS?\n"
	.string "Should I teach that to a POKéMON?$"

Text_SeismicTossDeclined::
	.string "Is that so?\n"
	.string "I'm sure you'll be back for it.$"

Text_SeismicTossWhichMon::
	.string "Which POKéMON wants to learn\n"
	.string "SEISMIC TOSS?$"

Text_SeismicTossTaught::
	.string "I hope you won't toss in the towel.\n"
	.string "Keep it up.$"

PewterCity_Museum_1F_Text_WhatsSpecialAboutMoonStone::
	.string "MOON STONE, huh?\p"
	.string "What's so special about it?\n"
	.string "Looks like an ordinary rock to me.$"

PewterCity_Museum_1F_Text_BoughtColorTVForMoonLanding::
	.string "They say CLEFAIRY came to MT. MOON\n"
	.string "from the moon itself, riding a\l"
	.string "falling star.\p"
	.string "On quiet nights, they dance under\n"
	.string "the full moon!$"

PewterCity_Museum_1F_Text_RunningSpaceExhibitThisMonth::
	.string "This month, we're running a space\n"
	.string "exhibit.$"

PewterCity_Museum_1F_Text_AskedDaddyToCatchPikachu::
	.string "I want a PIKACHU!\n"
	.string "It's so cute!\p"
	.string "I asked my daddy to catch me one!$"

PewterCity_Museum_1F_Text_PikachuSoonIPromise::
	.string "Yeah, a PIKACHU soon, I promise!$"

PewterCity_Museum_1F_Text_SpaceShuttle::
	.string "Space Shuttle$"

PewterCity_Museum_1F_Text_MeteoriteThatFellOnMtMoon::
	.string "A meteorite that fell on MT. MOON.\n"
	.string "It is thought to be a MOON STONE.$"

