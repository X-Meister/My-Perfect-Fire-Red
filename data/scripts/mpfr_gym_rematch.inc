MPFR_EventScript_BrockRematch::
	msgbox MPFR_Text_BrockRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_BrockRematchPost
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_RematchNeedTwo
	trainerbattle_no_intro TRAINER_LEADER_BROCK_REMATCH, MPFR_Text_BrockRematchDefeat
MPFR_EventScript_BrockRematchPost::
	msgbox MPFR_Text_BrockRematchPost
	release
	end

MPFR_EventScript_MistyRematch::
	msgbox MPFR_Text_MistyRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_MistyRematchPost
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_RematchNeedTwo
	trainerbattle_no_intro TRAINER_LEADER_MISTY_REMATCH, MPFR_Text_MistyRematchDefeat
MPFR_EventScript_MistyRematchPost::
	msgbox MPFR_Text_MistyRematchPost
	release
	end

MPFR_EventScript_LtSurgeRematch::
	msgbox MPFR_Text_LtSurgeRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_LtSurgeRematchPost
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_RematchNeedTwo
	trainerbattle_no_intro TRAINER_LEADER_LT_SURGE_REMATCH, MPFR_Text_LtSurgeRematchDefeat
MPFR_EventScript_LtSurgeRematchPost::
	msgbox MPFR_Text_LtSurgeRematchPost
	release
	end

MPFR_EventScript_ErikaRematch::
	msgbox MPFR_Text_ErikaRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_ErikaRematchPost
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_RematchNeedTwo
	trainerbattle_no_intro TRAINER_LEADER_ERIKA_REMATCH, MPFR_Text_ErikaRematchDefeat
MPFR_EventScript_ErikaRematchPost::
	msgbox MPFR_Text_ErikaRematchPost
	release
	end

MPFR_EventScript_KogaRematch::
	msgbox MPFR_Text_KogaRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_KogaRematchPost
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_RematchNeedTwo
	trainerbattle_no_intro TRAINER_LEADER_KOGA_REMATCH, MPFR_Text_KogaRematchDefeat
MPFR_EventScript_KogaRematchPost::
	msgbox MPFR_Text_KogaRematchPost
	release
	end

MPFR_EventScript_SabrinaRematch::
	msgbox MPFR_Text_SabrinaRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_SabrinaRematchPost
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_RematchNeedTwo
	trainerbattle_no_intro TRAINER_LEADER_SABRINA_REMATCH, MPFR_Text_SabrinaRematchDefeat
MPFR_EventScript_SabrinaRematchPost::
	msgbox MPFR_Text_SabrinaRematchPost
	release
	end

MPFR_EventScript_BlaineRematch::
	msgbox MPFR_Text_BlaineRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_BlaineRematchPost
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_RematchNeedTwo
	trainerbattle_no_intro TRAINER_LEADER_BLAINE_REMATCH, MPFR_Text_BlaineRematchDefeat
MPFR_EventScript_BlaineRematchPost::
	msgbox MPFR_Text_BlaineRematchPost
	release
	end

MPFR_Text_BrockRematchAsk::
	.string "I've been training with fossils\n"
	.string "and sandstorms since you left.\pReady to face my real team?$"

MPFR_Text_BrockRematchDefeat::
	.string "Rock-solid…\n"
	.string "You crushed it anyway.$"

MPFR_Text_BrockRematchPost::
	.string "My rocks will be waiting.\n"
	.string "Come back anytime.$"

MPFR_Text_MistyRematchAsk::
	.string "Hey, Champ! My water team's\n"
	.string "been soaking up the rain.\pWant a proper battle this time?$"

MPFR_Text_MistyRematchDefeat::
	.string "Ugh! Washed away again!$"

MPFR_Text_MistyRematchPost::
	.string "Next time the rain\n"
	.string "will be on my side!$"

MPFR_Text_LtSurgeRematchAsk::
	.string "Hey, kid! I've charged up a\n"
	.string "team that'll fry your circuits!\pYou in?$"

MPFR_Text_LtSurgeRematchDefeat::
	.string "Whoa! Shocking, kid!$"

MPFR_Text_LtSurgeRematchPost::
	.string "Come back when you want\n"
	.string "another jolt!$"

MPFR_Text_ErikaRematchAsk::
	.string "Oh, welcome back.\n"
	.string "My garden is in full bloom now.\pShall we battle under the sun?$"

MPFR_Text_ErikaRematchDefeat::
	.string "My flowers wilted…\n"
	.string "You are truly strong.$"

MPFR_Text_ErikaRematchPost::
	.string "Please visit my garden again.$"

MPFR_Text_KogaRematchAsk::
	.string "Fwahahaha! A ninja never stops\n"
	.string "honing his poisons.\pTest yourself against my true art?$"

MPFR_Text_KogaRematchDefeat::
	.string "Hmm! You saw through my art!$"

MPFR_Text_KogaRematchPost::
	.string "My traps will be reset.\n"
	.string "Return when you dare.$"

MPFR_Text_SabrinaRematchAsk::
	.string "I foresaw your return.\n"
	.string "I also foresaw this battle.\pShall we begin?$"

MPFR_Text_SabrinaRematchDefeat::
	.string "My vision… was wrong.$"

MPFR_Text_SabrinaRematchPost::
	.string "I will see you again.\n"
	.string "I already know it.$"

MPFR_Text_BlaineRematchAsk::
	.string "Hah! The Champion returns!\n"
	.string "My fire burns hotter than ever!\pReady to get scorched?$"

MPFR_Text_BlaineRematchDefeat::
	.string "I've burned out!$"

MPFR_Text_BlaineRematchPost::
	.string "My flames will rekindle.\n"
	.string "Come back for more!$"

@ Viridian Gym rematch: Jessie & James double battle (two opponents)
MPFR_EventScript_JessieJames::
	goto_if_lt VAR_MPFR_JJ_GYM_STAGE, 4, MPFR_EventScript_JJGymTalk
	lock
	faceplayer
	msgbox MPFR_Text_JJIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_JJDecline
	getpartysize
	goto_if_lt VAR_RESULT, 2, MPFR_EventScript_JJNeedTwo
	msgbox MPFR_Text_JJMotto
	closemessage
	trainerbattle_two_trainers TRAINER_ROCKET_JESSIE_REMATCH, MPFR_Text_JessieDefeat, TRAINER_ROCKET_JAMES_REMATCH, MPFR_Text_JamesDefeat
	msgbox MPFR_Text_JJPost
	release
	end

MPFR_EventScript_JJDecline::
	msgbox MPFR_Text_JJDecline
	release
	end

MPFR_EventScript_JJNeedTwo::
	msgbox MPFR_Text_JJNeedTwo
	release
	end

MPFR_Text_JJIntro::
	.string "JESSIE: Welcome to the VIRIDIAN GYM!\n"
	.string "Our GYM. Officially!\p"
	.string "JAMES: Care to challenge the new\n"
	.string "VIRIDIAN GYM LEADERS? Two on two!$"

MPFR_Text_JJMotto::
	.string "JESSIE: Prepare for trouble!\n"
	.string "JAMES: Make it double!\p"
	.string "MEOWTH: Meowth, that's right!$"

MPFR_Text_JessieDefeat::
	.string "JESSIE: Not again!$"

MPFR_Text_JamesDefeat::
	.string "JAMES: We're blasting off again!$"

MPFR_Text_JJPost::
	.string "JESSIE: We'll get you next time,\n"
	.string "twerp! Come back for a rematch!$"

MPFR_Text_JJDecline::
	.string "JAMES: Scared, are we?\n"
	.string "We'll be right here!$"

MPFR_Text_JJNeedTwo::
	.string "JESSIE: It's a double battle, twerp!\n"
	.string "Bring at least two POKéMON!$"

MPFR_EventScript_RematchNeedTwo::
	msgbox MPFR_Text_RematchNeedTwo
	release
	end

MPFR_Text_RematchNeedTwo::
	.string "Rematches are double battles.\n"
	.string "Come back with at least two POKéMON!$"
