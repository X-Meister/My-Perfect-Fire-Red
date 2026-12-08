@ MPFR: TM51-TM100 item balls and gifts (TM doc, user-approved draft)
MPFR_EventScript_TM52Ball::
	finditem ITEM_TM52
	end

MPFR_EventScript_TM53Ball::
	finditem ITEM_TM53
	end

MPFR_EventScript_TM54Ball::
	finditem ITEM_TM54
	end

MPFR_EventScript_TM58Ball::
	finditem ITEM_TM58
	end

MPFR_EventScript_TM59Ball::
	finditem ITEM_TM59
	end

MPFR_EventScript_TM61Ball::
	finditem ITEM_TM61
	end

MPFR_EventScript_TM62Ball::
	finditem ITEM_TM62
	end

MPFR_EventScript_TM63Ball::
	finditem ITEM_TM63
	end

MPFR_EventScript_TM67Ball::
	finditem ITEM_TM67
	end

MPFR_EventScript_TM69Ball::
	finditem ITEM_TM69
	end

MPFR_EventScript_TM71Ball::
	finditem ITEM_TM71
	end

MPFR_EventScript_TM72Ball::
	finditem ITEM_TM72
	end

MPFR_EventScript_TM76Ball::
	finditem ITEM_TM76
	end

MPFR_EventScript_TM77Ball::
	finditem ITEM_TM77
	end

MPFR_EventScript_TM79Ball::
	finditem ITEM_TM79
	end

MPFR_EventScript_TM82Ball::
	finditem ITEM_TM82
	end

MPFR_EventScript_TM83Ball::
	finditem ITEM_TM83
	end

MPFR_EventScript_TM85Ball::
	finditem ITEM_TM85
	end

MPFR_EventScript_TM86Ball::
	finditem ITEM_TM86
	end

MPFR_EventScript_TM87Ball::
	finditem ITEM_TM87
	end

MPFR_EventScript_TM88Ball::
	finditem ITEM_TM88
	end

MPFR_EventScript_TM89Ball::
	finditem ITEM_TM89
	end

MPFR_EventScript_TM92Ball::
	finditem ITEM_TM92
	end

MPFR_EventScript_TM93Ball::
	finditem ITEM_TM93
	end

MPFR_EventScript_TM94Ball::
	finditem ITEM_TM94
	end

MPFR_EventScript_TM96Ball::
	finditem ITEM_TM96
	end

MPFR_EventScript_TM97Ball::
	finditem ITEM_TM97
	end

MPFR_EventScript_TM99Ball::
	finditem ITEM_TM99
	end

MPFR_EventScript_TM68Gift::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_TM68, MPFR_EventScript_TM68After
	goto_if_not_defeated TRAINER_BLACK_BELT_KOICHI, MPFR_EventScript_TM68NotYet
	msgbox MPFR_Text_TM68Give

	giveitem ITEM_TM68
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_TMGiftNoRoom
	setflag FLAG_MPFR_GOT_TM68
MPFR_EventScript_TM68After:
	msgbox MPFR_Text_TM68After
	release
	end

MPFR_EventScript_TM68NotYet:
	msgbox MPFR_Text_TM68NotYet
	release
	end

MPFR_EventScript_TM70Gift::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_TM70, MPFR_EventScript_TM70After
	goto_if_unset FLAG_BADGE04_GET, MPFR_EventScript_TM70NotYet
	msgbox MPFR_Text_TM70Give

	giveitem ITEM_TM70
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_TMGiftNoRoom
	setflag FLAG_MPFR_GOT_TM70
MPFR_EventScript_TM70After:
	msgbox MPFR_Text_TM70After
	release
	end

MPFR_EventScript_TM70NotYet:
	msgbox MPFR_Text_TM70NotYet
	release
	end

MPFR_EventScript_TM84Gift::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_TM84, MPFR_EventScript_TM84After
	goto_if_unset FLAG_BADGE05_GET, MPFR_EventScript_TM84NotYet
	msgbox MPFR_Text_TM84Give

	giveitem ITEM_TM84
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_TMGiftNoRoom
	setflag FLAG_MPFR_GOT_TM84
MPFR_EventScript_TM84After:
	msgbox MPFR_Text_TM84After
	release
	end

MPFR_EventScript_TM84NotYet:
	msgbox MPFR_Text_TM84NotYet
	release
	end

MPFR_EventScript_TM78Gift::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_TM78, MPFR_EventScript_TM78After
	goto_if_unset FLAG_BADGE06_GET, MPFR_EventScript_TM78NotYet
	msgbox MPFR_Text_TM78Give

	giveitem ITEM_TM78
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_TMGiftNoRoom
	setflag FLAG_MPFR_GOT_TM78
MPFR_EventScript_TM78After:
	msgbox MPFR_Text_TM78After
	release
	end

MPFR_EventScript_TM78NotYet:
	msgbox MPFR_Text_TM78NotYet
	release
	end

MPFR_EventScript_TM91Gift::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_TM91, MPFR_EventScript_TM91After
	goto_if_unset FLAG_BADGE08_GET, MPFR_EventScript_TM91NotYet
	msgbox MPFR_Text_TM91Give

	giveitem ITEM_TM91
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_TMGiftNoRoom
	setflag FLAG_MPFR_GOT_TM91
MPFR_EventScript_TM91After:
	msgbox MPFR_Text_TM91After
	release
	end

MPFR_EventScript_TM91NotYet:
	msgbox MPFR_Text_TM91NotYet
	release
	end

MPFR_EventScript_TMGiftNoRoom:
	release
	end

MPFR_Text_TM68Give:
	.string "You beat our master! Then you've\n"
	.string "earned our secret technique.$"

MPFR_Text_TM68After:
	.string "TM68 is DRAIN PUNCH. It heals\n"
	.string "you while it hits!$"

MPFR_Text_TM68NotYet:
	.string "Defeat our master first!\n"
	.string "Then we'll talk.$"

MPFR_Text_TM70Give:
	.string "You beat ERIKA! She asked me to\n"
	.string "give you this.$"

MPFR_Text_TM70After:
	.string "TM70 is ENERGY BALL. It's a\n"
	.string "wonderful GRASS move.$"

MPFR_Text_TM70NotYet:
	.string "Please challenge ERIKA first!$"

MPFR_Text_TM84Give:
	.string "Heh, you beat KOGA! Take this,\n"
	.string "ninja to ninja.$"

MPFR_Text_TM84After:
	.string "TM84 is TOXIC SPIKES. Foes get\n"
	.string "poisoned just by switching in!$"

MPFR_Text_TM84NotYet:
	.string "Beat KOGA first. Heh heh…$"

MPFR_Text_TM78Give:
	.string "SABRINA foresaw you would win.\n"
	.string "She wanted you to have this.$"

MPFR_Text_TM78After:
	.string "TM78 is PSYSHOCK. A psychic\n"
	.string "wave that hits like a punch!$"

MPFR_Text_TM78NotYet:
	.string "SABRINA is waiting. Beat her\n"
	.string "first.$"

MPFR_Text_TM91Give:
	.string "You beat the boss… He left\n"
	.string "this for whoever did.$"

MPFR_Text_TM91After:
	.string "TM91 is EARTH POWER. It makes\n"
	.string "the ground erupt!$"

MPFR_Text_TM91NotYet:
	.string "Our boss hasn't lost yet.\n"
	.string "Beat him first.$"


@ TM100: one-time bonus from the Trainer Tower owner after your first full clear
MPFR_EventScript_TowerTM100::
	goto_if_set FLAG_MPFR_GOT_TM100, MPFR_EventScript_TowerTM100End
	msgbox MPFR_Text_TowerTM100
	giveitem ITEM_TM100
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_TowerTM100End
	setflag FLAG_MPFR_GOT_TM100
	msgbox MPFR_Text_TowerTM100After
MPFR_EventScript_TowerTM100End:
	return

MPFR_Text_TowerTM100:
	.string "And for clearing your first round,\n"
	.string "a little something extra!$"

MPFR_Text_TowerTM100After:
	.string "TM100 is CLOSE COMBAT. Hit with\n"
	.string "everything you've got!$"

@ Postgame aide (Trainer Tower lobby): after beating Prof. Rowan, gives the Infinite Repel
@ and hands out Exp. Candies for free (user design).
MPFR_EventScript_PostgameAide::
	lock
	faceplayer
	goto_if_not_defeated TRAINER_PROF_ROWAN_FINAL_BOSS, MPFR_EventScript_PostgameAideNotYet
	goto_if_set FLAG_MPFR_GOT_INF_REPEL, MPFR_EventScript_PostgameAideCandies
	msgbox MPFR_Text_PostgameAideGive
	giveitem ITEM_INFINITE_REPEL
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_PostgameAideEnd
	setflag FLAG_MPFR_GOT_INF_REPEL
	msgbox MPFR_Text_InfRepelExplain
MPFR_EventScript_PostgameAideCandies:
	msgbox MPFR_Text_PostgameAideCandies
	waitmessage
	pokemart MPFR_PostgameCandies
	msgbox MPFR_Text_PostgameAideBye
MPFR_EventScript_PostgameAideEnd:
	release
	end

MPFR_EventScript_PostgameAideNotYet:
	msgbox MPFR_Text_PostgameAideNotYet
	release
	end

	.align 2
MPFR_PostgameCandies:
	.2byte ITEM_EXP_CANDY_XS
	.2byte ITEM_EXP_CANDY_S
	.2byte ITEM_EXP_CANDY_M
	.2byte ITEM_EXP_CANDY_L
	.2byte ITEM_EXP_CANDY_XL
	.2byte ITEM_NONE

MPFR_Text_PostgameAideGive:
	.string "You beat PROF. ROWAN?!\n"
	.string "Then there's nothing left to prove.\p"
	.string "PROF. OAK asked me to support you\n"
	.string "here. Take this!$"

MPFR_Text_InfRepelExplain:
	.string "The INFINITE REPEL never runs out.\p"
	.string "Turn it on in your BAG, or register\n"
	.string "it to SELECT, to keep weaker wild\l"
	.string "POKéMON away.$"

MPFR_Text_PostgameAideCandies:
	.string "Training a team for the TOWER?\n"
	.string "Take as many EXP. CANDIES as you\l"
	.string "need. They're free!$"

MPFR_Text_PostgameAideBye:
	.string "Good luck at the top!$"

MPFR_Text_PostgameAideNotYet:
	.string "I'm one of PROF. OAK's AIDES.\p"
	.string "I'm here to support the greatest\n"
	.string "TRAINERS. Come back once you've\l"
	.string "proven yourself against everyone.$"

@ Battle Tower (replaces Trainer Tower): challenges open after beating Prof. Rowan.
MPFR_EventScript_TowerSinglesGate::
	goto_if_not_defeated TRAINER_PROF_ROWAN_FINAL_BOSS, MPFR_EventScript_TowerClosed
	goto BattleFrontier_BattleTowerLobby_EventScript_SinglesAttendant

MPFR_EventScript_TowerDoublesGate::
	goto_if_not_defeated TRAINER_PROF_ROWAN_FINAL_BOSS, MPFR_EventScript_TowerClosed
	goto BattleFrontier_BattleTowerLobby_EventScript_DoublesAttendant

MPFR_EventScript_TowerClosed::
	msgbox MPFR_Text_TowerClosed, MSGBOX_NPC
	end

MPFR_Text_TowerClosed:
	.string "Welcome to the BATTLE TOWER.\p"
	.string "Challenges open to TRAINERS who\n"
	.string "have defeated PROF. ROWAN.\p"
	.string "We look forward to your return!$"

@ Battle Tower Normal/Super tiers
MPFR_EventScript_TowerAskSuper::
	callnative MpfrTowerOfferSuper
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_TowerAskSuperEnd
	msgbox MPFR_Text_TowerAskSuper, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_TowerAskSuperEnd
	callnative MpfrTowerStartSuper
	msgbox MPFR_Text_TowerSuperStart, MSGBOX_DEFAULT
MPFR_EventScript_TowerAskSuperEnd::
	return

MPFR_EventScript_TowerSuperUnlock::
	callnative MpfrTowerCheckSuperUnlock
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_TowerAskSuperEnd
	msgbox MPFR_Text_TowerSuperUnlocked, MSGBOX_DEFAULT
	return

MPFR_Text_TowerAskSuper:
	.string "You have cleared the NORMAL tier\n"
	.string "of this mode.\p"
	.string "Would you like to begin in the\n"
	.string "SUPER tier, from battle No. 22?$"

MPFR_Text_TowerSuperStart:
	.string "Understood! Your challenge begins\n"
	.string "in the SUPER tier.$"

MPFR_Text_TowerSuperUnlocked:
	.string "Congratulations! You have cleared\n"
	.string "the NORMAL tier of this mode.\p"
	.string "From now on, you may start a\n"
	.string "challenge in the SUPER tier, where\l"
	.string "the toughest TRAINERS await.$"

@ Battle Tower Multis (phase 5): pick one of 12 partners. VAR_TEMP_9 = partner index, VAR_RESULT = FALSE if cancelled.
MPFR_EventScript_TowerPickPartner::
	msgbox MPFR_Text_TowerWhichPartner, MSGBOX_DEFAULT
MPFR_EventScript_TowerPickPartnerMenu::
	message MPFR_Text_TowerWhichPartner2
	waitmessage
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, MPFR_Text_TowerPartner0, MPFR_Text_TowerPartner1, MPFR_Text_TowerPartner2, MPFR_Text_TowerPartner3, MPFR_Text_TowerPartner4, MPFR_Text_TowerPartner5, MPFR_Text_TowerPartner6, MPFR_Text_TowerPartner7, MPFR_Text_TowerPartner8, MPFR_Text_TowerPartner9, MPFR_Text_TowerPartner10, MPFR_Text_TowerPartner11
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, MPFR_EventScript_TowerPickPartnerCancel
	copyvar VAR_TEMP_9, VAR_RESULT
	copyvar VAR_0x8004, VAR_RESULT
	callnative MpfrTowerBufferPartner
	msgbox MPFR_Text_TowerTeamUpWith, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, MPFR_EventScript_TowerPickPartnerMenu
	setvar VAR_RESULT, TRUE
	return

MPFR_EventScript_TowerPickPartnerCancel::
	setvar VAR_RESULT, FALSE
	return

MPFR_Text_TowerWhichPartner:
	.string "Your partner will be one of our\n"
	.string "guest TRAINERS. Each brings two\l"
	.string "POKéMON to fight alongside yours.$"

MPFR_Text_TowerWhichPartner2:
	.string "Who would you like to team up with?$"

MPFR_Text_TowerTeamUpWith:
	.string "{STR_VAR_1} will bring {STR_VAR_2}\n"
	.string "and {STR_VAR_3}.\p"
	.string "Team up with {STR_VAR_1}?$"

MPFR_Text_TowerPartner0:
	.string "OAK$"

MPFR_Text_TowerPartner1:
	.string "ELM$"

MPFR_Text_TowerPartner2:
	.string "BIRCH$"

MPFR_Text_TowerPartner3:
	.string "JESSIE$"

MPFR_Text_TowerPartner4:
	.string "JAMES$"

MPFR_Text_TowerPartner5:
	.string "BROCK$"

MPFR_Text_TowerPartner6:
	.string "MISTY$"

MPFR_Text_TowerPartner7:
	.string "LT. SURGE$"

MPFR_Text_TowerPartner8:
	.string "ERIKA$"

MPFR_Text_TowerPartner9:
	.string "KOGA$"

MPFR_Text_TowerPartner10:
	.string "SABRINA$"

MPFR_Text_TowerPartner11:
	.string "BLAINE$"
