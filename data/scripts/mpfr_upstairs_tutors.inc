@ My Perfect Fire Red (tutor + TM plan, Dec 16): Pokemon Center 2F tutors.
@ Left attendant (was Wireless Club) = utility tutor (status moves).
@ Middle attendant (was Union Room) = combat tutor (damaging moves).
@ Before the first Hall of Fame (FLAG_SYS_GAME_CLEAR) both are "under maintenance".
@ The list is every move the Pokemon can learn in any official game, minus old dropped moves,
@ the 100 TM moves, the HM moves and its own level-up moves (Jesus, Dec 16).
@ Each move's first lesson costs money by power, then it's free for every Pokemon.
@ Logic in src/move_relearner.c (MPFR section). The Direct Corner attendant is unchanged.

MPFR_EventScript_UpstairsUtilityTutor::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, MPFR_EventScript_UpstairsMaintenance
	msgbox MPFR_Text_UpstairsUtilityIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, MPFR_EventScript_UpstairsBye
	setvar VAR_0x8005, MPFR_UPSTAIRS_UTILITY
	goto MPFR_EventScript_UpstairsTutorChooseMon
	end

MPFR_EventScript_UpstairsCombatTutor::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, MPFR_EventScript_UpstairsMaintenance
	msgbox MPFR_Text_UpstairsCombatIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, MPFR_EventScript_UpstairsBye
	setvar VAR_0x8005, MPFR_UPSTAIRS_COMBAT
	goto MPFR_EventScript_UpstairsTutorChooseMon
	end

MPFR_EventScript_UpstairsTutorChooseMon::
	special MpfrUpstairsTutorBegin
	getpartysize
	goto_if_eq VAR_RESULT, 0, MPFR_EventScript_UpstairsEnd
	msgbox MPFR_Text_UpstairsWhichMon
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, MPFR_EventScript_UpstairsEnd
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, MPFR_EventScript_UpstairsNothing
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_UpstairsNothing
	@ MPFR note 54: the tutor screen (src/mpfr_tutor_menu.c); VAR_0x8005 = MPFR_UPSTAIRS_* = MPFR_TUTOR_* + 1
	addvar VAR_0x8005, 1
	special MpfrTutorMenuOpen
	waitstate
	special MpfrTutorMenuClose
	special MpfrUpstairsTutorEnd
	goto MPFR_EventScript_UpstairsBye
	end

MPFR_EventScript_UpstairsNothing::
	special MpfrUpstairsTutorEnd
	msgbox MPFR_Text_UpstairsNothing
	release
	end

MPFR_EventScript_UpstairsEnd::
	special MpfrUpstairsTutorEnd
MPFR_EventScript_UpstairsBye::
	msgbox MPFR_Text_UpstairsBye
	release
	end

MPFR_EventScript_UpstairsMaintenance::
	msgbox MPFR_Text_UpstairsMaintenance
	release
	end

MPFR_Text_UpstairsMaintenance::
	.string "We're sorry. This service is\n"
	.string "undergoing maintenance.\p"
	.string "Please come back later.$"

MPFR_Text_UpstairsUtilityIntro::
	.string "Welcome to the UTILITY TUTOR.\p"
	.string "I teach status moves from any region\n"
	.string "that TMs, HMs and level-ups can't.\p"
	.string "The first lesson of a move costs\n"
	.string "¥2,000. After that, it's free\l"
	.string "for every POKéMON.\p"
	.string "Shall I teach a move?$"

MPFR_Text_UpstairsCombatIntro::
	.string "Welcome to the COMBAT TUTOR.\p"
	.string "I teach attacks from any region\n"
	.string "that TMs, HMs and level-ups can't.\p"
	.string "The first lesson of a move costs\n"
	.string "¥1,000 to ¥5,000 by its power.\l"
	.string "After that, it's free for all.\p"
	.string "Shall I teach a move?$"

MPFR_Text_UpstairsWhichMon::
	.string "Which POKéMON should learn?$"

MPFR_Text_UpstairsNothing::
	.string "I have nothing more to teach\n"
	.string "that POKéMON.$"

MPFR_Text_UpstairsBye::
	.string "Please come again!$"
