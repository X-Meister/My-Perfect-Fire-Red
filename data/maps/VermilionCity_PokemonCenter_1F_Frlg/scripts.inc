VermilionCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

VermilionCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_VERMILION_CITY
	call VermilionCity_PokemonCenter_1F_EventScript_SetMegaAideVisibility
	end

@ My Perfect Fire Red: Professor Oak's Aide hands out Mega Evolution once the player holds any 3 badges.
VermilionCity_PokemonCenter_1F_EventScript_SetMegaAideVisibility::
	setflag FLAG_MPFR_HIDE_MEGA_AIDE
	specialvar VAR_RESULT, CountPlayerBadges
	goto_if_lt VAR_RESULT, 3, VermilionCity_PokemonCenter_1F_EventScript_SetMegaAideVisibilityEnd
	clearflag FLAG_MPFR_HIDE_MEGA_AIDE
VermilionCity_PokemonCenter_1F_EventScript_SetMegaAideVisibilityEnd::
	return

VermilionCity_PokemonCenter_1F_EventScript_MegaAide::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_RECEIVED_MEGA_RING, VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	msgbox VermilionCity_PokemonCenter_1F_Text_MegaAideIntro, MSGBOX_DEFAULT
	giveitem ITEM_MEGA_RING
	setflag FLAG_MPFR_RECEIVED_MEGA_RING
	closemessage
	call MPFR_EventScript_TremorMedium @ My Perfect Fire Red story: a stronger tremor
	msgbox VermilionCity_PokemonCenter_1F_Text_MegaAideTremor, MSGBOX_DEFAULT
	msgbox VermilionCity_PokemonCenter_1F_Text_MegaAideStarterStone, MSGBOX_DEFAULT
	goto_if_eq VAR_MPFR_STARTER_REGION, 1, VermilionCity_PokemonCenter_1F_EventScript_MegaAideJohto
	goto_if_eq VAR_MPFR_STARTER_REGION, 2, VermilionCity_PokemonCenter_1F_EventScript_MegaAideHoenn
	switch VAR_STARTER_MON
	case 0, VermilionCity_PokemonCenter_1F_EventScript_MegaAideVenusaurite
	case 1, VermilionCity_PokemonCenter_1F_EventScript_MegaAideBlastoisinite
	case 2, VermilionCity_PokemonCenter_1F_EventScript_MegaAideCharizardites
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

@ Johto and Hoenn trios. Typhlosion has no Mega, so Cyndaquil players get its signature Volcanic Core.
VermilionCity_PokemonCenter_1F_EventScript_MegaAideJohto::
	switch VAR_STARTER_MON
	case 0, VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_MEGANIUMITE
	case 1, VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_FERALIGITE
	case 2, VermilionCity_PokemonCenter_1F_EventScript_MegaAideVolcanicCore
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideHoenn::
	switch VAR_STARTER_MON
	case 0, VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_SCEPTILITE
	case 1, VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_SWAMPERTITE
	case 2, VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_BLAZIKENITE
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_MEGANIUMITE::
	giveitem ITEM_MEGANIUMITE
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_FERALIGITE::
	giveitem ITEM_FERALIGITE
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideVolcanicCore::
	msgbox VermilionCity_PokemonCenter_1F_Text_MegaAideNoTyphlosionMega
	giveitem ITEM_VOLCANIC_CORE
	msgbox VermilionCity_PokemonCenter_1F_Text_MegaAideVolcanicCoreHint
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_SCEPTILITE::
	giveitem ITEM_SCEPTILITE
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_SWAMPERTITE::
	giveitem ITEM_SWAMPERTITE
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideGive_BLAZIKENITE::
	giveitem ITEM_BLAZIKENITE
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideVenusaurite::
	giveitem ITEM_VENUSAURITE
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideBlastoisinite::
	giveitem ITEM_BLASTOISINITE
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideCharizardites::
	giveitem ITEM_CHARIZARDITE_X
	giveitem ITEM_CHARIZARDITE_Y
	goto VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter
	end

VermilionCity_PokemonCenter_1F_EventScript_MegaAideAfter::
	msgbox VermilionCity_PokemonCenter_1F_Text_MegaAideExplain, MSGBOX_DEFAULT
	release
	end

VermilionCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

VermilionCity_PokemonCenter_1F_EventScript_Man::
	msgbox VermilionCity_PokemonCenter_1F_Text_PoisonedMonFaintedWhileWalking, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_Hiker::
	msgbox VermilionCity_PokemonCenter_1F_Text_TrainerMonsStrongerThanWild, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox VermilionCity_PokemonCenter_1F_Text_AllMonWeakToSpecificTypes, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_VSSeekerWoman::
	lock
	faceplayer
	goto_if_set FLAG_GOT_VS_SEEKER, VermilionCity_PokemonCenter_1F_EventScript_ExplainVSSeeker
	msgbox VermilionCity_PokemonCenter_1F_Text_UrgeToBattleSomeoneAgain
	setflag FLAG_GOT_VS_SEEKER
	giveitem ITEM_VS_SEEKER
	goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull
	msgbox VermilionCity_PokemonCenter_1F_Text_UseDeviceForRematches
	release
	end

VermilionCity_PokemonCenter_1F_EventScript_ExplainVSSeeker::
	msgbox VermilionCity_PokemonCenter_1F_Text_ExplainVSSeeker
	release
	end

VermilionCity_PokemonCenter_1F_Text_TrainerMonsStrongerThanWild::
	.string "Even if they are the same level,\n"
	.string "POKéMON can have very different\l"
	.string "stats and abilities.\p"
	.string "A POKéMON raised by a TRAINER is\n"
	.string "stronger than one in the wild.$"

VermilionCity_PokemonCenter_1F_Text_PoisonedMonFaintedWhileWalking::
	.string "Poison only hurts in battle now,\n"
	.string "but it still stays until you heal\l"
	.string "it!$"

VermilionCity_PokemonCenter_1F_Text_AllMonWeakToSpecificTypes::
	.string "It is true that a higher-level\n"
	.string "POKéMON will be more powerful…\p"
	.string "But, all POKéMON will have weak\n"
	.string "points against specific types.\p"
	.string "So, there appears to be no\n"
	.string "universally strong POKéMON.$"

VermilionCity_PokemonCenter_1F_Text_UrgeToBattleSomeoneAgain::
	.string "The urge to battle with someone\n"
	.string "you've tangled with before…\p"
	.string "Have you ever had that urge?\n"
	.string "I'm sure you have.\p"
	.string "I wanted to battle certain people\n"
	.string "again over and over, too.\p"
	.string "So, I've been giving these away.\n"
	.string "Please, take one!$"

VermilionCity_PokemonCenter_1F_Text_UseDeviceForRematches::
	.string "Use that device and you'll find\n"
	.string "TRAINERS looking for a rematch.\p"
	.string "You have to charge its battery to\n"
	.string "use it, though.$"

VermilionCity_PokemonCenter_1F_Text_ExplainVSSeeker::
	.string "How do you use the VS SEEKER?\n"
	.string "There's nothing to it.\p"
	.string "Use it like beep-beep-beep, and\n"
	.string "TRAINERS around you will notice.\p"
	.string "If any TRAINER wants a rematch,\n"
	.string "it will let you know immediately.\p"
	.string "Charge its battery and use it\n"
	.string "while you're on a road.$"

VermilionCity_PokemonCenter_1F_Text_MegaAideIntro::
	.string "Ah, {PLAYER}! I'm one of\n"
	.string "PROF. OAK's AIDES.\p"
	.string "Three BADGES already? The PROF.\n"
	.string "said you'd be ready for this.\p"
	.string "It's a MEGA RING. Its KEY STONE\n"
	.string "reacts to MEGA STONES held by\l"
	.string "POKéMON you trust.$"

VermilionCity_PokemonCenter_1F_Text_MegaAideTremor::
	.string "Whoa! That tremor was stronger\n"
	.string "than the usual ones…\p"
	.string "To be honest, that's part of why\n"
	.string "I'm here.\p"
	.string "Bracelets like that MEGA RING and\n"
	.string "strange stones have been turning\l"
	.string "up all over the world lately.\p"
	.string "We've learned that the bracelet\n"
	.string "and certain stones can trigger\l"
	.string "MEGA EVOLUTION.\p"
	.string "But why they're suddenly\n"
	.string "appearing, nobody knows.\p"
	.string "POKéMON can migrate. Bracelets\n"
	.string "and stones don't…$"

VermilionCity_PokemonCenter_1F_Text_MegaAideStarterStone::
	.string "The PROF. also asked me to give\n"
	.string "you a stone for the POKéMON\l"
	.string "you chose in PALLET TOWN.$"

VermilionCity_PokemonCenter_1F_Text_MegaAideExplain::
	.string "Once your partner is fully evolved,\n"
	.string "have it hold its MEGA STONE.\p"
	.string "Then you can MEGA EVOLVE it once\n"
	.string "per battle. Other MEGA STONES are\l"
	.string "hidden all over KANTO!$"

VermilionCity_PokemonCenter_1F_Text_MegaAideNoTyphlosionMega::
	.string "Hmm… TYPHLOSION has no MEGA STONE.\n"
	.string "But the PROF. made this instead!$"

VermilionCity_PokemonCenter_1F_Text_MegaAideVolcanicCoreHint::
	.string "Let TYPHLOSION hold the VOLCANIC\n"
	.string "CORE. In battle, press the MEGA\l"
	.string "button and it powers up, almost\l"
	.string "like a MEGA!\p"
	.string "It counts as your one MEGA for\n"
	.string "that battle, though.\p"
	.string "Oh, and a CHANNELER in LAVENDER's\n"
	.string "POKéMON CENTER knows an old\l"
	.string "legend about QUILAVA.$"
