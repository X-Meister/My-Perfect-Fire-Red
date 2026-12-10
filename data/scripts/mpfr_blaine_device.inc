@ MPFR: Blaine's one-time prototype ability device (after TM38). See src/mpfr_blaine_device.c.
MPFR_EventScript_BlaineDevice::
	msgbox MPFR_Text_BlaineDeviceIntro
	msgbox MPFR_Text_BlaineDeviceAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_BlaineDeviceLater
MPFR_EventScript_BlaineDeviceChoose::
	msgbox MPFR_Text_BlaineDeviceWhich
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, MPFR_EventScript_BlaineDeviceLater
	special MpfrBlaineDeviceCheck
	goto_if_eq VAR_RESULT, 0, MPFR_EventScript_BlaineDeviceEgg
	goto_if_eq VAR_RESULT, 1, MPFR_EventScript_BlaineDeviceNoHidden
	goto_if_eq VAR_RESULT, 2, MPFR_EventScript_BlaineDeviceAlready
	msgbox MPFR_Text_BlaineDeviceConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_BlaineDeviceChoose
	special MpfrBlaineDeviceApply
	setflag FLAG_MPFR_BLAINE_DEVICE_USED
	playse SE_EXP_MAX
	waitse
	msgbox MPFR_Text_BlaineDeviceDone
	release
	end

MPFR_EventScript_BlaineDeviceEgg::
	msgbox MPFR_Text_BlaineDeviceEgg
	goto MPFR_EventScript_BlaineDeviceChoose

MPFR_EventScript_BlaineDeviceNoHidden::
	msgbox MPFR_Text_BlaineDeviceNoHidden
	goto MPFR_EventScript_BlaineDeviceChoose

MPFR_EventScript_BlaineDeviceAlready::
	msgbox MPFR_Text_BlaineDeviceAlready
	goto MPFR_EventScript_BlaineDeviceChoose

MPFR_EventScript_BlaineDeviceLater::
	msgbox MPFR_Text_BlaineDeviceLater
	release
	end

MPFR_Text_BlaineDeviceIntro::
	.string "Hah! Hold on, challenger!\p"
	.string "The researchers here on CINNABAR\n"
	.string "built a new device, and I've been\l"
	.string "testing it in my spare time.\p"
	.string "It draws out a POKéMON's hidden\n"
	.string "ability!\p"
	.string "But it's only a prototype.\n"
	.string "It has the power for ONE use.\p"
	.string "If you want my advice, use it on\n"
	.string "your starter, or whichever\l"
	.string "POKéMON is your ace!$"

MPFR_Text_BlaineDeviceAsk::
	.string "So? Will you test it out for me?$"

MPFR_Text_BlaineDeviceWhich::
	.string "Which POKéMON will it be?$"

MPFR_Text_BlaineDeviceEgg::
	.string "Hah! That's an EGG!\n"
	.string "Pick a POKéMON that has hatched!$"

MPFR_Text_BlaineDeviceNoHidden::
	.string "{STR_VAR_1} has no hidden ability\n"
	.string "to draw out. Pick another!$"

MPFR_Text_BlaineDeviceAlready::
	.string "{STR_VAR_1} already has its hidden\n"
	.string "ability, {STR_VAR_2}!\l"
	.string "Pick another!$"

MPFR_Text_BlaineDeviceConfirm::
	.string "{STR_VAR_1}'s hidden ability is\n"
	.string "{STR_VAR_2}.\p"
	.string "The device only works once.\n"
	.string "Use it on {STR_VAR_1}?$"

MPFR_Text_BlaineDeviceDone::
	.string "{STR_VAR_1}'s ability became\n"
	.string "{STR_VAR_2}!\p"
	.string "Hah! It works!\n"
	.string "And the device has burned out!\p"
	.string "The data will help the researchers\n"
	.string "build more of them someday.$"

MPFR_Text_BlaineDeviceLater::
	.string "Hah! Think it over!\n"
	.string "Come back when you've chosen.$"
