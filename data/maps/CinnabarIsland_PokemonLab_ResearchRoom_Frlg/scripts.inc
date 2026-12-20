CinnabarIsland_PokemonLab_ResearchRoom_Frlg_MapScripts::
	.byte 0

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor::
	goto EventScript_MetronomeTutor
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_Scientist::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_EeveeCanEvolveIntroThreeMons, MSGBOX_NPC
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_Computer::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_LegendaryBirdEmail, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_AmberPipe::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_AnAmberPipe, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_ResearchRoom_Text_EeveeCanEvolveIntroThreeMons::
	.string "EEVEE could only evolve into three\n"
	.string "kinds of POKéMON.\p"
	.string "But with all these strange changes\n"
	.string "around KANTO, it seems to have\l"
	.string "gained new forms!$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_LegendaryBirdEmail::
	.string "There's an e-mail message.\p"
	.string "… … …\p"
	.string "There are three legendary bird\n"
	.string "POKéMON.\p"
	.string "They are ARTICUNO, ZAPDOS, and\n"
	.string "MOLTRES.\p"
	.string "Their whereabouts are unknown.\p"
	.string "We plan to explore the cavern\n"
	.string "close to CERULEAN.\p"
	.string "From: POKéMON RESEARCH TEAM…$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_AnAmberPipe::
	.string "An amber pipe!$"


@ MPFR (D11): weather researcher gives a Lv30 Castform once.
CinnabarIsland_PokemonLab_ResearchRoom_EventScript_WeatherResearcher::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_CASTFORM, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_WeatherResearcherDone
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_WeatherResearcherIntro
	setvar VAR_TEMP_1, SPECIES_CASTFORM
	givemon SPECIES_CASTFORM, 30
	goto_if_eq VAR_RESULT, 0, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_GetCastformParty
	goto_if_eq VAR_RESULT, 1, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_GetCastformPC
	goto_if_eq VAR_RESULT, 2, Common_EventScript_NoMoreRoomForPokemon
	release
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_GetCastformParty::
	playfanfare MUS_LEVEL_UP
	message CinnabarIsland_PokemonLab_ResearchRoom_Text_ObtainedCastform
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_CASTFORM
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_SetGotCastform
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto CinnabarIsland_PokemonLab_ResearchRoom_EventScript_SetGotCastform
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_GetCastformPC::
	playfanfare MUS_LEVEL_UP
	message CinnabarIsland_PokemonLab_ResearchRoom_Text_ObtainedCastform
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_CASTFORM
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_ResearchRoom_EventScript_CastformToPC
	call Common_EventScript_NameReceivedBoxMon
	goto CinnabarIsland_PokemonLab_ResearchRoom_EventScript_CastformToPC
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_CastformToPC::
	call Common_EventScript_TransferredToPC
	goto CinnabarIsland_PokemonLab_ResearchRoom_EventScript_SetGotCastform
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_SetGotCastform::
	setflag FLAG_MPFR_GOT_CASTFORM
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_WeatherResearcherAfter
	release
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_WeatherResearcherDone::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_WeatherResearcherAfter
	release
	end

CinnabarIsland_PokemonLab_ResearchRoom_Text_WeatherResearcherIntro::
	.string "I study how weather changes\n"
	.string "POKéMON.\p"
	.string "This one changes its own form\n"
	.string "with the sun, rain and hail!\p"
	.string "Since those tremors began, it won't\n"
	.string "settle down here. Please take it\l"
	.string "with you and see the weather!$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_ObtainedCastform::
	.string "{PLAYER} received a CASTFORM!$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_WeatherResearcherAfter::
	.string "CASTFORM's ability is FORECAST.\p"
	.string "Use a move like SUNNY DAY or\n"
	.string "RAIN DANCE and watch it change!$"
