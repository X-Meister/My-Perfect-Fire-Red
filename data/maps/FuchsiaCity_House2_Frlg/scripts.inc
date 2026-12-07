FuchsiaCity_House2_Frlg_MapScripts::
	.byte 0

@ My Perfect Fire Red: the Good Rod comes from Vermilion now; the brother gives the
@ Galarica Cuff and Galarica Wreath (Galarian Slowpoke's evolution items).
FuchsiaCity_House2_EventScript_FishingGurusBrother::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_GALARICA_ITEMS, FuchsiaCity_House2_EventScript_AlreadyGotGoodRod
	msgbox FuchsiaCity_House2_Text_FoundGalarica
	checkitemspace ITEM_GALARICA_CUFF
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_House2_EventScript_NoRoomForGoodRod
	checkitemspace ITEM_GALARICA_WREATH
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_House2_EventScript_NoRoomForGoodRod
	giveitem ITEM_GALARICA_CUFF
	giveitem ITEM_GALARICA_WREATH
	setflag FLAG_MPFR_GOT_GALARICA_ITEMS
	msgbox FuchsiaCity_House2_Text_GalaricaHint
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

FuchsiaCity_House2_Text_FoundGalarica::
	.string "I'm the FISHING GURU's older\n"
	.string "brother.\p"
	.string "I made these from GALARICA twigs\n"
	.string "that washed up while I was fishing.\p"
	.string "They're no use to me.\n"
	.string "You can have them!$"

FuchsiaCity_House2_Text_GalaricaHint::
	.string "They say a SLOWPOKE from a far-off\n"
	.string "land changes when it wears one.\p"
	.string "A CUFF on its arm or a WREATH on\n"
	.string "its head… Different results!$"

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

