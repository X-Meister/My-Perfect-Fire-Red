@ MPFR: Jessie & James story (spec: firered-hack/story/jessie-james-story-user.txt).
@ Story battles are two-trainer doubles; each pair hides once Jessie's trainer flag is set (FLAG_MPFR_JJ_* in flags_frlg.h).

MPFR_EventScript_JJMtMoon::
	lock
	msgbox MPFR_Text_JJMtMoonIntro
	msgbox MPFR_Text_JJStoryMotto
	closemessage
	trainerbattle_two_trainers TRAINER_ROCKET_JESSIE_MT_MOON, MPFR_Text_JJMtMoonJessieDefeat, TRAINER_ROCKET_JAMES_MT_MOON, MPFR_Text_JJMtMoonJamesDefeat
	msgbox MPFR_Text_JJMtMoonPost
	setvar VAR_0x8004, LOCALID_MPFR_JESSIE_MTMOON
	setvar VAR_0x8005, LOCALID_MPFR_JAMES_MTMOON
	setvar VAR_0x8006, LOCALID_MPFR_MEOWTH_MTMOON
	call MPFR_EventScript_JJLeaveWithMeowth
	release
	end

MPFR_EventScript_JJHideout::
	lock
	msgbox MPFR_Text_JJHideoutIntro
	msgbox MPFR_Text_JJStoryMotto
	closemessage
	trainerbattle_two_trainers TRAINER_ROCKET_JESSIE_HIDEOUT, MPFR_Text_JJHideoutJessieDefeat, TRAINER_ROCKET_JAMES_HIDEOUT, MPFR_Text_JJHideoutJamesDefeat
	msgbox MPFR_Text_JJHideoutPost
	setvar VAR_0x8004, LOCALID_MPFR_JESSIE_HIDEOUT
	setvar VAR_0x8005, LOCALID_MPFR_JAMES_HIDEOUT
	call MPFR_EventScript_JJLeave
	release
	end

MPFR_EventScript_JJTower::
	lock
	msgbox MPFR_Text_JJTowerIntro
	msgbox MPFR_Text_JJStoryMotto
	closemessage
	trainerbattle_two_trainers TRAINER_ROCKET_JESSIE_TOWER, MPFR_Text_JJTowerJessieDefeat, TRAINER_ROCKET_JAMES_TOWER, MPFR_Text_JJTowerJamesDefeat
	msgbox MPFR_Text_JJTowerPost
	setvar VAR_0x8004, LOCALID_MPFR_JESSIE_TOWER
	setvar VAR_0x8005, LOCALID_MPFR_JAMES_TOWER
	call MPFR_EventScript_JJLeave
	release
	end

MPFR_EventScript_JJSilph::
	lock
	msgbox MPFR_Text_JJSilphIntro
	msgbox MPFR_Text_JJStoryMotto
	closemessage
	trainerbattle_two_trainers TRAINER_ROCKET_JESSIE_SILPH, MPFR_Text_JJSilphJessieDefeat, TRAINER_ROCKET_JAMES_SILPH, MPFR_Text_JJSilphJamesDefeat
	msgbox MPFR_Text_JJSilphPost
	setvar VAR_0x8004, LOCALID_MPFR_JESSIE_SILPH
	setvar VAR_0x8005, LOCALID_MPFR_JAMES_SILPH
	call MPFR_EventScript_JJLeave
	release
	end

@ D69: Mt. Moon Meowth is its own overworld object (VAR_0x8006)
MPFR_EventScript_JJLeaveWithMeowth::
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_0x8004
	removeobject VAR_0x8005
	removeobject VAR_0x8006
	fadescreen FADE_FROM_BLACK
	return

@ VAR_0x8004 / VAR_0x8005 = local ids of Jessie / James
MPFR_EventScript_JJLeave::
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_0x8004
	removeobject VAR_0x8005
	fadescreen FADE_FROM_BLACK
	return
@ Viridian City, after Giovanni leaves the Gym (VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR: 1 open, 3 scene pending, 2 scene done)
MPFR_EventScript_JJViridianScene::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MPFR_Text_JJViridian1
	applymovement LOCALID_MPFR_JESSIE_VIRIDIAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MPFR_Text_JJViridian2
	closemessage
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR, 2
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_JESSIE_VIRIDIAN
	removeobject LOCALID_MPFR_JAMES_VIRIDIAN
	removeobject LOCALID_MPFR_MEOWTH_VIRIDIAN
	fadescreen FADE_FROM_BLACK
	releaseall
	end

MPFR_Text_JJStoryMotto::
	.string "JESSIE: Prepare for trouble!\n"
	.string "JAMES: Make it double!\p"
	.string "MEOWTH: TEAM ROCKET, ready\n"
	.string "to fight!$"

@ ---- Mt. Moon: they want the BOSS's approval ----
MPFR_Text_JJMtMoonIntro::
	.string "JESSIE: Hold it right there, twerp!\n"
	.string "That FOSSIL belongs to TEAM ROCKET!\p"
	.string "JAMES: Bring the BOSS a FOSSIL, and\n"
	.string "he'll finally notice us!\p"
	.string "MEOWTH: Focus, you two!\n"
	.string "The kid's gettin' away!$"

MPFR_Text_JJMtMoonJessieDefeat::
	.string "JESSIE: No! Not in front of\n"
	.string "the twerp!$"

MPFR_Text_JJMtMoonJamesDefeat::
	.string "JAMES: We're blasting off again!$"

MPFR_Text_JJMtMoonPost::
	.string "JESSIE: Another failure…\n"
	.string "How will the BOSS ever recognize\l"
	.string "us now?\p"
	.string "JAMES: Perhaps if we stopped losing\n"
	.string "to children…\p"
	.string "JESSIE: Next time! One great scheme\n"
	.string "is all it takes!\p"
	.string "MEOWTH: Ya said that last time.$"

@ ---- Rocket Hideout: they start learning ----
MPFR_Text_JJHideoutIntro::
	.string "JESSIE: You again?! The BOSS is\n"
	.string "right behind us!\p"
	.string "Dramatic entrances weren't enough,\n"
	.string "so this time we TRAINED!\p"
	.string "MEOWTH: And I drew up a real\n"
	.string "game plan!$"

MPFR_Text_JJHideoutJessieDefeat::
	.string "JESSIE: We covered for each other…\n"
	.string "and still lost?!$"

MPFR_Text_JJHideoutJamesDefeat::
	.string "JAMES: That was closer than usual,\n"
	.string "wasn't it?$"

MPFR_Text_JJHideoutPost::
	.string "JAMES: Progress, Jessie! Our POKéMON\n"
	.string "actually worked together!\p"
	.string "JESSIE: Progress doesn't impress\n"
	.string "the BOSS. Winning does.\p"
	.string "MEOWTH: Go on, twerp. The BOSS'll\n"
	.string "flatten ya himself!$"

@ ---- Pokemon Tower: the first crack ----
MPFR_Text_JJTowerIntro::
	.string "JAMES: Bullying an old man in a\n"
	.string "graveyard… Jessie, is this really\l"
	.string "what TEAM ROCKET does?\p"
	.string "JESSIE: We're TEAM ROCKET, James.\n"
	.string "We're supposed to be the bad guys.\p"
	.string "That's simply what we do.\n"
	.string "…And YOU, twerp, are in the way!$"

MPFR_Text_JJTowerJessieDefeat::
	.string "JESSIE: Not again!$"

MPFR_Text_JJTowerJamesDefeat::
	.string "JAMES: …Maybe we deserved that one.$"

MPFR_Text_JJTowerPost::
	.string "JAMES: That poor MAROWAK…\n"
	.string "The grunts called it just a job.\p"
	.string "JESSIE: Stop thinking so hard.\n"
	.string "The BOSS wants us in SAFFRON.\p"
	.string "MEOWTH: SILPH CO.'s next.\n"
	.string "Let's scram!$"

@ ---- Silph Co.: the turning point ----
MPFR_Text_JJSilphIntro::
	.string "JESSIE: Not one more step, twerp!\n"
	.string "We've trained harder than ever!\p"
	.string "JAMES: The BOSS is right through\n"
	.string "there. Today he'll see what we\l"
	.string "can really do!$"

MPFR_Text_JJSilphJessieDefeat::
	.string "JESSIE: …$"

MPFR_Text_JJSilphJamesDefeat::
	.string "JAMES: We were so close…$"

MPFR_Text_JJSilphPost::
	.string "JAMES: Jessie… has the BOSS even\n"
	.string "noticed how much stronger we've\l"
	.string "become?\p"
	.string "JESSIE: …\p"
	.string "MEOWTH: Jess?\p"
	.string "JESSIE: …Let's go.$"

@ ---- Viridian City: Team Rocket collapses, the empty Gym ----
MPFR_Text_JJViridian1::
	.string "JESSIE: So it's true… The BOSS was\n"
	.string "the VIRIDIAN GYM LEADER all along.\p"
	.string "JAMES: And now he's gone.\n"
	.string "TEAM ROCKET is finished.\p"
	.string "JESSIE: Then we're free! We can do\n"
	.string "whatever we want!\p"
	.string "JAMES: Wonderful! …So what do we\n"
	.string "want to do?\p"
	.string "JESSIE: …\p"
	.string "MEOWTH: None of us ever planned\n"
	.string "that far ahead, huh?$"

MPFR_Text_JJViridian2::
	.string "JESSIE: The BOSS had a whole GYM.\n"
	.string "Respect. Status. A reputation.\p"
	.string "He never needed anyone's approval…\p"
	.string "JAMES: Oh no. I know that look.\p"
	.string "JESSIE: We'll take his place!\n"
	.string "We'll be the new VIRIDIAN GYM\l"
	.string "LEADERS!\p"
	.string "JAMES: Jessie, that is NOT how GYM\n"
	.string "succession works!\p"
	.string "MEOWTH: Who cares? Free GYM, free\n"
	.string "headquarters! It's brilliant!\p"
	.string "JESSIE: Then it's settled.\n"
	.string "Move in, boys!$"

@ ================= Viridian Gym side story (postgame) =================
@ VAR_MPFR_JJ_GYM_STAGE: 0 none, 1 first version, 2 rebuilding, 3 rebuilt, 4 recognized (rematch)
@ VAR_MPFR_JJ_GYM_BEATEN: bitmask of the 8 gym trainers beaten this stage (special MpfrJJGymMarkBeaten)
@ Gym trainer parties/AI are swapped in C (src/mpfr_jj_gym.c).

MPFR_EventScript_JJGymOnTransition::
	setflag FLAG_TEMP_5
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	call_if_eq VAR_MPFR_JJ_GYM_STAGE, 0, MPFR_EventScript_JJGymIntroPending
	call_if_eq VAR_MPFR_JJ_GYM_STAGE, 2, MPFR_EventScript_JJGymRebuiltPending
	return

MPFR_EventScript_JJGymIntroPending::
	clearflag FLAG_TEMP_5
	setvar VAR_TEMP_1, 1
	return

MPFR_EventScript_JJGymRebuiltPending::
	setvar VAR_MPFR_JJ_GYM_STAGE, 3
	setvar VAR_MPFR_JJ_GYM_BEATEN, 0
	setvar VAR_TEMP_1, 2
	return

MPFR_EventScript_JJGymIntroScene::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_MPFR_LEAGUE_OFFICIAL, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox MPFR_Text_JJGymIntro
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_LEAGUE_OFFICIAL
	setflag FLAG_TEMP_5
	fadescreen FADE_FROM_BLACK
	setvar VAR_MPFR_JJ_GYM_STAGE, 1
	setvar VAR_MPFR_JJ_GYM_BEATEN, 0
	releaseall
	end

MPFR_EventScript_JJGymRebuiltScene::
	lockall
	setvar VAR_TEMP_1, 0
	msgbox MPFR_Text_JJGymRebuilt
	releaseall
	end

@ ---- gym trainers (talk to battle, repeatable) ----
MPFR_EventScript_JJGymTakashi::
	call MPFR_EventScript_JJGymTrainerIntro
	trainerbattle_no_intro TRAINER_BLACK_BELT_TAKASHI, MPFR_Text_JJGymTrainerDefeat
	setvar VAR_0x8004, 0
	goto MPFR_EventScript_JJGymTrainerAfter

MPFR_EventScript_JJGymYuji::
	call MPFR_EventScript_JJGymTrainerIntro
	trainerbattle_no_intro TRAINER_COOLTRAINER_YUJI, MPFR_Text_JJGymTrainerDefeat
	setvar VAR_0x8004, 1
	goto MPFR_EventScript_JJGymTrainerAfter

MPFR_EventScript_JJGymAtsushi::
	call MPFR_EventScript_JJGymTrainerIntro
	trainerbattle_no_intro TRAINER_BLACK_BELT_ATSUSHI, MPFR_Text_JJGymTrainerDefeat
	setvar VAR_0x8004, 2
	goto MPFR_EventScript_JJGymTrainerAfter

MPFR_EventScript_JJGymJason::
	lock
	faceplayer
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_JJGymNeedTwo
	release
	call MPFR_EventScript_JJGymTrainerIntro
	trainerbattle_no_intro TRAINER_TAMER_JASON, MPFR_Text_JJGymTrainerDefeat
	setvar VAR_0x8004, 3
	goto MPFR_EventScript_JJGymTrainerAfter

MPFR_EventScript_JJGymCole::
	call MPFR_EventScript_JJGymTrainerIntro
	trainerbattle_no_intro TRAINER_TAMER_COLE, MPFR_Text_JJGymTrainerDefeat
	setvar VAR_0x8004, 4
	goto MPFR_EventScript_JJGymTrainerAfter

MPFR_EventScript_JJGymKiyo::
	call MPFR_EventScript_JJGymTrainerIntro
	trainerbattle_no_intro TRAINER_BLACK_BELT_KIYO, MPFR_Text_JJGymTrainerDefeat
	setvar VAR_0x8004, 5
	goto MPFR_EventScript_JJGymTrainerAfter

MPFR_EventScript_JJGymSamuel::
	call MPFR_EventScript_JJGymTrainerIntro
	trainerbattle_no_intro TRAINER_COOLTRAINER_SAMUEL, MPFR_Text_JJGymTrainerDefeat
	setvar VAR_0x8004, 6
	goto MPFR_EventScript_JJGymTrainerAfter

MPFR_EventScript_JJGymWarren::
	call MPFR_EventScript_JJGymTrainerIntro
	trainerbattle_no_intro TRAINER_COOLTRAINER_WARREN, MPFR_Text_JJGymTrainerDefeat
	setvar VAR_0x8004, 7
	goto MPFR_EventScript_JJGymTrainerAfter

MPFR_EventScript_JJGymTrainerIntro::
	lock
	faceplayer
	call_if_lt VAR_MPFR_JJ_GYM_STAGE, 3, MPFR_EventScript_JJGymTrainerIntroV1
	call_if_ge VAR_MPFR_JJ_GYM_STAGE, 3, MPFR_EventScript_JJGymTrainerIntroV2
	closemessage
	return

MPFR_EventScript_JJGymTrainerIntroV1::
	msgbox MPFR_Text_JJGymTrainerIntroV1
	return

MPFR_EventScript_JJGymTrainerIntroV2::
	msgbox MPFR_Text_JJGymTrainerIntroV2
	return

MPFR_EventScript_JJGymTrainerAfter::
	special MpfrJJGymMarkBeaten
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_JJGymTrainerAfterEnd
	goto_if_eq VAR_MPFR_JJ_GYM_STAGE, 4, MPFR_EventScript_JJGymTrainerAfterEnd
	msgbox MPFR_Text_JJGymAllBeaten
MPFR_EventScript_JJGymTrainerAfterEnd::
	release
	end

MPFR_EventScript_JJGymNeedTwo::
	msgbox MPFR_Text_JJNeedTwo
	release
	end

@ ---- Jessie & James before recognition ----
MPFR_EventScript_JJGymTalk::
	lock
	faceplayer
	goto_if_eq VAR_MPFR_JJ_GYM_STAGE, 2, MPFR_EventScript_JJGymTalkRebuilding
	special MpfrJJGymAllBeaten
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_JJGymTalkTestFirst
	goto_if_eq VAR_MPFR_JJ_GYM_STAGE, 3, MPFR_EventScript_JJGymInspection
	@ stage 1, first version tested
	msgbox MPFR_Text_JJGymRealization
	setvar VAR_MPFR_JJ_GYM_STAGE, 2
	setvar VAR_MPFR_JJ_GYM_BEATEN, 0
	release
	end

MPFR_EventScript_JJGymTalkRebuilding::
	msgbox MPFR_Text_JJGymRebuilding
	release
	end

MPFR_EventScript_JJGymTalkTestFirst::
	call_if_eq VAR_MPFR_JJ_GYM_STAGE, 1, MPFR_EventScript_JJGymTalkTestV1
	call_if_eq VAR_MPFR_JJ_GYM_STAGE, 3, MPFR_EventScript_JJGymTalkTestV2
	release
	end

MPFR_EventScript_JJGymTalkTestV1::
	msgbox MPFR_Text_JJGymTestV1
	return

MPFR_EventScript_JJGymTalkTestV2::
	msgbox MPFR_Text_JJGymTestV2
	return

MPFR_EventScript_JJGymInspection::
	msgbox MPFR_Text_JJGymInspectionIntro
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_JJGymNeedTwo
	msgbox MPFR_Text_JJStoryMotto
	closemessage
	trainerbattle_two_trainers TRAINER_ROCKET_JESSIE_INSPECTION, MPFR_Text_JJInspectionJessieDefeat, TRAINER_ROCKET_JAMES_INSPECTION, MPFR_Text_JJInspectionJamesDefeat
	msgbox MPFR_Text_JJGymAfterInspection
	closemessage
	setobjectxyperm LOCALID_MPFR_LEAGUE_OFFICIAL, 2, 4
	clearflag FLAG_TEMP_5
	addobject LOCALID_MPFR_LEAGUE_OFFICIAL
	applymovement LOCALID_MPFR_LEAGUE_OFFICIAL, Common_Movement_FaceUp
	waitmovement 0
	msgbox MPFR_Text_JJGymRecognition
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_LEAGUE_OFFICIAL
	setflag FLAG_TEMP_5
	fadescreen FADE_FROM_BLACK
	setvar VAR_MPFR_JJ_GYM_STAGE, 4
	msgbox MPFR_Text_JJGymAfterRecognition
	release
	end

@ ---- texts ----
MPFR_Text_JJGymIntro::
	.string "LEAGUE OFFICIAL: Ah, the CHAMPION!\n"
	.string "Perfect timing.\p"
	.string "Two former TEAM ROCKET members moved\n"
	.string "in and call themselves the new\l"
	.string "VIRIDIAN GYM LEADERS.\p"
	.string "The POKéMON LEAGUE does not recognize\n"
	.string "them. Taking a building doesn't\l"
	.string "make anyone a GYM LEADER.\p"
	.string "A GYM must give challengers a real\n"
	.string "test. If they can prove that,\l"
	.string "the LEAGUE will reconsider.\p"
	.string "Would you test their GYM for us?\n"
	.string "Battle their trainers, then talk to\l"
	.string "the two of them in the back.$"

MPFR_Text_JJGymRebuilt::
	.string "JESSIE: You're back, CHAMPION!\n"
	.string "Behold our NEW VIRIDIAN GYM!\p"
	.string "JAMES: We retrained every trainer\n"
	.string "in our own style.\p"
	.string "MEOWTH: Status, tricks and teamwork!\n"
	.string "Go see for yourself!$"

MPFR_Text_JJGymTrainerIntroV1::
	.string "JESSIE and JAMES hired me for my\n"
	.string "strongest POKéMON! Prepare to be\l"
	.string "dazzled, CHAMPION!$"

MPFR_Text_JJGymTrainerIntroV2::
	.string "We trained the VIRIDIAN way now.\n"
	.string "Status, disruption, teamwork!\p"
	.string "Let's see how the CHAMPION\n"
	.string "handles it!$"

MPFR_Text_JJGymTrainerDefeat::
	.string "That's the CHAMPION for you…$"

MPFR_Text_JJGymAllBeaten::
	.string "You've battled every trainer here.\n"
	.string "JESSIE and JAMES are waiting for\l"
	.string "you in the back.$"

MPFR_Text_JJGymTestV1::
	.string "JESSIE: Our trainers have the\n"
	.string "strongest POKéMON money can buy!\l"
	.string "Go on, beat them if you can!\p"
	.string "JAMES: Please be honest about how\n"
	.string "they do. We need to get this right.\p"
	.string "MEOWTH: Free headquarters, here\n"
	.string "we come!$"

MPFR_Text_JJGymTestV2::
	.string "JESSIE: Our new trainers first,\n"
	.string "CHAMPION! Then we'll talk.$"

MPFR_Text_JJGymRealization::
	.string "JESSIE: Well? Our trainers are\n"
	.string "amazing, aren't they?\p"
	.string "…You beat every one of them?\n"
	.string "Without even trying?\p"
	.string "JAMES: Jessie… The BOSS's GYM was\n"
	.string "never hard just because of his\l"
	.string "POKéMON.\p"
	.string "His trainers prepared challengers\n"
	.string "for the way he battled.\p"
	.string "Ours just… show off.\p"
	.string "JESSIE: …Then we need our OWN game\n"
	.string "plan! Not the BOSS's GROUND types!\p"
	.string "MEOWTH: Status! Tricks! Teamin' up!\n"
	.string "The stuff we're actually good at!\p"
	.string "JAMES: We'll have to teach every\n"
	.string "trainer here. Come back later,\l"
	.string "CHAMPION!$"

MPFR_Text_JJGymRebuilding::
	.string "JAMES: We're still retraining\n"
	.string "everyone. Come back another time!$"

MPFR_Text_JJGymInspectionIntro::
	.string "JESSIE: You beat our new trainers…\n"
	.string "But the CHAMPION came in person!\p"
	.string "This must be an official INSPECTION!\n"
	.string "Our GYM is THAT important!\p"
	.string "JAMES: Jessie, you're getting ahead\n"
	.string "of yourself…\p"
	.string "JESSIE: Then let's make it count!\n"
	.string "The two of us, against you!$"

MPFR_Text_JJInspectionJessieDefeat::
	.string "JESSIE: No… not now…$"

MPFR_Text_JJInspectionJamesDefeat::
	.string "JAMES: That was our best…$"

MPFR_Text_JJGymAfterInspection::
	.string "JESSIE: We lost. The inspection\n"
	.string "failed. It's over…\p"
	.string "JAMES: No, Jessie. Think about it.\p"
	.string "A GYM LEADER isn't supposed to beat\n"
	.string "every challenger forever.\p"
	.string "A GYM is supposed to TEST them.\n"
	.string "And we just made the CHAMPION take\l"
	.string "us seriously!\p"
	.string "MEOWTH: Ya mean… we did it?$"

MPFR_Text_JJGymRecognition::
	.string "LEAGUE OFFICIAL: The LEAGUE has seen\n"
	.string "enough.\p"
	.string "You built a GYM with a philosophy,\n"
	.string "trained its trainers, and gave the\l"
	.string "CHAMPION a true test.\p"
	.string "JESSIE and JAMES, you are recognized\n"
	.string "as the joint LEADERS of the\l"
	.string "VIRIDIAN GYM.\p"
	.string "MEOWTH: And GYM management!\n"
	.string "Don't forget GYM management!\p"
	.string "LEAGUE OFFICIAL: Quite a change from\n"
	.string "the GYM under GIOVANNI.\p"
	.string "JESSIE: Don't compare us to him.\p"
	.string "This isn't GIOVANNI's GYM.\n"
	.string "It's OURS.\p"
	.string "JAMES: …Ours. I like the sound\n"
	.string "of that.$"

MPFR_Text_JJGymAfterRecognition::
	.string "JESSIE: Come back anytime, CHAMPION.\n"
	.string "The VIRIDIAN GYM LEADERS will be\l"
	.string "waiting!$"
