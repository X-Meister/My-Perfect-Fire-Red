@ My Perfect Fire Red: story beats from the user's outline (tremors, Paradox notes, beast signals)

@ Tremors escalate through the game: small (Oak's Lab), medium (Mega Ring, Rocket Hideout),
@ strong (Silph Co.), and the biggest at the Vermilion Paradox scene (MPFR_EventScript_PortQuake).
MPFR_EventScript_TremorSmall::
	setvar VAR_0x8004, 0  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	return

MPFR_EventScript_TremorMedium::
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

MPFR_EventScript_TremorStrong::
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 4
	setvar VAR_0x8006, 18
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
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
