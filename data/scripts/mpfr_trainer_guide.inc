@ My Perfect Fire Red D70: Trainer Guide (the old Fame Checker). Logic in src/mpfr_trainer_guide.c.
@ Playtest note 45: people and trainers are Pokedex-style lists with a details panel on the right.
MPFR_EventScript_TrainerGuide::
	lockall
MPFR_EventScript_TrainerGuideTop::
	message MPFR_Text_TrainerGuideTop
	waitmessage
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, MPFR_Text_TrainerGuidePeople, MPFR_Text_TrainerGuideBeaten, MPFR_Text_TrainerGuideExit
	goto_if_eq VAR_RESULT, 0, MPFR_EventScript_TrainerGuidePeople
	goto_if_eq VAR_RESULT, 1, MPFR_EventScript_TrainerGuidePlaces
	goto MPFR_EventScript_TrainerGuideEnd

MPFR_EventScript_TrainerGuidePeople::
	special MpfrGuidePushPeople
	goto_if_eq VAR_RESULT, 0, MPFR_EventScript_TrainerGuideNoPeople
	closemessage
	dynmultistack 0, 1, FALSE, 8, FALSE, 0, DYN_MULTICHOICE_CB_MPFR_GUIDE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, MPFR_EventScript_TrainerGuideTop
	copyvar VAR_0x8004, VAR_RESULT
	special MpfrGuideShowPerson
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto MPFR_EventScript_TrainerGuidePeople

MPFR_EventScript_TrainerGuidePlaces::
	special MpfrGuidePushPlaces
	goto_if_eq VAR_RESULT, 0, MPFR_EventScript_TrainerGuideNoBeaten
	message MPFR_Text_TrainerGuideWhere
	waitmessage
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, MPFR_EventScript_TrainerGuideTop
	copyvar VAR_0x8006, VAR_RESULT
MPFR_EventScript_TrainerGuideTrainers::
	copyvar VAR_0x8004, VAR_0x8006
	special MpfrGuidePushTrainers
	goto_if_eq VAR_RESULT, 0, MPFR_EventScript_TrainerGuidePlaces
	closemessage
	dynmultistack 0, 1, FALSE, 8, FALSE, 0, DYN_MULTICHOICE_CB_MPFR_GUIDE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, MPFR_EventScript_TrainerGuidePlaces
	copyvar VAR_0x8004, VAR_RESULT
	special MpfrGuideShowTrainer
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto MPFR_EventScript_TrainerGuideTrainers

MPFR_EventScript_TrainerGuideNoPeople::
	msgbox MPFR_Text_TrainerGuideNoPeople, MSGBOX_DEFAULT
	goto MPFR_EventScript_TrainerGuideTop

MPFR_EventScript_TrainerGuideNoBeaten::
	msgbox MPFR_Text_TrainerGuideNoBeaten, MSGBOX_DEFAULT
	goto MPFR_EventScript_TrainerGuideTop

MPFR_EventScript_TrainerGuideEnd::
	closemessage
	releaseall
	end

MPFR_Text_TrainerGuideTop:
	.string "TRAINER GUIDE\n"
	.string "What would you like to look up?$"

MPFR_Text_TrainerGuidePeople:
	.string "LEADERS & RIVAL$"

MPFR_Text_TrainerGuideBeaten:
	.string "BEATEN TRAINERS$"

MPFR_Text_TrainerGuideExit:
	.string "EXIT$"

MPFR_Text_TrainerGuideWho:
	.string "Who do you want to look up?$"

MPFR_Text_TrainerGuideWhere:
	.string "Which place?$"

MPFR_Text_TrainerGuideWhich:
	.string "Which TRAINER?$"

MPFR_Text_TrainerGuideNoPeople:
	.string "You haven't met any GYM LEADERS,\n"
	.string "ELITE FOUR or your rival yet.$"

MPFR_Text_TrainerGuideNoBeaten:
	.string "You haven't beaten any TRAINERS\n"
	.string "yet.$"
