@ My Perfect Fire Red: postgame static legendaries / Paradox Pokemon (table in src/mpfr_statics.c)
MPFR_EventScript_StaticMon::
	lock
	faceplayer
	special MpfrSetupStaticBattle
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_StaticMonEnd
	waitse
	playmoncry VAR_0x8004, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MPFR_EventScript_StaticMonGone
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MPFR_EventScript_StaticMonGone
MPFR_EventScript_StaticMonEnd:
	release
	end

MPFR_EventScript_StaticMonGone:
	special MpfrMarkStaticDone
	goto EventScript_RemoveStaticMon
	end
