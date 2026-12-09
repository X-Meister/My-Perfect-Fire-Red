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
	call MPFR_EventScript_JJLeave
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
