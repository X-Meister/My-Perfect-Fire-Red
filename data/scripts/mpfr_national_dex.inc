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
