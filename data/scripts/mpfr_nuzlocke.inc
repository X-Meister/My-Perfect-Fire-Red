@ My Perfect Fire Red note 58: HARD mode (Nuzlocke) after-battle script, started from the overworld
@ once the player regains control (src/mpfr_nuzlocke.c MpfrNuzlockeStartPendingScript).
MPFR_EventScript_NuzlockeAfterBattle::
	lockall
	specialvar VAR_RESULT, MpfrNuzlockePendingKind
	goto_if_eq VAR_RESULT, 1, MPFR_EventScript_NuzlockeFallen
	goto_if_eq VAR_RESULT, 2, MPFR_EventScript_NuzlockeRunOver
	goto MPFR_EventScript_NuzlockeSave

MPFR_EventScript_NuzlockeFallen::
	special MpfrNuzlockeBufferFallen
	special ShowFieldMessageStringVar4
	waitmessage
	waitbuttonpress
	closemessage
	goto MPFR_EventScript_NuzlockeSave

MPFR_EventScript_NuzlockeRunOver::
	msgbox MPFR_Text_NuzlockeRunOver, MSGBOX_DEFAULT
	goto MPFR_EventScript_NuzlockeSave

MPFR_EventScript_NuzlockeSave::
	special MpfrNuzlockeAutosave
	releaseall
	end

MPFR_Text_NuzlockeRunOver::
	.string "All of your POKéMON fell…\p"
	.string "Your NUZLOCKE run is over.\p"
	.string "From here on, the game continues\n"
	.string "under NORMAL rules.$"
