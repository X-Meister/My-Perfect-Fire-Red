@ My Perfect Fire Red: themed Mega Stone pickups and gifts.
@ Item balls: Pokemon Tower 7F, Safari Zone East/North, Silph Co. 11F, Cerulean Cave B1F.
@ Gifts (show the Pokemon in your party): Fuchsia fisher, Pewter Museum scientist,
@ Viridian Forest bug catcher, Route 1 bird fan. Postgame salesman in Indigo Plateau sells the rest.

MPFR_EventScript_ItemGengarite::
	finditem ITEM_GENGARITE
	end

MPFR_EventScript_ItemKangaskhanite::
	finditem ITEM_KANGASKHANITE
	end

MPFR_EventScript_ItemPinsirite::
	finditem ITEM_PINSIRITE
	end

MPFR_EventScript_ItemAlakazite::
	finditem ITEM_ALAKAZITE
	end

MPFR_EventScript_ItemMewtwoniteX::
	finditem ITEM_MEWTWONITE_X
	end

MPFR_EventScript_ItemMewtwoniteY::
	finditem ITEM_MEWTWONITE_Y
	end

@ ---------------------------------------------------------------- gifts
MPFR_EventScript_GyaradositeFisher::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_GYARADOSITE, MPFR_EventScript_GyaradositeAfter
	msgbox MPFR_Text_GyaradositeIntro
	checkspecies SPECIES_GYARADOS
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_GYARADOSITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_Text_GyaradositeGive
	giveitem ITEM_GYARADOSITE
	setflag FLAG_MPFR_GOT_GYARADOSITE
MPFR_EventScript_GyaradositeAfter::
	msgbox MPFR_Text_GyaradositeAfter
	release
	end

MPFR_EventScript_AerodactyliteScientist::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_AERODACTYLITE, MPFR_EventScript_AerodactyliteAfter
	msgbox MPFR_Text_AerodactyliteIntro
	checkspecies SPECIES_AERODACTYL
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_AERODACTYLITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_Text_AerodactyliteGive
	giveitem ITEM_AERODACTYLITE
	setflag FLAG_MPFR_GOT_AERODACTYLITE
MPFR_EventScript_AerodactyliteAfter::
	msgbox MPFR_Text_AerodactyliteAfter
	release
	end

MPFR_EventScript_BeedrilliteBugCatcher::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_BEEDRILLITE, MPFR_EventScript_BeedrilliteAfter
	msgbox MPFR_Text_BeedrilliteIntro
	checkspecies SPECIES_BEEDRILL
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_BEEDRILLITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_Text_BeedrilliteGive
	giveitem ITEM_BEEDRILLITE
	setflag FLAG_MPFR_GOT_BEEDRILLITE
MPFR_EventScript_BeedrilliteAfter::
	msgbox MPFR_Text_BeedrilliteAfter
	release
	end

MPFR_EventScript_PidgeotiteBirdFan::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_PIDGEOTITE, MPFR_EventScript_PidgeotiteAfter
	msgbox MPFR_Text_PidgeotiteIntro
	checkspecies SPECIES_PIDGEOT
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_PIDGEOTITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_Text_PidgeotiteGive
	giveitem ITEM_PIDGEOTITE
	setflag FLAG_MPFR_GOT_PIDGEOTITE
MPFR_EventScript_PidgeotiteAfter::
	msgbox MPFR_Text_PidgeotiteAfter
	release
	end

MPFR_EventScript_MegaGiftNoMon::
	msgbox MPFR_Text_MegaGiftNoMon
	release
	end

MPFR_EventScript_MegaGiftNoRoom::
	msgbox MPFR_Text_MegaGiftNoRoom
	release
	end

@ ---------------------------------------------------------------- postgame salesman
MPFR_EventScript_MegaStoneSalesmanParadox::
	pokemart MPFR_MegaStoneSalesmanItemsParadox
	msgbox MPFR_Text_MegaSalesmanBye
	release
	end

MPFR_EventScript_MegaStoneSalesman::
	lock
	faceplayer
	msgbox MPFR_Text_MegaSalesmanIntro
	goto_if_ge VAR_MPFR_TRIO_STAGE, 4, MPFR_EventScript_MegaStoneSalesmanParadox
	pokemart MPFR_MegaStoneSalesmanItems
	msgbox MPFR_Text_MegaSalesmanBye
	release
	end

	.align 2
MPFR_MegaStoneSalesmanItems::
	.2byte ITEM_ABSOLITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_AGGRONITE
	.2byte ITEM_ALTARIANITE
	.2byte ITEM_AMPHAROSITE
	.2byte ITEM_BANETTITE
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_CAMERUPTITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_CHIMECHITE
	.2byte ITEM_CLEFABLITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_FROSLASSITE
	.2byte ITEM_GALLADITE
	.2byte ITEM_GARDEVOIRITE
	.2byte ITEM_GLALITITE
	.2byte ITEM_HERACRONITE
	.2byte ITEM_HOUNDOOMINITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_MANECTITE
	.2byte ITEM_MAWILITE
	.2byte ITEM_MEDICHAMITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_RAICHUNITE_X
	.2byte ITEM_RAICHUNITE_Y
	.2byte ITEM_SABLENITE
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_SCIZORITE
	.2byte ITEM_SHARPEDONITE
	.2byte ITEM_SKARMORITE
	.2byte ITEM_SLOWBRONITE
	.2byte ITEM_STARMINITE
	.2byte ITEM_STEELIXITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_VICTREEBELITE
	.2byte ITEM_NONE

	.align 2
@ MPFR item plan: Booster Energy is added once the Paradox story has opened (VAR_MPFR_TRIO_STAGE 4)
MPFR_MegaStoneSalesmanItemsParadox::
	.2byte ITEM_BOOSTER_ENERGY
	.2byte ITEM_ABSOLITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_AGGRONITE
	.2byte ITEM_ALTARIANITE
	.2byte ITEM_AMPHAROSITE
	.2byte ITEM_BANETTITE
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_CAMERUPTITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_CHIMECHITE
	.2byte ITEM_CLEFABLITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_FROSLASSITE
	.2byte ITEM_GALLADITE
	.2byte ITEM_GARDEVOIRITE
	.2byte ITEM_GLALITITE
	.2byte ITEM_HERACRONITE
	.2byte ITEM_HOUNDOOMINITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_MANECTITE
	.2byte ITEM_MAWILITE
	.2byte ITEM_MEDICHAMITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_RAICHUNITE_X
	.2byte ITEM_RAICHUNITE_Y
	.2byte ITEM_SABLENITE
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_SCIZORITE
	.2byte ITEM_SHARPEDONITE
	.2byte ITEM_SKARMORITE
	.2byte ITEM_SLOWBRONITE
	.2byte ITEM_STARMINITE
	.2byte ITEM_STEELIXITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_VICTREEBELITE
	.2byte ITEM_NONE
	release
	end

@ ---------------------------------------------------------------- text
MPFR_Text_GyaradositeIntro::
	.string "I've fished up every GYARADOS in\n"
	.string "these waters, and one of them was\l"
	.string "holding this strange stone.\p"
	.string "Show me a GYARADOS of your own\n"
	.string "and it's yours.$"

MPFR_Text_GyaradositeGive::
	.string "Whoa, what a GYARADOS!\n"
	.string "Here, take the GYARADOSITE!$"

MPFR_Text_GyaradositeAfter::
	.string "A raging GYARADOS that Mega\n"
	.string "Evolves gets even fiercer.\p"
	.string "MOLD BREAKER cuts right through\n"
	.string "the foe's ability!$"

MPFR_Text_AerodactyliteIntro::
	.string "This stone was dug up beside the\n"
	.string "OLD AMBER.\p"
	.string "If you ever revive an AERODACTYL,\n"
	.string "bring it here so I can see it!$"

MPFR_Text_AerodactyliteGive::
	.string "A living AERODACTYL! Incredible!\p"
	.string "The stone belongs with it.\n"
	.string "Please take the AERODACTYLITE.$"

MPFR_Text_AerodactyliteAfter::
	.string "A Mega AERODACTYL is said to be\n"
	.string "what it looked like in its prime.$"

MPFR_Text_BeedrilliteIntro::
	.string "I found a stone in a BEEDRILL\n"
	.string "nest here in the forest!\p"
	.string "I'll give it to a trainer who\n"
	.string "raised a BEEDRILL. Got one?$"

MPFR_Text_BeedrilliteGive::
	.string "Cool, a BEEDRILL!\n"
	.string "The BEEDRILLITE is yours!$"

MPFR_Text_BeedrilliteAfter::
	.string "Mega BEEDRILL is super fast and\n"
	.string "its stingers get even sharper!$"

MPFR_Text_PidgeotiteIntro::
	.string "I watch the bird POKEMON along\n"
	.string "ROUTE 1 every day.\p"
	.string "A PIDGEOT dropped this stone.\n"
	.string "Bring me a PIDGEOT and it's yours!$"

MPFR_Text_PidgeotiteGive::
	.string "What a beautiful PIDGEOT!\n"
	.string "Here's the PIDGEOTITE!$"

MPFR_Text_PidgeotiteAfter::
	.string "Mega PIDGEOT's NO GUARD makes\n"
	.string "HURRICANE never miss!$"

MPFR_Text_MegaGiftNoMon::
	.string "Come back when that POKEMON is\n"
	.string "in your party.$"

MPFR_Text_MegaGiftNoRoom::
	.string "Your BAG is full.\n"
	.string "Make some room first.$"

MPFR_Text_MegaSalesmanIntro::
	.string "Ah, the CHAMPION!\p"
	.string "I've collected Mega Stones from\n"
	.string "every corner of the world.\p"
	.string "A CHAMPION may buy any of them.$"

MPFR_Text_MegaSalesmanBye::
	.string "May your bond grow ever stronger.$"
