@ My Perfect Fire Red: story beats from the user's outline (tremors, Paradox notes, beast signals)

@ Tremors escalate through the game like Magnitude 1-10 (playtest session 3):
@ Oak's Lab 1, each gym leader after their win (Brock 2 ... Blaine 8, Giovanni 9),
@ first Champion win 9, the Vermilion Paradox scene 10 (MPFR_EventScript_PortQuake).
@ Story tremors (Mega Ring aide, Rocket Hideout, Silph Co.) match the last gym beaten.
@ VAR_0x8008 = magnitude, 0 = by badges (badges + 1, max 9).
MPFR_EventScript_Tremor::
	special MpfrSetTremorMagnitude
	special ShakeCamera
	waitstate
	return

MPFR_EventScript_TremorSmall::
	setvar VAR_0x8008, 1
	goto MPFR_EventScript_Tremor

MPFR_EventScript_TremorMedium::
MPFR_EventScript_TremorStrong::
	setvar VAR_0x8008, 0
	goto MPFR_EventScript_Tremor

@ After a gym leader's TM speech, first win only: VAR_0x8008 = magnitude, VAR_0x8009 unused
MPFR_EventScript_GymTremor::
	closemessage
	call MPFR_EventScript_Tremor
	return

@ Shown after catching a Paradox static (text prepared by MpfrPostStaticScene)
MPFR_EventScript_ParadoxNote::
	msgbox gStringVar4
	return

@ Started from the step hook (MpfrTryBeastSignalScript), text in gStringVar4
MPFR_EventScript_BeastSignal::
	lockall
	playse SE_DING_DONG
	waitse
	msgbox gStringVar4
	releaseall
	end
