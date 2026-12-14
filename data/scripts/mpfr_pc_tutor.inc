@ My Perfect Fire Red (playtest Draft 2, item 17): move tutor next to the nurse in every
@ Pokemon Center. Moves unlock by badge count; the first lesson of each move costs
@ 2 TINY MUSHROOMS or 1 BIG MUSHROOM, then that move is free. Logic in src/mpfr_pc_tutor.c.
MPFR_EventScript_PCTutor::
	lock
	faceplayer
	msgbox MPFR_Text_PCTutorIntro
MPFR_EventScript_PCTutorMenu::
	message MPFR_Text_PCTutorWhichMove
	waitmessage
	specialvar VAR_0x8006, CountPlayerBadges
	dynmultipush MPFR_Text_PCTutorSeismicToss, 0
	dynmultipush MPFR_Text_PCTutorCounter, 1
	dynmultipush MPFR_Text_PCTutorMimic, 2
	dynmultipush MPFR_Text_PCTutorMetronome, 3
	goto_if_lt VAR_0x8006, 1, MPFR_EventScript_PCTutorShow
	dynmultipush MPFR_Text_PCTutorDreamEater, 4
	dynmultipush MPFR_Text_PCTutorHyperVoice, 5
	dynmultipush MPFR_Text_PCTutorHealBell, 6
	goto_if_lt VAR_0x8006, 3, MPFR_EventScript_PCTutorShow
	dynmultipush MPFR_Text_PCTutorSuperpower, 7
	dynmultipush MPFR_Text_PCTutorIronTail, 8
	dynmultipush MPFR_Text_PCTutorSoftBoiled, 9
	goto_if_lt VAR_0x8006, 5, MPFR_EventScript_PCTutorShow
	dynmultipush MPFR_Text_PCTutorSuckerPunch, 10
	dynmultipush MPFR_Text_PCTutorAquaTail, 11
	dynmultipush MPFR_Text_PCTutorExplosion, 12
	goto_if_lt VAR_0x8006, 7, MPFR_EventScript_PCTutorShow
	dynmultipush MPFR_Text_PCTutorDoubleEdge, 13
	goto_if_unset FLAG_SYS_GAME_CLEAR, MPFR_EventScript_PCTutorShow
	dynmultipush MPFR_Text_PCTutorDracoMeteor, 14
MPFR_EventScript_PCTutorShow::
	dynmultipush MPFR_Text_PCTutorCancel, 15
	dynmultistack 17, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 15, MPFR_EventScript_PCTutorBye
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, MPFR_EventScript_PCTutorBye
	copyvar VAR_0x8004, VAR_RESULT
	special MpfrPCTutorSelect
	goto_if_eq VAR_RESULT, TRUE, MPFR_EventScript_PCTutorChooseMon
	special MpfrPCTutorCanPay
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_PCTutorCantPay
	msgbox MPFR_Text_PCTutorPayFirst, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_PCTutorMenu
MPFR_EventScript_PCTutorChooseMon::
	msgbox MPFR_Text_PCTutorWhichMon
	call EventScript_ChooseMoveTutorMon
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_PCTutorMenu
	special MpfrPCTutorSelect
	goto_if_eq VAR_RESULT, TRUE, MPFR_EventScript_PCTutorBye
	special MpfrPCTutorPay
	msgbox MPFR_Text_PCTutorPaid
	goto MPFR_EventScript_PCTutorBye
	end

MPFR_EventScript_PCTutorCantPay::
	msgbox MPFR_Text_PCTutorCantPay
	goto MPFR_EventScript_PCTutorMenu
	end

MPFR_EventScript_PCTutorBye::
	msgbox MPFR_Text_PCTutorBye
	release
	end

MPFR_Text_PCTutorIntro::
	.string "I'm a MOVE TUTOR. I travel between\n"
	.string "POKéMON CENTERS teaching moves.\p"
	.string "The first time I teach a move, it\n"
	.string "costs 2 TINY MUSHROOMS or 1 BIG\l"
	.string "MUSHROOM.\p"
	.string "After that, I'll teach that move\n"
	.string "to any POKéMON for free!\p"
	.string "Earn more BADGES and I'll show\n"
	.string "you more moves.$"

MPFR_Text_PCTutorWhichMove::
	.string "Which move should I teach?$"

MPFR_Text_PCTutorPayFirst::
	.string "Teaching {STR_VAR_1} the first time\n"
	.string "costs 2 TINY MUSHROOMS or\l"
	.string "1 BIG MUSHROOM. All right?$"

MPFR_Text_PCTutorCantPay::
	.string "Teaching {STR_VAR_1} the first time\n"
	.string "costs 2 TINY MUSHROOMS or\l"
	.string "1 BIG MUSHROOM.\p"
	.string "You don't have enough MUSHROOMS.$"

MPFR_Text_PCTutorWhichMon::
	.string "Which POKéMON should learn\n"
	.string "{STR_VAR_1}?$"

MPFR_Text_PCTutorPaid::
	.string "I'll take {STR_VAR_2}.\p"
	.string "From now on, I'll teach {STR_VAR_1}\n"
	.string "for free!$"

MPFR_Text_PCTutorBye::
	.string "Come see me at any\n"
	.string "POKéMON CENTER!$"

MPFR_Text_PCTutorSeismicToss::
	.string "SEISMIC TOSS$"
MPFR_Text_PCTutorCounter::
	.string "COUNTER$"
MPFR_Text_PCTutorMimic::
	.string "MIMIC$"
MPFR_Text_PCTutorMetronome::
	.string "METRONOME$"
MPFR_Text_PCTutorDreamEater::
	.string "DREAM EATER$"
MPFR_Text_PCTutorHyperVoice::
	.string "HYPER VOICE$"
MPFR_Text_PCTutorHealBell::
	.string "HEAL BELL$"
MPFR_Text_PCTutorSuperpower::
	.string "SUPERPOWER$"
MPFR_Text_PCTutorIronTail::
	.string "IRON TAIL$"
MPFR_Text_PCTutorSoftBoiled::
	.string "SOFT-BOILED$"
MPFR_Text_PCTutorSuckerPunch::
	.string "SUCKER PUNCH$"
MPFR_Text_PCTutorAquaTail::
	.string "AQUA TAIL$"
MPFR_Text_PCTutorExplosion::
	.string "EXPLOSION$"
MPFR_Text_PCTutorDoubleEdge::
	.string "DOUBLE-EDGE$"
MPFR_Text_PCTutorDracoMeteor::
	.string "DRACO METEOR$"
MPFR_Text_PCTutorCancel::
	.string "CANCEL$"
