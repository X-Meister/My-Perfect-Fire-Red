Route4_Frlg_MapScripts::
	.byte 0

Route4_EventScript_Unused::
	end

Route4_EventScript_Woman::
	msgbox Route4_Text_TrippedOverGeodude, MSGBOX_NPC
	end

Route4_EventScript_MtMoonSign::
	msgbox Route4_Text_MtMoonEntrance, MSGBOX_SIGN
	end

Route4_EventScript_RouteSign::
	msgbox Route4_Text_RouteSign, MSGBOX_SIGN
	end

Route4_Text_TrippedOverGeodude::
	.string "Ouch! I tripped over a rocky\n"
	.string "POKéMON, GEODUDE!$"

Route4_Text_CrissyIntro::
	.string "I came to MT. MOON in search of\n"
	.string "mushroom POKéMON.$"

Route4_Text_CrissyDefeat::
	.string "After all I did to catch them!$"

Route4_Text_CrissyPostBattle::
	.string "There might not be any more\n"
	.string "mushrooms here.\p"
	.string "I think I got them all.$"

Route4_Text_MtMoonEntrance::
	.string "MT. MOON\n"
	.string "Tunnel Entrance$"

Route4_Text_RouteSign::
	.string "ROUTE 4\n"
	.string "MT. MOON - CERULEAN CITY$"

Text_MegaPunchTeach::
	.string "A move of overwhelming power!\p"
	.string "Packed with destructive force!\p"
	.string "When the chips are down,\n"
	.string "SUPERPOWER is the ultimate attack!\l"
	.string "You agree, yes?\p"
	.string "Now!\n"
	.string "Let me teach it to your POKéMON!$"

Text_MegaPunchDeclined::
	.string "You'll be back when you understand\n"
	.string "the worth of SUPERPOWER.$"

Text_MegaPunchWhichMon::
	.string "Fine!\n"
	.string "Which POKéMON will learn it?$"

Text_MegaPunchTaught::
	.string "Now, we are comrades in the way of\n"
	.string "raw power!\p"
	.string "You should go before you're seen\n"
	.string "by the misguided fool who only\l"
	.string "trains his yelling over there.$"

Text_MegaKickTeach::
	.string "A roar that shakes the earth!\p"
	.string "Packed with destructive sound!\p"
	.string "When you get right down to it,\n"
	.string "HYPER VOICE is the ultimate attack!\l"
	.string "Don't you agree?\p"
	.string "Okay!\n"
	.string "I'll teach it to your POKéMON!$"

Text_MegaKickDeclined::
	.string "You'll come crawling back when you\n"
	.string "realize the value of HYPER VOICE.$"

Text_MegaKickWhichMon::
	.string "All right!\n"
	.string "Which POKéMON wants to learn it?$"

Text_MegaKickTaught::
	.string "Now, we are soul mates in the way\n"
	.string "of the voice!\p"
	.string "You should run before you're seen\n"
	.string "by the deluded nitwit who trains\l"
	.string "only brute force over there.$"

Route4_Text_PeopleLikeAndRespectBrock::
	.string "Oh, wow, that's the BOULDERBADGE!\n"
	.string "You got it from BROCK, didn't you?\p"
	.string "BROCK is cool. He's not just tough.\n"
	.string "People like and respect him.\p"
	.string "I want to become a GYM LEADER\n"
	.string "like him.$"

@ My Perfect Fire Red: Oak's Aide outside Mt. Moon revives fossils at Lv 5.
Route4_EventScript_FossilAide::
	lock
	faceplayer
	checkitem ITEM_HELIX_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, Route4_EventScript_FossilAideHelix
	checkitem ITEM_DOME_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, Route4_EventScript_FossilAideDome
	checkitem ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, Route4_EventScript_FossilAideRoot
	checkitem ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, Route4_EventScript_FossilAideClaw
	checkitem ITEM_OLD_AMBER
	goto_if_eq VAR_RESULT, TRUE, Route4_EventScript_FossilAideAmber
	msgbox Route4_Text_FossilAideNoFossil
	release
	end

Route4_EventScript_FossilAideHelix::
	setvar VAR_0x8008, ITEM_HELIX_FOSSIL
	setvar VAR_0x8009, SPECIES_OMANYTE
	goto Route4_EventScript_FossilAideOffer
	end

Route4_EventScript_FossilAideDome::
	setvar VAR_0x8008, ITEM_DOME_FOSSIL
	setvar VAR_0x8009, SPECIES_KABUTO
	goto Route4_EventScript_FossilAideOffer
	end

Route4_EventScript_FossilAideRoot::
	setvar VAR_0x8008, ITEM_ROOT_FOSSIL
	setvar VAR_0x8009, SPECIES_LILEEP
	goto Route4_EventScript_FossilAideOffer
	end

Route4_EventScript_FossilAideClaw::
	setvar VAR_0x8008, ITEM_CLAW_FOSSIL
	setvar VAR_0x8009, SPECIES_ANORITH
	goto Route4_EventScript_FossilAideOffer
	end

Route4_EventScript_FossilAideAmber::
	msgbox Route4_Text_FossilAideAmber
	release
	end

Route4_EventScript_FossilAideOffer::
	bufferitemname STR_VAR_1, VAR_0x8008
	bufferspeciesname STR_VAR_2, VAR_0x8009
	msgbox Route4_Text_FossilAideOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route4_EventScript_FossilAideDecline
	givemon VAR_0x8009, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Route4_EventScript_FossilAideNoRoom
	removeitem VAR_0x8008
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	msgbox Route4_Text_FossilAideRevived
	waitfanfare
	msgbox Route4_Text_FossilScientistLeaves
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_gt VAR_0x8004, 34, Route4_EventScript_FossilScientistWalkLeft
	applymovement LOCALID_ROUTE4_FOSSIL_SCIENTIST, Route4_Movement_FossilScientistRight
	waitmovement 0
	goto Route4_EventScript_FossilScientistGone
	end

Route4_EventScript_FossilScientistWalkLeft::
	applymovement LOCALID_ROUTE4_FOSSIL_SCIENTIST, Route4_Movement_FossilScientistLeft
	waitmovement 0
	goto Route4_EventScript_FossilScientistGone
	end

@ D68: one-time scientist; after one revival he leaves for Cinnabar for good
Route4_EventScript_FossilScientistGone::
	removeobject LOCALID_ROUTE4_FOSSIL_SCIENTIST
	setflag FLAG_MPFR_HIDE_FOSSIL_SCIENTIST
	release
	end

Route4_Movement_FossilScientistRight::
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Route4_Movement_FossilScientistLeft::
	walk_left
	walk_left
	walk_left
	step_end

Route4_EventScript_FossilAideDecline::
	msgbox Route4_Text_FossilAideDecline
	release
	end

Route4_EventScript_FossilAideNoRoom::
	msgbox Route4_Text_FossilAideNoRoom
	release
	end

Route4_Text_FossilAideNoFossil::
	.string "My machine is all set up!\p"
	.string "Bring me a fossil, and I'll bring\n"
	.string "the POKéMON back to life!$"

Route4_Text_FossilAideAmber::
	.string "Oh! That's an OLD AMBER!\p"
	.string "I'm sorry, my machine can't work\n"
	.string "with amber. It only takes fossils.$"

Route4_Text_FossilAideOffer::
	.string "There you are! My machine is ready.\p"
	.string "Oh! That's a {STR_VAR_1}!\n"
	.string "Shall I bring {STR_VAR_2} back\l"
	.string "to life for you?$"

Route4_Text_FossilAideRevived::
	.string "{PLAYER} received {STR_VAR_2}!$"

Route4_Text_FossilAideDecline::
	.string "Come back any time you change\n"
	.string "your mind!$"

Route4_Text_FossilScientistLeaves::
	.string "It worked! My machine brought back\n"
	.string "a POKéMON from the past!\p"
	.string "I'm off to tell the lab on\n"
	.string "CINNABAR ISLAND!$"

Route4_Text_FossilAideNoRoom::
	.string "Your party and boxes are full!\n"
	.string "Make some room first.$"
