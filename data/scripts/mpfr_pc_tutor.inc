@ My Perfect Fire Red (playtest Draft 2, item 17; note 54): move tutor next to the nurse in every
@ Pokemon Center. Moves unlock by badge count (locked ones stay hidden). The first lesson of a
@ move costs money by badge tier, then that move is free for any Pokemon.
@ Screen and list: src/mpfr_tutor_menu.c (one tutor screen shared with the 2F tutors).
MPFR_EventScript_PCTutor::
	lock
	faceplayer
	msgbox MPFR_Text_PCTutorIntro, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, MPFR_EventScript_PCTutorBye
	setvar VAR_0x8005, MPFR_TUTOR_PC
	special MpfrTutorHasMoves @ sets the tutor kind so the box screen filters by its list
	getpartysize
	goto_if_eq VAR_RESULT, 0, MPFR_EventScript_PCTutorBye
	msgbox MPFR_Text_PCTutorWhichMon
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, MPFR_EventScript_PCTutorBye
	setvar VAR_0x8005, MPFR_TUTOR_PC
	special MpfrTutorHasMoves
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_PCTutorNothing
	special MpfrTutorMenuOpen
	waitstate
	special MpfrTutorMenuClose
	goto MPFR_EventScript_PCTutorBye
	end

MPFR_EventScript_PCTutorNothing::
	special MpfrTutorMenuClose
	msgbox MPFR_Text_PCTutorNothing
	release
	end

MPFR_EventScript_PCTutorBye::
	special MpfrTutorMenuClose
	msgbox MPFR_Text_PCTutorBye
	release
	end

MPFR_Text_PCTutorIntro::
	.string "I'm a MOVE TUTOR. I travel between\n"
	.string "POKéMON CENTERS teaching moves.\p"
	.string "The first time I teach a move, it\n"
	.string "costs a small fee. After that, I'll\l"
	.string "teach that move to any POKéMON\l"
	.string "for free!\p"
	.string "Earn more BADGES and I'll show\n"
	.string "you more moves.\p"
	.string "Shall I teach a move?$"

MPFR_Text_PCTutorWhichMon::
	.string "Which POKéMON should learn\n"
	.string "a move?$"

MPFR_Text_PCTutorNothing::
	.string "There's nothing I can teach\n"
	.string "that POKéMON right now.$"

MPFR_Text_PCTutorBye::
	.string "Come see me at any\n"
	.string "POKéMON CENTER!$"
