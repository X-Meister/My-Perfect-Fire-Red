FuchsiaCity_House2_Frlg_MapScripts::
	.byte 0

@ My Perfect Fire Red: the Good Rod comes from Vermilion now, so the brother gives the
@ Mt. Moon fossil you left behind (Yellow Legacy does the same).
FuchsiaCity_House2_EventScript_FishingGurusBrother::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_SECOND_FOSSIL, FuchsiaCity_House2_EventScript_AlreadyGotGoodRod
	goto_if_set FLAG_GOT_DOME_FOSSIL, FuchsiaCity_House2_EventScript_OfferHelix
	goto_if_set FLAG_GOT_HELIX_FOSSIL, FuchsiaCity_House2_EventScript_OfferDome
	msgbox FuchsiaCity_House2_Text_HowAreTheFishBiting
	release
	end

FuchsiaCity_House2_EventScript_OfferHelix::
	msgbox FuchsiaCity_House2_Text_FoundFossil
	bufferitemname STR_VAR_2, ITEM_HELIX_FOSSIL
	checkitemspace ITEM_HELIX_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_House2_EventScript_NoRoomForGoodRod
	giveitem_msg FuchsiaCity_House2_Text_ReceivedFossil, ITEM_HELIX_FOSSIL
	goto FuchsiaCity_House2_EventScript_GaveFossil
	end

FuchsiaCity_House2_EventScript_OfferDome::
	msgbox FuchsiaCity_House2_Text_FoundFossil
	bufferitemname STR_VAR_2, ITEM_DOME_FOSSIL
	checkitemspace ITEM_DOME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_House2_EventScript_NoRoomForGoodRod
	giveitem_msg FuchsiaCity_House2_Text_ReceivedFossil, ITEM_DOME_FOSSIL
	goto FuchsiaCity_House2_EventScript_GaveFossil
	end

FuchsiaCity_House2_EventScript_GaveFossil::
	setflag FLAG_MPFR_GOT_SECOND_FOSSIL
	msgbox FuchsiaCity_House2_Text_FossilLab
	release
	end

FuchsiaCity_House2_EventScript_AlreadyGotGoodRod::
	msgbox FuchsiaCity_House2_Text_HowAreTheFishBiting
	release
	end

FuchsiaCity_House2_EventScript_NoRoomForGoodRod::
	msgbox FuchsiaCity_House2_Text_YouHaveNoRoomForGift
	release
	end

FuchsiaCity_House2_Text_FoundFossil::
	.string "I'm the FISHING GURU's older\n"
	.string "brother.\p"
	.string "I hooked this odd rock while\n"
	.string "fishing near MT. MOON.\p"
	.string "It's no use to me.\n"
	.string "You can have it!$"

FuchsiaCity_House2_Text_ReceivedFossil::
	.string "{PLAYER} received a {STR_VAR_2}\n"
	.string "from the FISHING GURU's brother.$"

FuchsiaCity_House2_Text_FossilLab::
	.string "I hear the lab on CINNABAR ISLAND\n"
	.string "can bring fossils back to life!$"

FuchsiaCity_House2_Text_DoYouLikeToFish::
	.string "I'm the FISHING GURU's older\n"
	.string "brother.\p"
	.string "I simply looove fishing!\n"
	.string "I can't bear to go without.\p"
	.string "Tell me, do you like to fish?$"

FuchsiaCity_House2_Text_LikeYourStyleTakeThis::
	.string "Grand! I like your style.\n"
	.string "I think we can be friends.\p"
	.string "Take this and fish, young friend!$"

FuchsiaCity_House2_Text_ReceivedGoodRod::
	.string "{PLAYER} received a GOOD ROD from\n"
	.string "the FISHING GURU's brother.$"

FuchsiaCity_House2_Text_GoodRodCanCatchBetterMons::
	.string "Fishing is a way of life!\n"
	.string "It is like the finest poetry.\p"
	.string "A crummy OLD ROD could only catch\n"
	.string "MAGIKARP, yes?\p"
	.string "But with a GOOD ROD, you can\n"
	.string "catch much better POKéMON.$"

FuchsiaCity_House2_Text_OhThatsDisappointing::
	.string "Oh…\n"
	.string "That's so disappointing…$"

FuchsiaCity_House2_Text_HowAreTheFishBiting::
	.string "Hello there, {PLAYER}!\p"
	.string "How are the fish biting?$"

FuchsiaCity_House2_Text_YouHaveNoRoomForGift::
	.string "Oh, no!\p"
	.string "I had a gift for you, but you have\n"
	.string "no room for it!$"

