ViridianCity_Mart_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ViridianCity_Mart_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ViridianCity_Mart_OnFrame
	.byte 0

ViridianCity_Mart_OnLoad::
	goto_if_unset FLAG_SYS_POKEDEX_GET, ViridianCity_Mart_EventScript_HideQuestionnaire
	end

ViridianCity_Mart_EventScript_HideQuestionnaire::
	setmetatile 1, 3, METATILE_Mart_CounterMid_Top, 1
	setmetatile 1, 4, METATILE_Mart_CounterMid_Bottom, 1
	end

ViridianCity_Mart_OnFrame::
	map_script_2 VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 0, ViridianCity_Mart_EventScript_ParcelScene
	.2byte 0

ViridianCity_Mart_EventScript_ParcelScene::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_VIRIDIAN_MART_CLERK, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox ViridianCity_Mart_Text_YouCameFromPallet
	closemessage
	applymovement LOCALID_VIRIDIAN_MART_CLERK, ViridianCity_Mart_Movement_FacePlayer
	applymovement LOCALID_PLAYER, ViridianCity_Mart_Movement_ApproachCounter
	waitmovement 0
	msgbox ViridianCity_Mart_Text_TakeThisToProfOak
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 1
	giveitem_msg ViridianCity_Mart_Text_ReceivedOaksParcelFromClerk, ITEM_OAKS_PARCEL, 1, MUS_RG_OBTAIN_KEY_ITEM
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 5
	releaseall
	end

ViridianCity_Mart_Movement_ApproachCounter::
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

ViridianCity_Mart_Movement_FacePlayer::
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

ViridianCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	goto_if_eq VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 1, ViridianCity_Mart_EventScript_SayHiToOak
	message gText_HowMayIServeYou
	waitmessage
	pokemart ViridianCity_Mart_Items
	msgbox gText_PleaseComeAgain
	release
	end

	.align 2
ViridianCity_Mart_Items::
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_NONE
	release
	end

ViridianCity_Mart_EventScript_SayHiToOak::
	msgbox ViridianCity_Mart_Text_SayHiToOakForMe
	release
	end

ViridianCity_Mart_EventScript_Woman::
	msgbox ViridianCity_Mart_Text_ShopDoesGoodBusinessInAntidotes, MSGBOX_NPC
	end

ViridianCity_Mart_EventScript_Youngster::
	msgbox ViridianCity_Mart_Text_GotToBuySomePotions, MSGBOX_NPC
	end

ViridianCity_Mart_Text_YouCameFromPallet::
	.string "Hey!\n"
	.string "You came from PALLET TOWN?$"

ViridianCity_Mart_Text_TakeThisToProfOak::
	.string "You know PROF. OAK, right?\p"
	.string "His order came in.\n"
	.string "Can I get you to take it to him?$"

ViridianCity_Mart_Text_ReceivedOaksParcelFromClerk::
	.string "{PLAYER} received OAK'S PARCEL\n"
	.string "from the POKéMON MART clerk.$"

ViridianCity_Mart_Text_SayHiToOakForMe::
	.string "Okay, thanks! Please say hi to\n"
	.string "PROF. OAK for me, too.$"

ViridianCity_Mart_Text_ShopDoesGoodBusinessInAntidotes::
	.string "This shop does good business in\n"
	.string "ANTIDOTES, I've heard.$"

ViridianCity_Mart_Text_GotToBuySomePotions::
	.string "I've got to buy some POTIONS.\p"
	.string "You never know when your POKéMON\n"
	.string "will need quick healing.$"


@ My Perfect Fire Red: Old Rod in Viridian, like Yellow Legacy.
ViridianCity_Mart_EventScript_FishingGuru::
	lock
	faceplayer
	goto_if_set FLAG_GOT_OLD_ROD, ViridianCity_Mart_EventScript_FishingGuruAlreadyGave
	msgbox ViridianCity_Mart_Text_FishingGuruDoYouLikeToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ViridianCity_Mart_EventScript_FishingGuruDeclined
	checkitemspace ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, ViridianCity_Mart_EventScript_FishingGuruNoRoom
	msgbox ViridianCity_Mart_Text_FishingGuruTakeThis
	giveitem_msg ViridianCity_Mart_Text_ReceivedOldRod, ITEM_OLD_ROD
	setflag FLAG_GOT_OLD_ROD
	msgbox ViridianCity_Mart_Text_FishingGuruBrother
	release
	end

ViridianCity_Mart_EventScript_FishingGuruAlreadyGave::
	msgbox ViridianCity_Mart_Text_FishingGuruBrother
	release
	end

ViridianCity_Mart_EventScript_FishingGuruDeclined::
	msgbox ViridianCity_Mart_Text_FishingGuruDisappointing
	release
	end

ViridianCity_Mart_EventScript_FishingGuruNoRoom::
	msgbox ViridianCity_Mart_Text_FishingGuruNoRoom
	release
	end

ViridianCity_Mart_Text_FishingGuruDoYouLikeToFish::
	.string "I'm a FISHING GURU in training!\p"
	.string "I simply looove fishing!\n"
	.string "Tell me, do you like to fish?$"

ViridianCity_Mart_Text_FishingGuruTakeThis::
	.string "Grand! I like your style.\n"
	.string "Take this and fish, young friend!$"

ViridianCity_Mart_Text_ReceivedOldRod::
	.string "{PLAYER} received an OLD ROD from\n"
	.string "the FISHING GURU.$"

ViridianCity_Mart_Text_FishingGuruBrother::
	.string "My brother in VERMILION CITY has\n"
	.string "an even better ROD.\p"
	.string "Go see him when you get there!$"

ViridianCity_Mart_Text_FishingGuruDisappointing::
	.string "Oh…\n"
	.string "That's so disappointing…$"

ViridianCity_Mart_Text_FishingGuruNoRoom::
	.string "Oh, no! I had a gift for you,\n"
	.string "but you have no room for it!$"
