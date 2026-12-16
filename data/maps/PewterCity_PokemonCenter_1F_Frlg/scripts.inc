PewterCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PewterCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

PewterCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_PEWTER_CITY
	end

PewterCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

PewterCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox PewterCity_PokemonCenter_1F_Text_TeamRocketMtMoonImOnPhone, MSGBOX_NPC
	end

PewterCity_PokemonCenter_1F_EventScript_Jigglypuff::
	lock
	faceplayer
	fadeoutbgm 0
	playbgm MUS_RG_JIGGLYPUFF, 0
	message PewterCity_PokemonCenter_1F_Text_Jigglypuff
	waitmessage
	delay 455
	playbgm MUS_POKE_CENTER, 1
	release
	end

PewterCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox PewterCity_PokemonCenter_1F_Text_WhenJiggylypuffSingsMonsGetDrowsy, MSGBOX_NPC
	end

PewterCity_PokemonCenter_1F_EventScript_GBAKid1::
	lock
	msgbox PewterCity_PokemonCenter_1F_Text_TradingMyClefairyForPikachu
	release
	end

PewterCity_PokemonCenter_1F_EventScript_GBAKid2::
	msgbox PewterCity_PokemonCenter_1F_Text_TradingPikachuWithKid, MSGBOX_NPC
	end

PewterCity_PokemonCenter_1F_Text_TeamRocketMtMoonImOnPhone::
	.string "What!?\p"
	.string "TEAM ROCKET is at MT. MOON?\n"
	.string "Huh?\p"
	.string "I'm on the phone!\n"
	.string "Scram!$"

PewterCity_PokemonCenter_1F_Text_Jigglypuff::
	.string "JIGGLYPUFF: Puu pupuu!$"

PewterCity_PokemonCenter_1F_Text_WhenJiggylypuffSingsMonsGetDrowsy::
	.string "Yawn!\p"
	.string "When JIGGLYPUFF sings, POKéMON get\n"
	.string "drowsy…\p"
	.string "…Me, too…\n"
	.string "Snore…$"

PewterCity_PokemonCenter_1F_Text_TradingMyClefairyForPikachu::
	.string "I really want a PIKACHU, so I'm\n"
	.string "trading my CLEFAIRY for one.$"

PewterCity_PokemonCenter_1F_Text_TradingPikachuWithKid::
	.string "I'm trading POKéMON with that kid\n"
	.string "there.\p"
	.string "I had two PIKACHU, so I figured\n"
	.string "I might as well trade one.$"

@ MPFR: Professor Elm's aide gives one Togepi egg after the Boulder Badge.
PewterCity_PokemonCenter_1F_EventScript_ElmAide::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_ELM_EGG, PewterCity_PokemonCenter_1F_EventScript_ElmAideAfter
	goto_if_unset FLAG_BADGE01_GET, PewterCity_PokemonCenter_1F_EventScript_ElmAideNoBadge
	msgbox PewterCity_PokemonCenter_1F_Text_ElmAideOffer
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PewterCity_PokemonCenter_1F_EventScript_ElmAideNoRoom
	setflag FLAG_MPFR_GOT_ELM_EGG
	giveegg SPECIES_TOGEPI
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_LEVEL_UP
	message PewterCity_PokemonCenter_1F_Text_ReceivedEggFromAide
	waitfanfare
	waitmessage
	call EventScript_RestorePrevTextColor
PewterCity_PokemonCenter_1F_EventScript_ElmAideAfter::
	msgbox PewterCity_PokemonCenter_1F_Text_ElmAideAfter
	release
	end

PewterCity_PokemonCenter_1F_EventScript_ElmAideNoBadge::
	msgbox PewterCity_PokemonCenter_1F_Text_ElmAideNoBadge
	release
	end

PewterCity_PokemonCenter_1F_EventScript_ElmAideNoRoom::
	msgbox PewterCity_PokemonCenter_1F_Text_ElmAideNoRoom
	release
	end

PewterCity_PokemonCenter_1F_Text_ElmAideNoBadge::
	.string "I'm an AIDE to PROF. ELM from\n"
	.string "the JOHTO region.\p"
	.string "He sent me here with something\n"
	.string "for a promising TRAINER.\p"
	.string "Show me the BOULDERBADGE and\n"
	.string "I'll know that it's you.$"

PewterCity_PokemonCenter_1F_Text_ElmAideOffer::
	.string "I'm an AIDE to PROF. ELM from\n"
	.string "the JOHTO region.\p"
	.string "That's the BOULDERBADGE!\n"
	.string "Then you're the one I waited for.\p"
	.string "PROF. ELM studies POKéMON EGGS.\n"
	.string "He wants you to raise this one.$"

PewterCity_PokemonCenter_1F_Text_ReceivedEggFromAide::
	.string "{PLAYER} received an EGG\n"
	.string "from ELM's AIDE!$"

PewterCity_PokemonCenter_1F_Text_ElmAideNoRoom::
	.string "Oh, your party is full.\p"
	.string "Make room for the EGG and\n"
	.string "come talk to me again.$"

PewterCity_PokemonCenter_1F_Text_ElmAideAfter::
	.string "Keep the EGG with you as you walk.\n"
	.string "It will hatch before long.\p"
	.string "The POKéMON inside loves a kind\n"
	.string "TRAINER. Take good care of it!$"
