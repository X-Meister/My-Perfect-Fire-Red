VermilionCity_House4_Frlg_MapScripts::
	.byte 0

@ Note 50: the builder's house on the Vermilion lot, built after the Elite Four
VermilionCity_House4_EventScript_Builder::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_BUILDER_MASTER_BALL, VermilionCity_House4_EventScript_BuilderAfter
	msgbox VermilionCity_House4_Text_BuilderIntro
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_House4_EventScript_BagFull
	setflag FLAG_MPFR_GOT_BUILDER_MASTER_BALL
	msgbox VermilionCity_House4_Text_BuilderAfter
	release
	end

VermilionCity_House4_EventScript_BagFull::
	msgbox VermilionCity_House4_Text_BagFull
	release
	end

VermilionCity_House4_EventScript_BuilderAfter::
	msgbox VermilionCity_House4_Text_BuilderAfter
	release
	end

VermilionCity_House4_EventScript_Machop::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOP, CRY_MODE_NORMAL
	msgbox VermilionCity_House4_Text_Machop
	waitmoncry
	release
	end

VermilionCity_House4_Text_BuilderIntro::
	.string "It's done! My MACHOP and I finally\n"
	.string "finished the house.\p"
	.string "All those tremors kept knocking the\n"
	.string "foundation loose, but we never gave\l"
	.string "up.\p"
	.string "You're the CHAMPION now, aren't\n"
	.string "you? I saw you walk past this lot\l"
	.string "every day.\p"
	.string "I found this while digging the\n"
	.string "foundation. A CHAMPION should have\l"
	.string "it!$"

VermilionCity_House4_Text_BuilderAfter::
	.string "A house built on shaky ground is\n"
	.string "still a house. You just have to\l"
	.string "keep at it!$"

VermilionCity_House4_Text_BagFull::
	.string "Your BAG is full. Come back for it\n"
	.string "later!$"

VermilionCity_House4_Text_Machop::
	.string "MACHOP: Guoh! Gogogoh!$"
