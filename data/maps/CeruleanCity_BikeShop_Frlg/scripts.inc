CeruleanCity_BikeShop_Frlg_MapScripts::
	.byte 0

CeruleanCity_BikeShop_EventScript_Clerk::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BICYCLE, CeruleanCity_BikeShop_EventScript_AlreadyGotBicycle
	goto_if_set FLAG_GOT_BIKE_VOUCHER, CeruleanCity_BikeShop_EventScript_ExchangeBikeVoucher
	showmoneybox 0, 0
	message CeruleanCity_BikeShop_Text_WelcomeToBikeShop
	waitmessage
	multichoice 11, 0, MULTI_BIKE_SHOP, FALSE
	hidemoneybox
	showmoneybox 0, 0
	switch VAR_RESULT
	case 0, CeruleanCity_BikeShop_EventScript_TryPurchaseBicycle
	case 1, CeruleanCity_BikeShop_EventScript_ClerkGoodbye
	case 127, CeruleanCity_BikeShop_EventScript_ClerkGoodbye
	end

@ The Bicycle price / players money is never actually checked
CeruleanCity_BikeShop_EventScript_TryPurchaseBicycle::
	msgbox CeruleanCity_BikeShop_Text_SorryYouCantAffordIt
	goto CeruleanCity_BikeShop_EventScript_ClerkGoodbye
	end

CeruleanCity_BikeShop_EventScript_ClerkGoodbye::
	msgbox CeruleanCity_BikeShop_Text_ThankYouComeAgain
	hidemoneybox
	release
	end

CeruleanCity_BikeShop_EventScript_ExchangeBikeVoucher::
	msgbox CeruleanCity_BikeShop_Text_OhBikeVoucherHereYouGo
	msgreceiveditem CeruleanCity_BikeShop_Text_ExchangedVoucherForBicycle, ITEM_BICYCLE, 1, MUS_RG_OBTAIN_KEY_ITEM
	setflag FLAG_GOT_BICYCLE
	additem ITEM_BICYCLE
	removeitem ITEM_BIKE_VOUCHER
	msgbox CeruleanCity_BikeShop_Text_CommitteeUpgrades
	goto_if_set FLAG_BADGE05_GET, CeruleanCity_BikeShop_EventScript_GiveWaterBike
	goto_if_set FLAG_BADGE03_GET, CeruleanCity_BikeShop_EventScript_GiveHoverBike
	msgbox CeruleanCity_BikeShop_Text_WinThunderBadge
	msgbox CeruleanCity_BikeShop_Text_ThankYouComeAgain
	release
	end

CeruleanCity_BikeShop_EventScript_AlreadyGotBicycle::
	goto_if_set FLAG_MPFR_GOT_WATER_BIKE, CeruleanCity_BikeShop_EventScript_HaveWaterBike
	goto_if_set FLAG_BADGE05_GET, CeruleanCity_BikeShop_EventScript_GiveWaterBike
	goto_if_set FLAG_MPFR_GOT_HOVER_BIKE, CeruleanCity_BikeShop_EventScript_HaveHoverBike
	goto_if_set FLAG_BADGE03_GET, CeruleanCity_BikeShop_EventScript_GiveHoverBike
	msgbox CeruleanCity_BikeShop_Text_HowDoYouLikeNewBicycle
	msgbox CeruleanCity_BikeShop_Text_WinThunderBadge
	release
	end

CeruleanCity_BikeShop_EventScript_GiveHoverBike::
	msgbox CeruleanCity_BikeShop_Text_ThunderBadgeUpgrade
	setvar VAR_0x8004, ITEM_BICYCLE
	setvar VAR_0x8005, ITEM_HOVER_BIKE
	special MpfrUpgradeBike
	msgreceiveditem CeruleanCity_BikeShop_Text_ReceivedHoverBike, ITEM_HOVER_BIKE, 1, MUS_RG_OBTAIN_KEY_ITEM
	setflag FLAG_MPFR_GOT_HOVER_BIKE
	msgbox CeruleanCity_BikeShop_Text_HoverBikeExplain
	release
	end

CeruleanCity_BikeShop_EventScript_GiveWaterBike::
	msgbox CeruleanCity_BikeShop_Text_SoulBadgeUpgrade
	setvar VAR_0x8004, ITEM_BICYCLE
	call_if_set FLAG_MPFR_GOT_HOVER_BIKE, CeruleanCity_BikeShop_EventScript_OldBikeIsHover
	setvar VAR_0x8005, ITEM_WATER_BIKE
	special MpfrUpgradeBike
	msgreceiveditem CeruleanCity_BikeShop_Text_ReceivedWaterBike, ITEM_WATER_BIKE, 1, MUS_RG_OBTAIN_KEY_ITEM
	setflag FLAG_MPFR_GOT_HOVER_BIKE
	setflag FLAG_MPFR_GOT_WATER_BIKE
	msgbox CeruleanCity_BikeShop_Text_WaterBikeExplain
	release
	end

CeruleanCity_BikeShop_EventScript_OldBikeIsHover::
	setvar VAR_0x8004, ITEM_HOVER_BIKE
	return

CeruleanCity_BikeShop_EventScript_HaveHoverBike::
	msgbox CeruleanCity_BikeShop_Text_HowIsHoverBike
	release
	end

CeruleanCity_BikeShop_EventScript_HaveWaterBike::
	msgbox CeruleanCity_BikeShop_Text_HowIsWaterBike
	release
	end

@ Unused
CeruleanCity_BikeShop_EventScript_NoRoomForBicycle::
	msgbox CeruleanCity_BikeShop_Text_MakeRoomForBicycle
	release
	end

CeruleanCity_BikeShop_EventScript_Woman::
	msgbox CeruleanCity_BikeShop_Text_CityBikeGoodEnoughForMe, MSGBOX_NPC
	end

CeruleanCity_BikeShop_EventScript_Youngster::
	lock
	faceplayer
	goto_if_set FLAG_GOT_BICYCLE, CeruleanCity_BikeShop_EventScript_YoungsterHaveBike
	msgbox CeruleanCity_BikeShop_Text_BikesCoolButExpensive
	release
	end

CeruleanCity_BikeShop_EventScript_YoungsterHaveBike::
	msgbox CeruleanCity_BikeShop_Text_WowYourBikeIsCool
	release
	end

CeruleanCity_BikeShop_EventScript_Bicycle::
	msgbox CeruleanCity_BikeShop_Text_ShinyNewBicycle, MSGBOX_SIGN
	end

CeruleanCity_BikeShop_Text_WelcomeToBikeShop::
	.string "Hi!\n"
	.string "Welcome to our BIKE SHOP.\p"
	.string "Have we got just the BIKE for\n"
	.string "you!$"

CeruleanCity_BikeShop_Text_SorryYouCantAffordIt::
	.string "Sorry!\n"
	.string "You can't afford it!$"

CeruleanCity_BikeShop_Text_OhBikeVoucherHereYouGo::
	.string "Oh, that's…\p"
	.string "A BIKE VOUCHER!\p"
	.string "Okay!\n"
	.string "Here you go!$"

CeruleanCity_BikeShop_Text_ExchangedVoucherForBicycle::
	.string "{PLAYER} exchanged the\n"
	.string "BIKE VOUCHER for a BICYCLE.$"

CeruleanCity_BikeShop_Text_ThankYouComeAgain::
	.string "Thank you!\n"
	.string "Come back again sometime!$"

CeruleanCity_BikeShop_Text_HowDoYouLikeNewBicycle::
	.string "How do you like your new BICYCLE?\n"
	.string "Do you like how it rides?\p"
	.string "You can take it out on CYCLING\n"
	.string "ROAD and even into caves!$"

CeruleanCity_BikeShop_Text_MakeRoomForBicycle::
	.string "You better make room for your\n"
	.string "BICYCLE!$"

CeruleanCity_BikeShop_Text_CityBikeGoodEnoughForMe::
	.string "A plain city bike is good enough\n"
	.string "for me.\p"
	.string "After all, you can't put a shopping\n"
	.string "basket on a mountain bike.$"

CeruleanCity_BikeShop_Text_BikesCoolButExpensive::
	.string "These bikes are cool, but they're\n"
	.string "way expensive!$"

CeruleanCity_BikeShop_Text_WowYourBikeIsCool::
	.string "Wow.\n"
	.string "Your BIKE is really cool!$"

@ Unused
CeruleanCity_BikeShop_Text_GermanFoldableBicyleFinallyOnMarket::
	.string "ついに　はつばい！\p"
	.string "ドイツ　せい　さいこうきゅう\n"
	.string "おりたたみ　じてんしゃ！$"

CeruleanCity_BikeShop_Text_ShinyNewBicycle::
	.string "A shiny new BICYCLE!$"

CeruleanCity_BikeShop_Text_CommitteeUpgrades::
	.string "Oh, and one more thing!\p"
	.string "The ELITE FOUR COMMITTEE asked me\n"
	.string "to upgrade the BIKES of TRAINERS\l"
	.string "who keep earning BADGES.\p"
	.string "Let's have a look at your BADGE\n"
	.string "case…$"

CeruleanCity_BikeShop_Text_WinThunderBadge::
	.string "Win the THUNDER BADGE and I'll\n"
	.string "have an upgrade waiting for you!$"

CeruleanCity_BikeShop_Text_ThunderBadgeUpgrade::
	.string "That's the THUNDER BADGE!\p"
	.string "The COMMITTEE says any TRAINER who\n"
	.string "can FLY is ready for this one.\p"
	.string "Let me take that BICYCLE…$"

CeruleanCity_BikeShop_Text_ReceivedHoverBike::
	.string "{PLAYER}'s BICYCLE was upgraded\n"
	.string "to a HOVER BIKE!$"

CeruleanCity_BikeShop_Text_HoverBikeExplain::
	.string "The HOVER BIKE floats just above\n"
	.string "the ground!\p"
	.string "It glides over ledges, hedges and\n"
	.string "fences, and wild POKéMON in the\l"
	.string "grass can't reach you.\p"
	.string "Trees, boulders and people still\n"
	.string "stop it, so mind where you ride.\p"
	.string "Win the SOUL BADGE and I'll have\n"
	.string "one last upgrade for you!$"

CeruleanCity_BikeShop_Text_HowIsHoverBike::
	.string "How's the HOVER BIKE treating you?\p"
	.string "Win the SOUL BADGE and I'll have\n"
	.string "one last upgrade for you!$"

CeruleanCity_BikeShop_Text_SoulBadgeUpgrade::
	.string "That's the SOUL BADGE!\p"
	.string "The COMMITTEE says any TRAINER who\n"
	.string "can SURF gets the final upgrade.\p"
	.string "Let me take that BIKE…$"

CeruleanCity_BikeShop_Text_ReceivedWaterBike::
	.string "{PLAYER}'s BIKE was upgraded\n"
	.string "to a WATER BIKE!$"

CeruleanCity_BikeShop_Text_WaterBikeExplain::
	.string "The WATER BIKE rides right across\n"
	.string "the sea!\p"
	.string "No more asking a POKéMON to carry\n"
	.string "you. It still does everything the\l"
	.string "HOVER BIKE did, too.\p"
	.string "That's the last upgrade. Ride\n"
	.string "safe out there!$"

CeruleanCity_BikeShop_Text_HowIsWaterBike::
	.string "Nothing beats a WATER BIKE!\p"
	.string "That was the last upgrade the\n"
	.string "COMMITTEE had for you. Ride safe!$"
