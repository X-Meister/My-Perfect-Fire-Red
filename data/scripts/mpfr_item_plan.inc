@ MPFR item plan (user, 2026-12-16): new item balls and returning Max Honey sparkles.
MPFR_EventScript_ItemPureIncense::
	finditem ITEM_PURE_INCENSE
	end

MPFR_EventScript_ItemBindingBand::
	finditem ITEM_BINDING_BAND
	end

MPFR_EventScript_ItemFullIncense::
	finditem ITEM_FULL_INCENSE
	end

MPFR_EventScript_ItemWaveIncense::
	finditem ITEM_WAVE_INCENSE
	end

MPFR_EventScript_ItemSmoothRock::
	finditem ITEM_SMOOTH_ROCK
	end

MPFR_EventScript_ItemDampRock::
	finditem ITEM_DAMP_ROCK
	end

MPFR_EventScript_ItemEjectButton::
	finditem ITEM_EJECT_BUTTON
	end

MPFR_EventScript_ItemSafetyGoggles::
	finditem ITEM_SAFETY_GOGGLES
	end

MPFR_EventScript_ItemIcyRock::
	finditem ITEM_ICY_ROCK
	end

MPFR_EventScript_ItemRockyHelmet::
	finditem ITEM_ROCKY_HELMET
	end

MPFR_EventScript_ItemWeaknessPolicy::
	finditem ITEM_WEAKNESS_POLICY
	end

MPFR_EventScript_ItemClearAmulet::
	finditem ITEM_CLEAR_AMULET
	end

MPFR_EventScript_ItemAssaultVest::
	finditem ITEM_ASSAULT_VEST
	end

MPFR_EventScript_ItemChoiceScarf::
	finditem ITEM_CHOICE_SCARF
	end

MPFR_EventScript_ItemExpertBelt::
	finditem ITEM_EXPERT_BELT
	end

MPFR_EventScript_ItemBlunderPolicy::
	finditem ITEM_BLUNDER_POLICY
	end

MPFR_EventScript_ItemEjectPack::
	finditem ITEM_EJECT_PACK
	end

MPFR_EventScript_ItemTerrainExtender::
	finditem ITEM_TERRAIN_EXTENDER
	end

MPFR_EventScript_ItemAbilityShield::
	finditem ITEM_ABILITY_SHIELD
	end

MPFR_EventScript_SparkleMaxHoney1::
	finditem ITEM_MAX_HONEY, 1
	end

MPFR_EventScript_SparkleMaxHoney2::
	finditem ITEM_MAX_HONEY, 1
	end

MPFR_EventScript_SparkleMaxHoney3::
	finditem ITEM_MAX_HONEY, 1
	end

@ Item plan gifts (2026-12-16)
MPFR_EventScript_GiftDaycareIncense::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_DAYCARE_INCENSE, Route5_PokemonDayCare_EventScript_DaycareMan
	msgbox MPFR_EventScript_GiftDaycareIncense_Text_Intro
	giveitem ITEM_LUCK_INCENSE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	giveitem ITEM_ODD_INCENSE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_DAYCARE_INCENSE
	msgbox MPFR_EventScript_GiftDaycareIncense_Text_After
	release
	end

MPFR_EventScript_GiftRoomService::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_ROOM_SERVICE, CeladonCity_Hotel_EventScript_BeautyBoyfriend
	msgbox MPFR_EventScript_GiftRoomService_Text_Intro
	giveitem ITEM_ROOM_SERVICE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_ROOM_SERVICE
	msgbox MPFR_EventScript_GiftRoomService_Text_After
	release
	end

MPFR_EventScript_GiftToxicOrb::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_TOXIC_ORB, FuchsiaCity_Gym_EventScript_GymGuy
	goto_if_unset FLAG_BADGE05_GET, FuchsiaCity_Gym_EventScript_GymGuy
	msgbox MPFR_EventScript_GiftToxicOrb_Text_Intro
	giveitem ITEM_TOXIC_ORB
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_TOXIC_ORB
	msgbox MPFR_EventScript_GiftToxicOrb_Text_After
	release
	end

MPFR_EventScript_GiftMirrorHerb::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_MIRROR_HERB, SaffronCity_CopycatsHouse_2F_EventScript_Copycat
	msgbox MPFR_EventScript_GiftMirrorHerb_Text_Intro
	giveitem ITEM_MIRROR_HERB
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_MIRROR_HERB
	msgbox MPFR_EventScript_GiftMirrorHerb_Text_After
	release
	end

MPFR_EventScript_GiftUtilityUmbrella::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_UTILITY_UMBRELLA, CinnabarIsland_EventScript_Woman
	msgbox MPFR_EventScript_GiftUtilityUmbrella_Text_Intro
	giveitem ITEM_UTILITY_UMBRELLA
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_UTILITY_UMBRELLA
	msgbox MPFR_EventScript_GiftUtilityUmbrella_Text_After
	release
	end

MPFR_EventScript_GiftFlutes::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_FLUTES, VermilionCity_EventScript_Woman
	goto_if_unset FLAG_BADGE03_GET, VermilionCity_EventScript_Woman
	goto_if_unset FLAG_GOT_HM01, VermilionCity_EventScript_Woman
	msgbox MPFR_EventScript_GiftFlutes_Text_Intro
	giveitem ITEM_BLACK_FLUTE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	giveitem ITEM_WHITE_FLUTE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_FLUTES
	msgbox MPFR_EventScript_GiftFlutes_Text_After
	release
	end

MPFR_EventScript_GiftOvalCharm::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_OVAL_CHARM, Route10_PokemonCenter_1F_EventScript_Aide
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route10_PokemonCenter_1F_EventScript_Aide
	msgbox MPFR_EventScript_GiftOvalCharm_Text_Intro
	giveitem ITEM_OVAL_CHARM
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_OVAL_CHARM
	msgbox MPFR_EventScript_GiftOvalCharm_Text_After
	release
	end

MPFR_EventScript_GiftCatchingCharm::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_CATCHING_CHARM, Route11_EastEntrance_2F_EventScript_Aide
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route11_EastEntrance_2F_EventScript_Aide
	msgbox MPFR_EventScript_GiftCatchingCharm_Text_Intro
	giveitem ITEM_CATCHING_CHARM
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_CATCHING_CHARM
	msgbox MPFR_EventScript_GiftCatchingCharm_Text_After
	release
	end

MPFR_EventScript_GiftExpCharm::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_EXP_CHARM, Route15_WestEntrance_2F_EventScript_Aide
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route15_WestEntrance_2F_EventScript_Aide
	msgbox MPFR_EventScript_GiftExpCharm_Text_Intro
	giveitem ITEM_EXP_CHARM
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_GiftBagFull
	setflag FLAG_MPFR_GOT_EXP_CHARM
	msgbox MPFR_EventScript_GiftExpCharm_Text_After
	release
	end

MPFR_EventScript_GiftBagFull::
	msgbox gText_TooBadBagIsFull
	release
	end

@ Saffron Dojo: the Karate Master hands over a Punching Glove after his battle (called from his script)
MPFR_EventScript_GiftPunchingGlove::
	msgbox MPFR_EventScript_GiftPunchingGlove_Text_Intro
	giveitem ITEM_PUNCHING_GLOVE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_MPFR_GOT_PUNCHING_GLOVE
	return

@ Champion room: Birch hands over the Soul Dew when the Latis start roaming (called from his scene)
MPFR_EventScript_GiftSoulDew::
	msgbox MPFR_EventScript_GiftSoulDew_Text_Intro
	giveitem ITEM_SOUL_DEW
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_MPFR_GOT_SOUL_DEW
	return

MPFR_EventScript_GiftDaycareIncense_Text_Intro::
	.string "Oh, a new face! Let me tell you a\n"
	.string "secret about raising POKéMON.\p"
	.string "Some POKéMON only lay eggs of their\n"
	.string "baby form if a parent holds an\l"
	.string "incense.\p"
	.string "CHANSEY needs a LUCK INCENSE, and\n"
	.string "MR. MIME needs an ODD INCENSE.\p"
	.string "Here, take these two!$"

MPFR_EventScript_GiftDaycareIncense_Text_After::
	.string "SNORLAX with a FULL INCENSE gives\n"
	.string "MUNCHLAX. MARILL with a SEA INCENSE\l"
	.string "gives AZURILL.\p"
	.string "WOBBUFFET: LAX. SUDOWOODO: ROCK.\n"
	.string "ROSELIA: ROSE. MANTINE: WAVE.\l"
	.string "CHIMECHO: PURE.\p"
	.string "I only look after one POKéMON. For\n"
	.string "eggs, take two to the DAY CARE on\l"
	.string "FOUR ISLAND!$"

MPFR_EventScript_GiftRoomService_Text_Intro::
	.string "Room service brought me this by\n"
	.string "mistake. I can't even eat it!\p"
	.string "You battle, right? Take it.$"

MPFR_EventScript_GiftRoomService_Text_After::
	.string "Held in battle, ROOM SERVICE lowers\n"
	.string "Speed when TRICK ROOM starts.$"

MPFR_EventScript_GiftToxicOrb_Text_Intro::
	.string "You beat KOGA! That's poison\n"
	.string "mastery right there!\p"
	.string "Here's a souvenir from his gym!$"

MPFR_EventScript_GiftToxicOrb_Text_After::
	.string "A POKéMON holding a TOXIC ORB gets\n"
	.string "badly poisoned. Pair it with\l"
	.string "POISON HEAL or GUTS!$"

MPFR_EventScript_GiftMirrorHerb_Text_Intro::
	.string "I love copying people! This herb\n"
	.string "copies too!\p"
	.string "Copy me and take it!$"

MPFR_EventScript_GiftMirrorHerb_Text_After::
	.string "MIRROR HERB copies the stat boosts\n"
	.string "your foe gets. Copycat!$"

MPFR_EventScript_GiftUtilityUmbrella_Text_Intro::
	.string "The sun never stops blazing up on\n"
	.string "MT. EMBER. I always carry this!\p"
	.string "I have a spare. Take it!$"

MPFR_EventScript_GiftUtilityUmbrella_Text_After::
	.string "A POKéMON holding a UTILITY\n"
	.string "UMBRELLA ignores sun and rain.$"

MPFR_EventScript_GiftFlutes_Text_Intro::
	.string "You beat LT. SURGE and you can CUT!\n"
	.string "You'll be exploring a lot now.\p"
	.string "These flutes will help you!$"

MPFR_EventScript_GiftFlutes_Text_After::
	.string "Play the BLACK FLUTE to meet fewer\n"
	.string "wild POKéMON, the WHITE FLUTE for\l"
	.string "more. Never used up, and the tune\l"
	.string "ends when you leave the area.$"

MPFR_EventScript_GiftOvalCharm_Text_Intro::
	.string "Congratulations, CHAMPION!\n"
	.string "PROF. OAK asked me to give you this.$"

MPFR_EventScript_GiftOvalCharm_Text_After::
	.string "With the OVAL CHARM, eggs turn up\n"
	.string "at the DAY CARE more often.$"

MPFR_EventScript_GiftCatchingCharm_Text_Intro::
	.string "Congratulations, CHAMPION!\n"
	.string "PROF. OAK asked me to give you this.$"

MPFR_EventScript_GiftCatchingCharm_Text_After::
	.string "The CATCHING CHARM makes critical\n"
	.string "captures happen more often.$"

MPFR_EventScript_GiftExpCharm_Text_Intro::
	.string "Congratulations, CHAMPION!\n"
	.string "PROF. OAK asked me to give you this.$"

MPFR_EventScript_GiftExpCharm_Text_After::
	.string "The EXP. CHARM gives your POKéMON\n"
	.string "more EXP. Points from battles.$"

MPFR_EventScript_GiftPunchingGlove_Text_Intro::
	.string "Your fists are strong! Wear this\n"
	.string "glove and hit even harder!$"

MPFR_EventScript_GiftSoulDew_Text_Intro::
	.string "BIRCH: Oh, and take this SOUL DEW.\n"
	.string "LATIAS and LATIOS grow stronger\l"
	.string "when they hold it.$"
