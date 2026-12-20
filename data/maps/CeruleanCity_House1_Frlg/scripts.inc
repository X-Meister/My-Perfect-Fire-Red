CeruleanCity_House1_Frlg_MapScripts::
	.byte 0

CeruleanCity_House1_EventScript_BadgeGuy::
	lock
	faceplayer
	msgbox CeruleanCity_House1_Text_BadgesHaveAmazingSecrets
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeAnotherBadge::
	message CeruleanCity_House1_Text_DescribeWhichBadge
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_BADGES
	special ShowScrollableMultichoice
	switch VAR_RESULT
	case 0, CeruleanCity_House1_EventScript_DescribeBoulderBadge
	case 1, CeruleanCity_House1_EventScript_DescribeCascadeBadge
	case 2, CeruleanCity_House1_EventScript_DescribeThunderBadge
	case 3, CeruleanCity_House1_EventScript_DescribeRainbowBadge
	case 4, CeruleanCity_House1_EventScript_DescribeSoulBadge
	case 5, CeruleanCity_House1_EventScript_DescribeMarshBadge
	case 6, CeruleanCity_House1_EventScript_DescribeVolcanoBadge
	case 7, CeruleanCity_House1_EventScript_DescribeEarthBadge
	case 8, CeruleanCity_House1_EventScript_StopDescribingBadges
	case 127, CeruleanCity_House1_EventScript_StopDescribingBadges
	end

CeruleanCity_House1_EventScript_DescribeBoulderBadge::
	specialvar VAR_RESULT, MpfrBadgeBoostsOn
	call_if_eq VAR_RESULT, TRUE, CeruleanCity_House1_EventScript_AttackBoost
	msgbox CeruleanCity_House1_Text_AttackStatFlash
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeCascadeBadge::
	msgbox CeruleanCity_House1_Text_ObeyLv30Cut
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeThunderBadge::
	specialvar VAR_RESULT, MpfrBadgeBoostsOn
	call_if_eq VAR_RESULT, TRUE, CeruleanCity_House1_EventScript_SpeedBoost
	msgbox CeruleanCity_House1_Text_SpeedStatFly
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeRainbowBadge::
	msgbox CeruleanCity_House1_Text_ObeyLv50Strength
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeSoulBadge::
	specialvar VAR_RESULT, MpfrBadgeBoostsOn
	call_if_eq VAR_RESULT, TRUE, CeruleanCity_House1_EventScript_DefenseBoost
	msgbox CeruleanCity_House1_Text_DefenseStatSurf
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeMarshBadge::
	msgbox CeruleanCity_House1_Text_ObeyLv70RockSmash
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeVolcanoBadge::
	specialvar VAR_RESULT, MpfrBadgeBoostsOn
	call_if_eq VAR_RESULT, TRUE, CeruleanCity_House1_EventScript_SpStatsBoost
	msgbox CeruleanCity_House1_Text_SpStatsWaterfall
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_DescribeEarthBadge::
	msgbox CeruleanCity_House1_Text_AllMonsWillObeyYou
	goto CeruleanCity_House1_EventScript_DescribeAnotherBadge
	end

CeruleanCity_House1_EventScript_StopDescribingBadges::
	msgbox CeruleanCity_House1_Text_ComeVisitAnytime
	release
	end

CeruleanCity_House1_Text_BadgesHaveAmazingSecrets::
	.string "Only skilled TRAINERS can collect\n"
	.string "POKéMON BADGES.\p"
	.string "I see you have at least one.\p"
	.string "Those BADGES have amazing secrets,\n"
	.string "did you know?$"

CeruleanCity_House1_Text_DescribeWhichBadge::
	.string "Now then…\p"
	.string "Which of the eight BADGES should\n"
	.string "I describe?$"

CeruleanCity_House1_Text_ComeVisitAnytime::
	.string "Come visit me anytime you wish.$"

CeruleanCity_House1_Text_AttackStatFlash::
	.string "Any POKéMON that could learn FLASH\n"
	.string "can light up dark places. No need\l"
	.string "to teach it!$"

CeruleanCity_House1_Text_ObeyLv30Cut::
	.string "POKéMON up to Lv. 30 will obey you.\p"
	.string "Any POKéMON that could learn CUT\n"
	.string "can clear small trees.$"

CeruleanCity_House1_Text_SpeedStatFly::
	.string "Any POKéMON that could learn FLY\n"
	.string "can fly you to towns you've\l"
	.string "visited.$"

CeruleanCity_House1_Text_ObeyLv50Strength::
	.string "POKéMON up to Lv. 50 will obey you.\p"
	.string "Any that could learn STRENGTH can\n"
	.string "push boulders.$"

CeruleanCity_House1_Text_DefenseStatSurf::
	.string "Any POKéMON that could learn SURF\n"
	.string "can carry you across water.$"

CeruleanCity_House1_Text_ObeyLv70RockSmash::
	.string "POKéMON up to Lv. 70 will obey you.\p"
	.string "Any that could learn ROCK SMASH can\n"
	.string "break rocks.$"

CeruleanCity_House1_Text_SpStatsWaterfall::
	.string "Any POKéMON that could learn\n"
	.string "WATERFALL can climb waterfalls.$"

CeruleanCity_House1_Text_AllMonsWillObeyYou::
	.string "All POKéMON will obey you!$"

CeruleanCity_House1_EventScript_AttackBoost::
	msgbox CeruleanCity_House1_Text_AttackBoost
	return

CeruleanCity_House1_Text_AttackBoost::
	.string "The ATTACK of all your POKéMON\n"
	.string "rises a little.$"

CeruleanCity_House1_EventScript_SpeedBoost::
	msgbox CeruleanCity_House1_Text_SpeedBoost
	return

CeruleanCity_House1_Text_SpeedBoost::
	.string "The SPEED of all your POKéMON rises\n"
	.string "a little.$"

CeruleanCity_House1_EventScript_DefenseBoost::
	msgbox CeruleanCity_House1_Text_DefenseBoost
	return

CeruleanCity_House1_Text_DefenseBoost::
	.string "The DEFENSE of all your POKéMON\n"
	.string "rises a little.$"

CeruleanCity_House1_EventScript_SpStatsBoost::
	msgbox CeruleanCity_House1_Text_SpStatsBoost
	return

CeruleanCity_House1_Text_SpStatsBoost::
	.string "The SP. ATK and SP. DEF of all your\n"
	.string "POKéMON rise a little.$"
