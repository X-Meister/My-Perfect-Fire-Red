@ MPFR D55: SELECT with 2+ registered items opens this list. A uses, B closes.
@ Field controls are already locked by MpfrUseRegisteredItemsOnField.
MPFR_EventScript_SelectMenu::
	special MpfrSelectMenuPush
	dynmultistack 29, 0, FALSE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, MPFR_EventScript_SelectMenuClose
	special MpfrSelectMenuUse
	end

MPFR_EventScript_SelectMenuClose::
	releaseall
	end
