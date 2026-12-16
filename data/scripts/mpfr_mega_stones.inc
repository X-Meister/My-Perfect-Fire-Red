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

@ Mega Stone plan (2026-12-16): show-a-Pokemon gifts near where each Pokemon lives
MPFR_EventScript_MegaGiftMawilite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_MAWILITE, MPFR_EventScript_MegaGiftMawiliteAfter
	msgbox MPFR_EventScript_MegaGiftMawilite_Text_Intro
	checkspecies SPECIES_MAWILE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_MAWILITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftMawilite_Text_Give
	giveitem ITEM_MAWILITE
	setflag FLAG_MPFR_GOT_MAWILITE
MPFR_EventScript_MegaGiftMawiliteAfter::
	msgbox MPFR_EventScript_MegaGiftMawilite_Text_After
	release
	end

MPFR_EventScript_MegaGiftClefablite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_CLEFABLITE, MPFR_EventScript_MegaGiftClefabliteAfter
	msgbox MPFR_EventScript_MegaGiftClefablite_Text_Intro
	checkspecies SPECIES_CLEFABLE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_CLEFABLITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftClefablite_Text_Give
	giveitem ITEM_CLEFABLITE
	setflag FLAG_MPFR_GOT_CLEFABLITE
MPFR_EventScript_MegaGiftClefabliteAfter::
	msgbox MPFR_EventScript_MegaGiftClefablite_Text_After
	release
	end

MPFR_EventScript_MegaGiftSlowbronite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_SLOWBRONITE, MPFR_EventScript_MegaGiftSlowbroniteAfter
	msgbox MPFR_EventScript_MegaGiftSlowbronite_Text_Intro
	checkspecies SPECIES_SLOWBRO
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_SLOWBRONITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftSlowbronite_Text_Give
	giveitem ITEM_SLOWBRONITE
	setflag FLAG_MPFR_GOT_SLOWBRONITE
MPFR_EventScript_MegaGiftSlowbroniteAfter::
	msgbox MPFR_EventScript_MegaGiftSlowbronite_Text_After
	release
	end

MPFR_EventScript_MegaGiftVictreebelite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_VICTREEBELITE, MPFR_EventScript_MegaGiftVictreebeliteAfter
	msgbox MPFR_EventScript_MegaGiftVictreebelite_Text_Intro
	checkspecies SPECIES_VICTREEBEL
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_VICTREEBELITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftVictreebelite_Text_Give
	giveitem ITEM_VICTREEBELITE
	setflag FLAG_MPFR_GOT_VICTREEBELITE
MPFR_EventScript_MegaGiftVictreebeliteAfter::
	msgbox MPFR_EventScript_MegaGiftVictreebelite_Text_After
	release
	end

MPFR_EventScript_MegaGiftManectite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_MANECTITE, MPFR_EventScript_MegaGiftManectiteAfter
	msgbox MPFR_EventScript_MegaGiftManectite_Text_Intro
	checkspecies SPECIES_MANECTRIC
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_MANECTITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftManectite_Text_Give
	giveitem ITEM_MANECTITE
	setflag FLAG_MPFR_GOT_MANECTITE
MPFR_EventScript_MegaGiftManectiteAfter::
	msgbox MPFR_EventScript_MegaGiftManectite_Text_After
	release
	end

MPFR_EventScript_MegaGiftAmpharosite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_AMPHAROSITE, MPFR_EventScript_MegaGiftAmpharositeAfter
	msgbox MPFR_EventScript_MegaGiftAmpharosite_Text_Intro
	checkspecies SPECIES_AMPHAROS
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_AMPHAROSITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftAmpharosite_Text_Give
	giveitem ITEM_AMPHAROSITE
	setflag FLAG_MPFR_GOT_AMPHAROSITE
MPFR_EventScript_MegaGiftAmpharositeAfter::
	msgbox MPFR_EventScript_MegaGiftAmpharosite_Text_After
	release
	end

MPFR_EventScript_MegaGiftCameruptite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_CAMERUPTITE, MPFR_EventScript_MegaGiftCameruptiteAfter
	msgbox MPFR_EventScript_MegaGiftCameruptite_Text_Intro
	checkspecies SPECIES_CAMERUPT
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_CAMERUPTITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftCameruptite_Text_Give
	giveitem ITEM_CAMERUPTITE
	setflag FLAG_MPFR_GOT_CAMERUPTITE
MPFR_EventScript_MegaGiftCameruptiteAfter::
	msgbox MPFR_EventScript_MegaGiftCameruptite_Text_After
	release
	end

MPFR_EventScript_MegaGiftSteelixite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_STEELIXITE, MPFR_EventScript_MegaGiftSteelixiteAfter
	msgbox MPFR_EventScript_MegaGiftSteelixite_Text_Intro
	checkspecies SPECIES_STEELIX
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_STEELIXITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftSteelixite_Text_Give
	giveitem ITEM_STEELIXITE
	setflag FLAG_MPFR_GOT_STEELIXITE
MPFR_EventScript_MegaGiftSteelixiteAfter::
	msgbox MPFR_EventScript_MegaGiftSteelixite_Text_After
	release
	end

MPFR_EventScript_MegaGiftSablenite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_SABLENITE, MPFR_EventScript_MegaGiftSableniteAfter
	msgbox MPFR_EventScript_MegaGiftSablenite_Text_Intro
	checkspecies SPECIES_SABLEYE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_SABLENITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftSablenite_Text_Give
	giveitem ITEM_SABLENITE
	setflag FLAG_MPFR_GOT_SABLENITE
MPFR_EventScript_MegaGiftSableniteAfter::
	msgbox MPFR_EventScript_MegaGiftSablenite_Text_After
	release
	end

MPFR_EventScript_MegaGiftAbsolite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_ABSOLITE, MPFR_EventScript_MegaGiftAbsoliteAfter
	msgbox MPFR_EventScript_MegaGiftAbsolite_Text_Intro
	checkspecies SPECIES_ABSOL
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_ABSOLITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftAbsolite_Text_Give
	giveitem ITEM_ABSOLITE
	setflag FLAG_MPFR_GOT_ABSOLITE
MPFR_EventScript_MegaGiftAbsoliteAfter::
	msgbox MPFR_EventScript_MegaGiftAbsolite_Text_After
	release
	end

MPFR_EventScript_MegaGiftBanettite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_BANETTITE, MPFR_EventScript_MegaGiftBanettiteAfter
	msgbox MPFR_EventScript_MegaGiftBanettite_Text_Intro
	checkspecies SPECIES_BANETTE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_BANETTITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftBanettite_Text_Give
	giveitem ITEM_BANETTITE
	setflag FLAG_MPFR_GOT_BANETTITE
MPFR_EventScript_MegaGiftBanettiteAfter::
	msgbox MPFR_EventScript_MegaGiftBanettite_Text_After
	release
	end

MPFR_EventScript_MegaGiftScizorite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_SCIZORITE, FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant
	msgbox MPFR_EventScript_MegaGiftScizorite_Text_Intro
	checkspecies SPECIES_SCIZOR
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant
	checkitemspace ITEM_SCIZORITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftScizorite_Text_Give
	giveitem ITEM_SCIZORITE
	setflag FLAG_MPFR_GOT_SCIZORITE
	msgbox MPFR_EventScript_MegaGiftScizorite_Text_After
	release
	end

MPFR_EventScript_MegaGiftSkarmorite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_SKARMORITE, MPFR_EventScript_MegaGiftSkarmoriteAfter
	msgbox MPFR_EventScript_MegaGiftSkarmorite_Text_Intro
	checkspecies SPECIES_SKARMORY
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_SKARMORITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftSkarmorite_Text_Give
	giveitem ITEM_SKARMORITE
	setflag FLAG_MPFR_GOT_SKARMORITE
MPFR_EventScript_MegaGiftSkarmoriteAfter::
	msgbox MPFR_EventScript_MegaGiftSkarmorite_Text_After
	release
	end

MPFR_EventScript_MegaGiftMedichamite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_MEDICHAMITE, MPFR_EventScript_MegaGiftMedichamiteAfter
	msgbox MPFR_EventScript_MegaGiftMedichamite_Text_Intro
	checkspecies SPECIES_MEDICHAM
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_MEDICHAMITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftMedichamite_Text_Give
	giveitem ITEM_MEDICHAMITE
	setflag FLAG_MPFR_GOT_MEDICHAMITE
MPFR_EventScript_MegaGiftMedichamiteAfter::
	msgbox MPFR_EventScript_MegaGiftMedichamite_Text_After
	release
	end

MPFR_EventScript_MegaGiftRaichunite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_RAICHUNITE, MPFR_EventScript_MegaGiftRaichuniteAfter
	msgbox MPFR_EventScript_MegaGiftRaichunite_Text_Intro
	checkspecies SPECIES_RAICHU
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_RAICHUNITE_X, 2
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftRaichunite_Text_Give
	giveitem ITEM_RAICHUNITE_X
	giveitem ITEM_RAICHUNITE_Y
	setflag FLAG_MPFR_GOT_RAICHUNITE
MPFR_EventScript_MegaGiftRaichuniteAfter::
	msgbox MPFR_EventScript_MegaGiftRaichunite_Text_After
	release
	end

MPFR_EventScript_MegaGiftStarminite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_STARMINITE, MPFR_EventScript_MegaGiftStarminiteAfter
	msgbox MPFR_EventScript_MegaGiftStarminite_Text_Intro
	checkspecies SPECIES_STARMIE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_STARMINITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftStarminite_Text_Give
	giveitem ITEM_STARMINITE
	setflag FLAG_MPFR_GOT_STARMINITE
MPFR_EventScript_MegaGiftStarminiteAfter::
	msgbox MPFR_EventScript_MegaGiftStarminite_Text_After
	release
	end

MPFR_EventScript_MegaGiftSharpedonite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_SHARPEDONITE, MPFR_EventScript_MegaGiftSharpedoniteAfter
	msgbox MPFR_EventScript_MegaGiftSharpedonite_Text_Intro
	checkspecies SPECIES_SHARPEDO
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_SHARPEDONITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftSharpedonite_Text_Give
	giveitem ITEM_SHARPEDONITE
	setflag FLAG_MPFR_GOT_SHARPEDONITE
MPFR_EventScript_MegaGiftSharpedoniteAfter::
	msgbox MPFR_EventScript_MegaGiftSharpedonite_Text_After
	release
	end

MPFR_EventScript_MegaGiftGlalitite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_GLALITITE, MPFR_EventScript_MegaGiftGlalititeAfter
	msgbox MPFR_EventScript_MegaGiftGlalitite_Text_Intro
	checkspecies SPECIES_GLALIE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_GLALITITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftGlalitite_Text_Give
	giveitem ITEM_GLALITITE
	setflag FLAG_MPFR_GOT_GLALITITE
MPFR_EventScript_MegaGiftGlalititeAfter::
	msgbox MPFR_EventScript_MegaGiftGlalitite_Text_After
	release
	end

MPFR_EventScript_MegaGiftFroslassite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_FROSLASSITE, MPFR_EventScript_MegaGiftFroslassiteAfter
	msgbox MPFR_EventScript_MegaGiftFroslassite_Text_Intro
	checkspecies SPECIES_FROSLASS
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_FROSLASSITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftFroslassite_Text_Give
	giveitem ITEM_FROSLASSITE
	setflag FLAG_MPFR_GOT_FROSLASSITE
MPFR_EventScript_MegaGiftFroslassiteAfter::
	msgbox MPFR_EventScript_MegaGiftFroslassite_Text_After
	release
	end

MPFR_EventScript_MegaGiftHoundoominite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_HOUNDOOMINITE, MPFR_EventScript_MegaGiftHoundoominiteAfter
	msgbox MPFR_EventScript_MegaGiftHoundoominite_Text_Intro
	checkspecies SPECIES_HOUNDOOM
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_HOUNDOOMINITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftHoundoominite_Text_Give
	giveitem ITEM_HOUNDOOMINITE
	setflag FLAG_MPFR_GOT_HOUNDOOMINITE
MPFR_EventScript_MegaGiftHoundoominiteAfter::
	msgbox MPFR_EventScript_MegaGiftHoundoominite_Text_After
	release
	end

MPFR_EventScript_MegaGiftAggronite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_AGGRONITE, MPFR_EventScript_MegaGiftAggroniteAfter
	msgbox MPFR_EventScript_MegaGiftAggronite_Text_Intro
	checkspecies SPECIES_AGGRON
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_AGGRONITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftAggronite_Text_Give
	giveitem ITEM_AGGRONITE
	setflag FLAG_MPFR_GOT_AGGRONITE
MPFR_EventScript_MegaGiftAggroniteAfter::
	msgbox MPFR_EventScript_MegaGiftAggronite_Text_After
	release
	end

MPFR_EventScript_MegaGiftAltarianite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_ALTARIANITE, MPFR_EventScript_MegaGiftAltarianiteAfter
	msgbox MPFR_EventScript_MegaGiftAltarianite_Text_Intro
	checkspecies SPECIES_ALTARIA
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_ALTARIANITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftAltarianite_Text_Give
	giveitem ITEM_ALTARIANITE
	setflag FLAG_MPFR_GOT_ALTARIANITE
MPFR_EventScript_MegaGiftAltarianiteAfter::
	msgbox MPFR_EventScript_MegaGiftAltarianite_Text_After
	release
	end

MPFR_EventScript_MegaGiftHeracronite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_HERACRONITE, MPFR_EventScript_MegaGiftHeracroniteAfter
	msgbox MPFR_EventScript_MegaGiftHeracronite_Text_Intro
	checkspecies SPECIES_HERACROSS
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_HERACRONITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftHeracronite_Text_Give
	giveitem ITEM_HERACRONITE
	setflag FLAG_MPFR_GOT_HERACRONITE
MPFR_EventScript_MegaGiftHeracroniteAfter::
	msgbox MPFR_EventScript_MegaGiftHeracronite_Text_After
	release
	end

MPFR_EventScript_MegaGiftGardevoirite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_GARDEVOIRITE, MPFR_EventScript_MegaGiftGardevoiriteAfter
	msgbox MPFR_EventScript_MegaGiftGardevoirite_Text_Intro
	checkspecies SPECIES_GARDEVOIR
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_GARDEVOIRITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftGardevoirite_Text_Give
	giveitem ITEM_GARDEVOIRITE
	setflag FLAG_MPFR_GOT_GARDEVOIRITE
MPFR_EventScript_MegaGiftGardevoiriteAfter::
	msgbox MPFR_EventScript_MegaGiftGardevoirite_Text_After
	release
	end

MPFR_EventScript_MegaGiftGalladite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_GALLADITE, MPFR_EventScript_MegaGiftGalladiteAfter
	msgbox MPFR_EventScript_MegaGiftGalladite_Text_Intro
	checkspecies SPECIES_GALLADE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_GALLADITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftGalladite_Text_Give
	giveitem ITEM_GALLADITE
	setflag FLAG_MPFR_GOT_GALLADITE
MPFR_EventScript_MegaGiftGalladiteAfter::
	msgbox MPFR_EventScript_MegaGiftGalladite_Text_After
	release
	end

MPFR_EventScript_MegaGiftChimechite::
	lock
	faceplayer
	goto_if_set FLAG_MPFR_GOT_CHIMECHITE, MPFR_EventScript_MegaGiftChimechiteAfter
	msgbox MPFR_EventScript_MegaGiftChimechite_Text_Intro
	checkspecies SPECIES_CHIMECHO
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoMon
	checkitemspace ITEM_CHIMECHITE
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_MegaGiftNoRoom
	msgbox MPFR_EventScript_MegaGiftChimechite_Text_Give
	giveitem ITEM_CHIMECHITE
	setflag FLAG_MPFR_GOT_CHIMECHITE
MPFR_EventScript_MegaGiftChimechiteAfter::
	msgbox MPFR_EventScript_MegaGiftChimechite_Text_After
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
@ Mega Stone plan (2026-12-16): only the postgame stones (starters, pseudo-legendaries,
@ legendaries, Absolite Z) plus Volcanic Core, one of each (SOLD OUT once bought, src/shop.c).
@ Gift stones the player missed are not sold here. Booster Energy joins once the Paradox story opens.
MPFR_EventScript_MegaStoneSalesman::
	lock
	faceplayer
	msgbox MPFR_Text_MegaSalesmanIntro
	goto_if_ge VAR_MPFR_TRIO_STAGE, 4, MPFR_EventScript_MegaStoneSalesmanParadox
	pokemart MPFR_MegaStoneSalesmanItems
	msgbox MPFR_Text_MegaSalesmanBye
	release
	end

MPFR_EventScript_MegaStoneSalesmanParadox::
	pokemart MPFR_MegaStoneSalesmanItemsParadox
	msgbox MPFR_Text_MegaSalesmanBye
	release
	end

	.align 2
MPFR_MegaStoneSalesmanItems::
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_VOLCANIC_CORE
	.2byte ITEM_NONE

	.align 2
MPFR_MegaStoneSalesmanItemsParadox::
	.2byte ITEM_BOOSTER_ENERGY
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_VOLCANIC_CORE
	.2byte ITEM_NONE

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
	.string "I've collected the rarest Mega\n"
	.string "Stones from every corner of the\l"
	.string "world. I have just one of each.\p"
	.string "A CHAMPION may buy them.$"

MPFR_Text_MegaSalesmanBye::
	.string "May your bond grow ever stronger.$"

@ Mega Stone plan gift texts
MPFR_EventScript_MegaGiftMawilite_Text_Intro::
	.string "MAWILE hide among the rocks\n"
	.string "along this route. One left\l"
	.string "this stone in its den.\p"
	.string "Show me a MAWILE of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftMawilite_Text_Give::
	.string "What a fine MAWILE!\n"
	.string "Here, take the MAWILITE!$"

MPFR_EventScript_MegaGiftMawilite_Text_After::
	.string "A MAWILE holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftClefablite_Text_Intro::
	.string "The CLEFAIRY of MT. MOON gather\n"
	.string "around strange stones.\l"
	.string "I found this one by their path.\p"
	.string "Show me a CLEFABLE of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftClefablite_Text_Give::
	.string "What a fine CLEFABLE!\n"
	.string "Here, take the CLEFABLITE!$"

MPFR_EventScript_MegaGiftClefablite_Text_After::
	.string "A CLEFABLE holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftSlowbronite_Text_Intro::
	.string "A SLOWBRO I hooked spat this\n"
	.string "out before swimming away.\p"
	.string "Show me a SLOWBRO of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftSlowbronite_Text_Give::
	.string "What a fine SLOWBRO!\n"
	.string "Here, take the SLOWBRONITE!$"

MPFR_EventScript_MegaGiftSlowbronite_Text_After::
	.string "A SLOWBRO holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftVictreebelite_Text_Intro::
	.string "I found this stone inside a\n"
	.string "VICTREEBEL's mouth! Gross!\p"
	.string "Show me a VICTREEBEL of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftVictreebelite_Text_Give::
	.string "What a fine VICTREEBEL!\n"
	.string "Here, take the VICTREEBELITE!$"

MPFR_EventScript_MegaGiftVictreebelite_Text_After::
	.string "A VICTREEBEL holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftManectite_Text_Intro::
	.string "A MANECTRIC ran past me in a\n"
	.string "flash of lightning and dropped\l"
	.string "this stone.\p"
	.string "Show me a MANECTRIC of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftManectite_Text_Give::
	.string "What a fine MANECTRIC!\n"
	.string "Here, take the MANECTITE!$"

MPFR_EventScript_MegaGiftManectite_Text_After::
	.string "A MANECTRIC holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftAmpharosite_Text_Intro::
	.string "An AMPHAROS's tail lit up the\n"
	.string "path, and I found this stone\l"
	.string "glowing right beside it.\p"
	.string "Show me an AMPHAROS of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftAmpharosite_Text_Give::
	.string "What a fine AMPHAROS!\n"
	.string "Here, take the AMPHAROSITE!$"

MPFR_EventScript_MegaGiftAmpharosite_Text_After::
	.string "An AMPHAROS holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftCameruptite_Text_Intro::
	.string "A traveler from a volcano town\n"
	.string "left this stone with me.\p"
	.string "Show me a CAMERUPT of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftCameruptite_Text_Give::
	.string "What a fine CAMERUPT!\n"
	.string "Here, take the CAMERUPTITE!$"

MPFR_EventScript_MegaGiftCameruptite_Text_After::
	.string "A CAMERUPT holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftSteelixite_Text_Intro::
	.string "I dug this stone out of the\n"
	.string "deepest wall in ROCK TUNNEL.\p"
	.string "Show me a STEELIX of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftSteelixite_Text_Give::
	.string "What a fine STEELIX!\n"
	.string "Here, take the STEELIXITE!$"

MPFR_EventScript_MegaGiftSteelixite_Text_After::
	.string "A STEELIX holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftSablenite_Text_Intro::
	.string "Something with gem eyes watched\n"
	.string "me in the dark down here.\l"
	.string "It left this stone behind.\p"
	.string "Show me a SABLEYE of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftSablenite_Text_Give::
	.string "What a fine SABLEYE!\n"
	.string "Here, take the SABLENITE!$"

MPFR_EventScript_MegaGiftSablenite_Text_After::
	.string "A SABLEYE holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftAbsolite_Text_Intro::
	.string "They say ABSOL appear before\n"
	.string "disaster. One left this stone\l"
	.string "by the road.\p"
	.string "Show me an ABSOL of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftAbsolite_Text_Give::
	.string "What a fine ABSOL!\n"
	.string "Here, take the ABSOLITE!$"

MPFR_EventScript_MegaGiftAbsolite_Text_After::
	.string "An ABSOL holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftBanettite_Text_Intro::
	.string "A lost doll's spirit guarded\n"
	.string "this stone at the TOWER.\p"
	.string "Show me a BANETTE of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftBanettite_Text_Give::
	.string "What a fine BANETTE!\n"
	.string "Here, take the BANETTITE!$"

MPFR_EventScript_MegaGiftBanettite_Text_After::
	.string "A BANETTE holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftScizorite_Text_Intro::
	.string "A SCIZOR in the SAFARI ZONE\n"
	.string "guarded this stone.\l"
	.string "Our rangers picked it up.\p"
	.string "Show me a SCIZOR of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftScizorite_Text_Give::
	.string "What a fine SCIZOR!\n"
	.string "Here, take the SCIZORITE!$"

MPFR_EventScript_MegaGiftScizorite_Text_After::
	.string "A SCIZOR holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftSkarmorite_Text_Intro::
	.string "A SKARMORY's steel feather\n"
	.string "fell here with this stone.\p"
	.string "Show me a SKARMORY of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftSkarmorite_Text_Give::
	.string "What a fine SKARMORY!\n"
	.string "Here, take the SKARMORITE!$"

MPFR_EventScript_MegaGiftSkarmorite_Text_After::
	.string "A SKARMORY holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftMedichamite_Text_Intro::
	.string "Our training brings out a\n"
	.string "MEDICHAM's true power.\l"
	.string "Master keeps this stone for it.\p"
	.string "Show me a MEDICHAM of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftMedichamite_Text_Give::
	.string "What a fine MEDICHAM!\n"
	.string "Here, take the MEDICHAMITE!$"

MPFR_EventScript_MegaGiftMedichamite_Text_After::
	.string "A MEDICHAM holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftRaichunite_Text_Intro::
	.string "The RAICHU here soaked up so\n"
	.string "much power that two stones\l"
	.string "formed in the generators!\p"
	.string "Show me a RAICHU of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftRaichunite_Text_Give::
	.string "What a fine RAICHU!\n"
	.string "Take both RAICHUNITE X and Y!$"

MPFR_EventScript_MegaGiftRaichunite_Text_After::
	.string "A RAICHU holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftStarminite_Text_Intro::
	.string "A STARMIE's core shone like\n"
	.string "this stone under the waves.\p"
	.string "Show me a STARMIE of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftStarminite_Text_Give::
	.string "What a fine STARMIE!\n"
	.string "Here, take the STARMINITE!$"

MPFR_EventScript_MegaGiftStarminite_Text_After::
	.string "A STARMIE holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftSharpedonite_Text_Intro::
	.string "A SHARPEDO chased me and\n"
	.string "dropped this from its jaws!\p"
	.string "Show me a SHARPEDO of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftSharpedonite_Text_Give::
	.string "What a fine SHARPEDO!\n"
	.string "Here, take the SHARPEDONITE!$"

MPFR_EventScript_MegaGiftSharpedonite_Text_After::
	.string "A SHARPEDO holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftGlalitite_Text_Intro::
	.string "This stone was frozen in the\n"
	.string "ice where GLALIE sleep.\p"
	.string "Show me a GLALIE of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftGlalitite_Text_Give::
	.string "What a fine GLALIE!\n"
	.string "Here, take the GLALITITE!$"

MPFR_EventScript_MegaGiftGlalitite_Text_After::
	.string "A GLALIE holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftFroslassite_Text_Intro::
	.string "A FROSLASS danced in the cold\n"
	.string "here and left this stone.\p"
	.string "Show me a FROSLASS of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftFroslassite_Text_Give::
	.string "What a fine FROSLASS!\n"
	.string "Here, take the FROSLASSITE!$"

MPFR_EventScript_MegaGiftFroslassite_Text_After::
	.string "A FROSLASS holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftHoundoominite_Text_Intro::
	.string "We study fire-type energy.\n"
	.string "This stone reacts to HOUNDOOM.\p"
	.string "Show me a HOUNDOOM of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftHoundoominite_Text_Give::
	.string "What a fine HOUNDOOM!\n"
	.string "Here, take the HOUNDOOMINITE!$"

MPFR_EventScript_MegaGiftHoundoominite_Text_After::
	.string "A HOUNDOOM holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftAggronite_Text_Intro::
	.string "Mining MT. EMBER, I found\n"
	.string "this stone in iron ore.\p"
	.string "Show me an AGGRON of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftAggronite_Text_Give::
	.string "What a fine AGGRON!\n"
	.string "Here, take the AGGRONITE!$"

MPFR_EventScript_MegaGiftAggronite_Text_After::
	.string "An AGGRON holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftAltarianite_Text_Intro::
	.string "An ALTARIA sang above the\n"
	.string "clouds and this stone fell.\p"
	.string "Show me an ALTARIA of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftAltarianite_Text_Give::
	.string "What a fine ALTARIA!\n"
	.string "Here, take the ALTARIANITE!$"

MPFR_EventScript_MegaGiftAltarianite_Text_After::
	.string "An ALTARIA holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftHeracronite_Text_Intro::
	.string "The HERACROSS here love the\n"
	.string "honey trees. One guarded this.\p"
	.string "Show me a HERACROSS of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftHeracronite_Text_Give::
	.string "What a fine HERACROSS!\n"
	.string "Here, take the HERACRONITE!$"

MPFR_EventScript_MegaGiftHeracronite_Text_After::
	.string "A HERACROSS holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftGardevoirite_Text_Intro::
	.string "A GARDEVOIR once protected me\n"
	.string "by the cape. It left this.\p"
	.string "Show me a GARDEVOIR of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftGardevoirite_Text_Give::
	.string "What a fine GARDEVOIR!\n"
	.string "Here, take the GARDEVOIRITE!$"

MPFR_EventScript_MegaGiftGardevoirite_Text_After::
	.string "A GARDEVOIR holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftGalladite_Text_Intro::
	.string "A GALLADE showed me true\n"
	.string "chivalry. It left this stone.\p"
	.string "Show me a GALLADE of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftGalladite_Text_Give::
	.string "What a fine GALLADE!\n"
	.string "Here, take the GALLADITE!$"

MPFR_EventScript_MegaGiftGalladite_Text_After::
	.string "A GALLADE holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"

MPFR_EventScript_MegaGiftChimechite_Text_Intro::
	.string "The wind chimes on this road\n"
	.string "ring when CHIMECHO are near.\l"
	.string "This stone hung on one.\p"
	.string "Show me a CHIMECHO of your own\n"
	.string "and this stone is yours!$"

MPFR_EventScript_MegaGiftChimechite_Text_Give::
	.string "What a fine CHIMECHO!\n"
	.string "Here, take the CHIMECHITE!$"

MPFR_EventScript_MegaGiftChimechite_Text_After::
	.string "A CHIMECHO holding its stone\n"
	.string "can Mega Evolve in battle\l"
	.string "once you have a MEGA RING.$"
