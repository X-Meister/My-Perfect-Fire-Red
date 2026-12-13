@ MPFR: the National Pokedex is on from the start (Pokedex plan, confirmed 2026-12-11).

@ VAR_RESULT = TRUE after the first Hall of Fame. Replaces IsNationalPokedexEnabled checks that
@ used the National Dex as the "postgame has started" signal.
MPFR_EventScript_ResultGameClear::
	setvar VAR_RESULT, FALSE
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	setvar VAR_RESULT, TRUE
	return

@ Saves made before this change: upgrade the Pokedex once (called from every Pokemon Center nurse).
MPFR_EventScript_EnsureNationalDex::
	goto_if_unset FLAG_SYS_POKEDEX_GET, Common_EventScript_NopReturn
	specialvar VAR_RESULT, IsNationalPokedexEnabled
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	special EnableNationalPokedex
	return

@ D48: the Shiny Charm replaces the National Dex upgrade after the Elite Four (professors scene in
@ Pallet Town). Saves already past that scene get it from Oak (lab or Pokemon Mansion) once.
MPFR_EventScript_OakGiveShinyCharm::
	checkitem ITEM_SHINY_CHARM
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	msgbox MPFR_Text_OakShinyCharm
	giveitem ITEM_SHINY_CHARM
	return

MPFR_EventScript_OakCatchUpShinyCharm::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	goto_if_lt VAR_MAP_SCENE_PALLET_TOWN_OAK, 3, Common_EventScript_NopReturn
	goto MPFR_EventScript_OakGiveShinyCharm
