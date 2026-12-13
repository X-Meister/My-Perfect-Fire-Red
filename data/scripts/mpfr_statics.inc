@ My Perfect Fire Red: postgame static legendaries / Paradox Pokemon (table in src/mpfr_statics.c)
MPFR_EventScript_StaticMon::
	lock
	faceplayer
	special MpfrStaticPreScene
	call_if_eq VAR_RESULT, 1, MPFR_EventScript_MistyScene
	call_if_eq VAR_RESULT, 2, MPFR_EventScript_BlaineScene
	special MpfrSetupStaticBattle
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_StaticMonEnd
	waitse
	playmoncry VAR_0x8004, CRY_MODE_ENCOUNTER
	message Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MPFR_EventScript_StaticMonGone
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MPFR_EventScript_StaticMonGone
MPFR_EventScript_StaticMonEnd:
	release
	end

MPFR_EventScript_StaticMonGone:
	special MpfrMarkStaticDone
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	special MpfrPostStaticScene
	call_if_eq VAR_RESULT, 1, MPFR_EventScript_TrioIntroScene
	call_if_eq VAR_RESULT, 2, MPFR_EventScript_BirchToBirthIsland
	call_if_eq VAR_RESULT, 3, MPFR_EventScript_ParadoxNote
	release
	end

@ ---- Mythical events: the professors meet you at the spot, then the mythical appears ----
MPFR_EventScript_MansionOak::
	lock
	faceplayer
	call MPFR_EventScript_OakCatchUpShinyCharm
	msgbox MPFR_Text_MansionOakIntro
	closemessage
	applymovement LOCALID_MPFR_MANSION_OAK, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	setflag FLAG_MPFR_MEW_EVENT_DONE
	clearflag FLAG_MPFR_STATIC_HIDE
	playse SE_M_DETECT
	addobject LOCALID_MPFR_STATIC_MEW
	waitse
	playmoncry SPECIES_MEW, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	applymovement LOCALID_MPFR_MANSION_OAK, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_MansionOakOutro
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_MANSION_OAK
	setflag FLAG_MPFR_EVENT_PROF_HIDE
	fadescreen FADE_FROM_BLACK
	release
	end

MPFR_EventScript_ForestElm::
	lock
	faceplayer
	msgbox MPFR_Text_ForestElmIntro
	closemessage
	applymovement LOCALID_MPFR_FOREST_ELM, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	setflag FLAG_MPFR_CELEBI_EVENT_DONE
	clearflag FLAG_MPFR_STATIC_HIDE
	playse SE_M_DETECT
	addobject LOCALID_MPFR_STATIC_CELEBI
	waitse
	playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	applymovement LOCALID_MPFR_FOREST_ELM, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_ForestElmOutro
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_FOREST_ELM
	setflag FLAG_MPFR_EVENT_PROF_HIDE
	fadescreen FADE_FROM_BLACK
	release
	end

MPFR_EventScript_MtMoonBirch::
	lock
	faceplayer
	msgbox MPFR_Text_MtMoonBirchIntro
	closemessage
	applymovement LOCALID_MPFR_MTMOON_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 30
	setflag FLAG_MPFR_JIRACHI_EVENT_DONE
	clearflag FLAG_MPFR_STATIC_HIDE
	playse SE_M_DETECT
	addobject LOCALID_MPFR_STATIC_JIRACHI
	waitse
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	applymovement LOCALID_MPFR_MTMOON_BIRCH, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_MtMoonBirchOutro
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_MTMOON_BIRCH
	setflag FLAG_MPFR_EVENT_PROF_HIDE
	fadescreen FADE_FROM_BLACK
	release
	end

MPFR_Text_MansionOakIntro:
	.string "OAK: Ah, {PLAYER}! You came.\p"
	.string "The scientist who lived here kept a\n"
	.string "journal. He wrote of a POKéMON\l"
	.string "found deep in a jungle in GUIANA:\l"
	.string "MEW.\p"
	.string "They say MEW carries the genes of\n"
	.string "every POKéMON. It's the ancestor\l"
	.string "of them all.\p"
	.string "The scientists brought it here and\n"
	.string "made a new POKéMON from its genes.\l"
	.string "That POKéMON was MEWTWO.\p"
	.string "MEW is shy and rarely seen. But I\n"
	.string "believe it comes back to this lab,\l"
	.string "where its child was born.\p"
	.string "With MEWTWO's power stirring in\n"
	.string "CERULEAN CAVE, I think MEW is\l"
	.string "worried about what became of it.\p"
	.string "…{PLAYER}, do you feel that?$"

MPFR_Text_MansionOakOutro:
	.string "OAK: It's MEW! The ancestor of every\n"
	.string "POKéMON, right in front of us!\p"
	.string "This is your moment, {PLAYER}.\n"
	.string "I'll be waiting back at my lab!$"

MPFR_Text_ForestElmIntro:
	.string "ELM: {PLAYER}! Over here!\p"
	.string "In JOHTO we tell of CELEBI, the\n"
	.string "voice of the forest. It travels\l"
	.string "through time to protect old woods.\p"
	.string "Wherever CELEBI appears, the trees\n"
	.string "and grass grow strong and healthy.\p"
	.string "VIRIDIAN FOREST is one of the\n"
	.string "oldest forests in KANTO. Many\l"
	.string "trainers catch their first bug\l"
	.string "POKéMON here.\p"
	.string "So many young trainers passing\n"
	.string "through… I think CELEBI has come\l"
	.string "to watch over the forest and them.\p"
	.string "It's the same in ILEX FOREST back\n"
	.string "home, where it guards a shrine.\p"
	.string "Shh… Listen…$"

MPFR_Text_ForestElmOutro:
	.string "ELM: CELEBI! It answered the\n"
	.string "forest's call!\p"
	.string "Good luck, {PLAYER}. I'll head back\n"
	.string "to PROF. OAK's lab!$"

MPFR_Text_MtMoonBirchIntro:
	.string "BIRCH: Ha ha! You found me!\p"
	.string "Long ago, a meteor fell right here.\n"
	.string "It's why MT. MOON is full of\l"
	.string "MOON STONES.\p"
	.string "In HOENN we tell of JIRACHI. It\n"
	.string "sleeps for a thousand years, then\l"
	.string "wakes for seven days to grant\l"
	.string "wishes.\p"
	.string "JIRACHI is tied to the stars and\n"
	.string "comets that cross the sky.\p"
	.string "I think it rode a falling star down\n"
	.string "to KANTO. Now the energy in these\l"
	.string "MOON STONES is waking it up.\p"
	.string "And maybe the wishes of all the\n"
	.string "trainers in KANTO helped, too!\p"
	.string "Come on, {PLAYER}. Make a wish\n"
	.string "with me!$"

MPFR_Text_MtMoonBirchOutro:
	.string "BIRCH: JIRACHI! Your wish came\n"
	.string "true!\p"
	.string "Go on, show it what you've got!\n"
	.string "I'll see you back at OAK's lab!$"

@ ---- Weather trio quest (user design) ----
MPFR_EventScript_WalkIn::
	addobject VAR_0x8004
	special MpfrPlaceForWalkIn
	call_if_eq VAR_RESULT, 4, MPFR_EventScript_WalkIn_1_0
	call_if_eq VAR_RESULT, 5, MPFR_EventScript_WalkIn_1_1
	call_if_eq VAR_RESULT, 6, MPFR_EventScript_WalkIn_1_2
	call_if_eq VAR_RESULT, 8, MPFR_EventScript_WalkIn_2_0
	call_if_eq VAR_RESULT, 9, MPFR_EventScript_WalkIn_2_1
	call_if_eq VAR_RESULT, 10, MPFR_EventScript_WalkIn_2_2
	call_if_eq VAR_RESULT, 12, MPFR_EventScript_WalkIn_3_0
	call_if_eq VAR_RESULT, 13, MPFR_EventScript_WalkIn_3_1
	call_if_eq VAR_RESULT, 14, MPFR_EventScript_WalkIn_3_2
	call_if_eq VAR_RESULT, 16, MPFR_EventScript_WalkIn_4_0
	call_if_eq VAR_RESULT, 17, MPFR_EventScript_WalkIn_4_1
	call_if_eq VAR_RESULT, 18, MPFR_EventScript_WalkIn_4_2
	return

MPFR_EventScript_WalkIn_1_0:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_1_0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

MPFR_Movement_WalkIn_1_0:
	walk_in_place_faster_up
	step_end

MPFR_EventScript_WalkIn_1_1:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_1_1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

MPFR_Movement_WalkIn_1_1:
	walk_up
	walk_in_place_faster_up
	step_end

MPFR_EventScript_WalkIn_1_2:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_1_2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

MPFR_Movement_WalkIn_1_2:
	walk_up
	walk_up
	walk_in_place_faster_up
	step_end

MPFR_EventScript_WalkIn_2_0:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_2_0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

MPFR_Movement_WalkIn_2_0:
	walk_in_place_faster_down
	step_end

MPFR_EventScript_WalkIn_2_1:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_2_1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

MPFR_Movement_WalkIn_2_1:
	walk_down
	walk_in_place_faster_down
	step_end

MPFR_EventScript_WalkIn_2_2:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_2_2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

MPFR_Movement_WalkIn_2_2:
	walk_down
	walk_down
	walk_in_place_faster_down
	step_end

MPFR_EventScript_WalkIn_3_0:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_3_0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

MPFR_Movement_WalkIn_3_0:
	walk_in_place_faster_right
	step_end

MPFR_EventScript_WalkIn_3_1:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_3_1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

MPFR_Movement_WalkIn_3_1:
	walk_right
	walk_in_place_faster_right
	step_end

MPFR_EventScript_WalkIn_3_2:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_3_2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

MPFR_Movement_WalkIn_3_2:
	walk_right
	walk_right
	walk_in_place_faster_right
	step_end

MPFR_EventScript_WalkIn_4_0:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_4_0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

MPFR_Movement_WalkIn_4_0:
	walk_in_place_faster_left
	step_end

MPFR_EventScript_WalkIn_4_1:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_4_1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

MPFR_Movement_WalkIn_4_1:
	walk_left
	walk_in_place_faster_left
	step_end

MPFR_EventScript_WalkIn_4_2:
	applymovement VAR_0x8004, MPFR_Movement_WalkIn_4_2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

MPFR_Movement_WalkIn_4_2:
	walk_left
	walk_left
	walk_in_place_faster_left
	step_end

MPFR_EventScript_TrioIntroScene::
	setvar VAR_0x8004, LOCALID_MPFR_TRIO_BIRCH
	call MPFR_EventScript_WalkIn
	msgbox MPFR_Text_TrioBirch1
	closemessage
	setvar VAR_0x8004, LOCALID_MPFR_TRIO_OAK
	call MPFR_EventScript_WalkIn
	msgbox MPFR_Text_TrioOak
	closemessage
	setvar VAR_0x8004, LOCALID_MPFR_TRIO_ELM
	call MPFR_EventScript_WalkIn
	msgbox MPFR_Text_TrioElm
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_FacePlayer
	msgbox MPFR_Text_TrioBirch2
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_TRIO_BIRCH
	removeobject LOCALID_MPFR_TRIO_OAK
	removeobject LOCALID_MPFR_TRIO_ELM
	setvar VAR_MPFR_TRIO_STAGE, 1
	fadescreen FADE_FROM_BLACK
	return

MPFR_EventScript_BirchToBirthIsland::
	call MPFR_EventScript_WalkIn
	msgbox MPFR_Text_BirchToBirthIsland
	checkitem ITEM_AURORA_TICKET
	call_if_eq VAR_RESULT, FALSE, MPFR_EventScript_BirchGiveAuroraTicket
	msgbox MPFR_Text_BirchMeetThere
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_0x8004
	setvar VAR_MPFR_TRIO_STAGE, 2
	fadescreen FADE_FROM_BLACK
	return

@ Seafoam Islands B4F: Misty, Team Aqua, Kyogre
@ Vermilion port, back from Birth Island: Great Tusk and Iron Treads cross over, then the
@ professors' "Donphan theory" (user story outline, Act 5). Neither can be caught here
@ (WE_FLAG_NO_CATCHING: balls are knocked away and never used up) and running is blocked.
@ Both flee after the battle and later settle at their statics (Sevault Canyon, Diglett's Cave B1F).
MPFR_EventScript_PortParadoxScene::
	lockall
	call MPFR_EventScript_PortQuake
	msgbox MPFR_Text_PortQuake1
	closemessage
	setvar VAR_0x8004, LOCALID_MPFR_PORT_TUSK
	call MPFR_EventScript_WalkIn
	playmoncry SPECIES_GREAT_TUSK, CRY_MODE_ENCOUNTER
	msgbox MPFR_Text_PortTuskAppears
	waitmoncry
	closemessage
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_GREAT_TUSK, 60
	dowildbattle
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	msgbox MPFR_Text_PortTuskFlees
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_PORT_TUSK
	fadescreen FADE_FROM_BLACK
	call MPFR_EventScript_PortQuake
	msgbox MPFR_Text_PortQuake2
	closemessage
	setvar VAR_0x8004, LOCALID_MPFR_PORT_TREADS
	call MPFR_EventScript_WalkIn
	playmoncry SPECIES_IRON_TREADS, CRY_MODE_ENCOUNTER
	msgbox MPFR_Text_PortTreadsAppears
	waitmoncry
	closemessage
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_IRON_TREADS, 60
	dowildbattle
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	msgbox MPFR_Text_PortTreadsFlees
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_PORT_TREADS
	fadescreen FADE_FROM_BLACK
	setvar VAR_0x8004, LOCALID_MPFR_PORT_BIRCH
	call MPFR_EventScript_WalkIn
	msgbox MPFR_Text_PortBirch1
	closemessage
	setvar VAR_0x8004, LOCALID_MPFR_PORT_OAK
	call MPFR_EventScript_WalkIn
	msgbox MPFR_Text_PortOak1
	closemessage
	setvar VAR_0x8004, LOCALID_MPFR_PORT_ELM
	call MPFR_EventScript_WalkIn
	msgbox MPFR_Text_PortElm1
	closemessage
	msgbox MPFR_Text_PortTheory
	closemessage
	msgbox MPFR_Text_PortConclusion
	closemessage
	setvar VAR_MPFR_TRIO_STAGE, 4
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_PORT_BIRCH
	removeobject LOCALID_MPFR_PORT_OAK
	removeobject LOCALID_MPFR_PORT_ELM
	fadescreen FADE_FROM_BLACK
	releaseall
	end

MPFR_EventScript_PortQuake:
	setvar VAR_0x8004, 4  @ vertical pan
	setvar VAR_0x8005, 4  @ horizontal pan
	setvar VAR_0x8006, 24 @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	return

MPFR_Text_PortQuake1:
	.string "Whoa! The whole port is shaking!\n"
	.string "This is the biggest tremor yet!\p"
	.string "Something is coming!$"

MPFR_Text_PortTuskAppears:
	.string "A POKéMON unlike anything you've\n"
	.string "ever seen!\p"
	.string "It's confused and wild with rage!$"

MPFR_Text_PortTuskFlees:
	.string "The strange POKéMON staggered to\n"
	.string "its feet…\p"
	.string "And it fled before anyone could\n"
	.string "stop it!$"

MPFR_Text_PortQuake2:
	.string "Another tremor!\n"
	.string "Something else is coming through!$"

MPFR_Text_PortTreadsAppears:
	.string "A POKéMON made of metal!\n"
	.string "It's just as agitated as the last!$"

MPFR_Text_PortTreadsFlees:
	.string "The metal POKéMON curled up and\n"
	.string "rolled away at full speed!$"

MPFR_Text_PortBirch1:
	.string "BIRCH: {PLAYER}! Are you all right?\n"
	.string "We saw it all from the harbor!$"

MPFR_Text_PortOak1:
	.string "OAK: Those two POKéMON…\n"
	.string "Did you see their shapes?$"

MPFR_Text_PortElm1:
	.string "ELM: I did. The tusks, the trunk,\n"
	.string "that rolling body…\p"
	.string "They both look unmistakably\n"
	.string "like DONPHAN!$"

MPFR_Text_PortTheory:
	.string "BIRCH: But they're nothing alike!\n"
	.string "One ancient and wild, the other\l"
	.string "made of metal.\p"
	.string "No habitat could shape a DONPHAN\n"
	.string "into both. Adaptation can't\l"
	.string "explain this.\p"
	.string "OAK: Then perhaps we've been\n"
	.string "asking the wrong question.\p"
	.string "We assumed POKéMON were coming\n"
	.string "to KANTO from other regions.\p"
	.string "But maybe the question isn't\n"
	.string "where they're coming from…\p"
	.string "It's what world they come from.\p"
	.string "ELM: Other worlds… overlapping\n"
	.string "with ours?\p"
	.string "OAK: Different worlds, or\n"
	.string "realities, beginning to overlap.\p"
	.string "Are they from the distant past?\n"
	.string "The far future? We can't say.\p"
	.string "But those two could never belong\n"
	.string "to the same history as our\l"
	.string "DONPHAN. And yet, here they are.\p"
	.string "Familiar, yet impossible. They're\n"
	.string "a paradox.\p"
	.string "Until we know more, let's call\n"
	.string "them PARADOX POKéMON.$"

MPFR_Text_PortConclusion:
	.string "BIRCH: If two came through, more\n"
	.string "will follow. Reports will start\l"
	.string "coming in from all over KANTO and\l"
	.string "the SEVII ISLANDS.\p"
	.string "OAK: {PLAYER}, find them and battle\n"
	.string "them. Once they've calmed down,\l"
	.string "you may even catch them.\p"
	.string "Your POKéDEX will send the data\n"
	.string "straight to my LAB.\p"
	.string "ELM: Those two will turn up again\n"
	.string "too, once they settle somewhere.\p"
	.string "OAK: And {PLAYER}… when you're\n"
	.string "ready, we three want to test your\l"
	.string "abilities to the fullest.\p"
	.string "We'll be waiting for you at my\n"
	.string "LAB in PALLET TOWN!$"

MPFR_EventScript_BirchGiveAuroraTicket:
	msgbox MPFR_Text_BirchNoTicket
	giveitem ITEM_AURORA_TICKET
	setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
	setflag FLAG_RECEIVED_AURORA_TICKET
	return

MPFR_EventScript_SeafoamMisty::
	lock
	faceplayer
	call MPFR_EventScript_MistyScene
	release
	end

MPFR_EventScript_MistyScene::
	applymovement LOCALID_MPFR_SEAFOAM_MISTY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_MistyKyogre
	closemessage
	addobject LOCALID_MPFR_SEAFOAM_AQUA_1
	addobject LOCALID_MPFR_SEAFOAM_AQUA_2
	setvar VAR_0x8004, LOCALID_MPFR_SEAFOAM_AQUA_1
	setvar VAR_0x8005, 0
	special MpfrAttachSurfBlob
	setvar VAR_0x8004, LOCALID_MPFR_SEAFOAM_AQUA_2
	setvar VAR_0x8005, 1
	special MpfrAttachSurfBlob
	applymovement LOCALID_MPFR_SEAFOAM_MISTY, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_MPFR_SEAFOAM_AQUA_1, MPFR_Movement_AquaFlee1
	applymovement LOCALID_MPFR_SEAFOAM_AQUA_2, MPFR_Movement_AquaFlee2
	waitmovement LOCALID_MPFR_SEAFOAM_AQUA_2
	special MpfrDetachSurfBlobs
	removeobject LOCALID_MPFR_SEAFOAM_AQUA_1
	removeobject LOCALID_MPFR_SEAFOAM_AQUA_2
	applymovement LOCALID_MPFR_SEAFOAM_MISTY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_MistyChase
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_SEAFOAM_MISTY
	setflag FLAG_MPFR_MISTY_SCENE_DONE
	fadescreen FADE_FROM_BLACK
	return

MPFR_Movement_AquaFlee1:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

MPFR_Movement_AquaFlee2:
	delay_8
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

@ Mt. Ember Ruby Path B5F: Blaine, Team Magma, Groudon
MPFR_EventScript_RubyBlaine::
	lock
	faceplayer
	call MPFR_EventScript_BlaineScene
	release
	end

MPFR_EventScript_BlaineScene::
	applymovement LOCALID_MPFR_RUBY_BLAINE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_BlaineGroudon
	closemessage
	addobject LOCALID_MPFR_RUBY_MAGMA_1
	addobject LOCALID_MPFR_RUBY_MAGMA_2
	applymovement LOCALID_MPFR_RUBY_MAGMA_1, MPFR_Movement_MagmaFlee1
	applymovement LOCALID_MPFR_RUBY_MAGMA_2, MPFR_Movement_MagmaFlee2
	waitmovement LOCALID_MPFR_RUBY_MAGMA_2
	removeobject LOCALID_MPFR_RUBY_MAGMA_1
	removeobject LOCALID_MPFR_RUBY_MAGMA_2
	applymovement LOCALID_MPFR_RUBY_BLAINE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MPFR_Text_BlaineChase
	closemessage
	applymovement LOCALID_MPFR_RUBY_BLAINE, MPFR_Movement_BlaineChase
	waitmovement 0
	removeobject LOCALID_MPFR_RUBY_BLAINE
	setflag FLAG_MPFR_BLAINE_SCENE_DONE
	return

MPFR_Movement_MagmaFlee1:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_right
	set_invisible
	step_end

MPFR_Movement_MagmaFlee2:
	delay_8
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_right
	set_invisible
	step_end

MPFR_Movement_BlaineChase:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	set_invisible
	step_end

@ Birth Island: Birch holds a Pokemon, Rayquaza helps against Deoxys, then wants to battle you
MPFR_EventScript_BirthBirch::
	lock
	faceplayer
	msgbox MPFR_Text_BirthBirchIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_BirthBirchLater
	msgbox MPFR_Text_BirthBirchWhich
	closemessage
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, MPFR_EventScript_BirthBirchLater
	special MpfrLoanRayquaza
	playfanfare MUS_LEVEL_UP
	message MPFR_Text_RayquazaJoined
	waitmessage
	waitfanfare
	msgbox MPFR_Text_BirthBirchGo
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	waitse
	playmoncry SPECIES_DEOXYS, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 10
	special MpfrSetupDeoxysBattle
	special BattleSetup_StartLegendaryBattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MPFR_EventScript_BirthDeoxysRan
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MPFR_EventScript_BirthDeoxysRan
	call_if_eq VAR_RESULT, B_OUTCOME_WON, MPFR_EventScript_BirthDeoxysFlewAway
	setflag FLAG_MPFR_TRIO_DEOXYS_DONE
	setflag FLAG_FOUGHT_DEOXYS
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_BIRTH_DEOXYS_FIGHT
	special MpfrReturnLoan
	fadescreen FADE_FROM_BLACK
	msgbox MPFR_Text_BirthBirchReturned
	msgbox MPFR_Text_BirthBirchFormidable
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MPFR_BIRTH_RAYQUAZA_FIGHT
	removeobject LOCALID_MPFR_BIRTH_BIRCH
	clearflag FLAG_MPFR_STATIC_HIDE
	addobject LOCALID_MPFR_STATIC_RAYQUAZA
	fadescreen FADE_FROM_BLACK
	release
	end

MPFR_EventScript_BirthDeoxysFlewAway:
	setflag FLAG_DEOXYS_FLEW_AWAY
	return

MPFR_EventScript_BirthDeoxysRan:
	special MpfrReturnLoan
	msgbox MPFR_Text_BirthBirchRan
	release
	end

MPFR_EventScript_BirthBirchLater:
	msgbox MPFR_Text_BirthBirchLater
	release
	end

MPFR_EventScript_BirthIslandQuestObjects::
	goto_if_lt VAR_MPFR_TRIO_STAGE, 2, Common_EventScript_NopReturn
	goto_if_set FLAG_MPFR_TRIO_DEOXYS_DONE, Common_EventScript_NopReturn
	setflag FLAG_HIDE_DEOXYS
	setflag FLAG_HIDE_BIRTH_ISLAND_METEORITE
	return

MPFR_Text_TrioBirch1:
	.string "BIRCH: {PLAYER}! You caught\n"
	.string "JIRACHI! Amazing!\p"
	.string "But… something isn't right.\n"
	.string "Can you feel the ground shaking?\p"
	.string "I've seen this before, back in\n"
	.string "HOENN. The rain wouldn't stop,\l"
	.string "and the sun burned the land dry…$"

MPFR_Text_TrioOak:
	.string "OAK: There you are, {PLAYER}!\n"
	.string "BIRCH, you felt it too?\p"
	.string "A storm has been pouring over\n"
	.string "SEAFOAM ISLANDS and it won't stop!\p"
	.string "Fishermen say something enormous\n"
	.string "is in the deepest pool, on the\l"
	.string "bottom floor of SEAFOAM.$"

MPFR_Text_TrioElm:
	.string "ELM: And ONE ISLAND is baking in a\n"
	.string "heat wave!\p"
	.string "The rock at the very bottom of\n"
	.string "MT. EMBER's RUBY PATH is glowing\l"
	.string "red hot!$"

MPFR_Text_TrioBirch2:
	.string "BIRCH: Then it's KYOGRE of the sea\n"
	.string "and GROUDON of the land!\p"
	.string "{PLAYER}, you're the CHAMPION.\n"
	.string "Please calm them down before they\l"
	.string "flood or scorch the islands!$"

MPFR_Text_BirchToBirthIsland:
	.string "BIRCH: You caught both KYOGRE and\n"
	.string "GROUDON! Incredible!\p"
	.string "I kept wondering why RAYQUAZA never\n"
	.string "came down to calm them.\p"
	.string "Now I know! RAYQUAZA is locked in\n"
	.string "battle with DEOXYS on BIRTH ISLAND!\p"
	.string "Take the SEAGALLOP from VERMILION\n"
	.string "with the AURORA TICKET.$"

MPFR_Text_BirchNoTicket:
	.string "You don't have one? Here, take\n"
	.string "mine. I'll ride with the crew.$"

MPFR_Text_BirchMeetThere:
	.string "I'll meet you on BIRTH ISLAND!$"

MPFR_Text_MistyKyogre:
	.string "MISTY: {PLAYER}! Careful!\p"
	.string "KYOGRE is rampaging! It's been\n"
	.string "flooding these caves for days.\p"
	.string "Something has bothered this\n"
	.string "beautiful creature…$"

MPFR_Text_MistyChase:
	.string "MISTY: Those were TEAM AQUA!\n"
	.string "They must have stirred it up!\p"
	.string "I'm going after them! {PLAYER},\n"
	.string "you calm KYOGRE down!$"

MPFR_Text_BlaineGroudon:
	.string "BLAINE: Hah! {PLAYER}! Stay back!\p"
	.string "GROUDON is raging. Something has\n"
	.string "made this magnificent creature\l"
	.string "upset!$"

MPFR_Text_BlaineChase:
	.string "BLAINE: TEAM MAGMA! So they're the\n"
	.string "ones who riled it up!\p"
	.string "I'll chase them down! {PLAYER},\n"
	.string "take care of GROUDON!$"

MPFR_Text_BirthBirchIntro:
	.string "BIRCH: {PLAYER}! Look up there!\p"
	.string "RAYQUAZA and DEOXYS have been\n"
	.string "fighting for days. RAYQUAZA is\l"
	.string "worn out!\p"
	.string "Let me hold one of your POKéMON.\n"
	.string "RAYQUAZA will take its place and\l"
	.string "fight DEOXYS with you!\p"
	.string "Are you ready?$"

MPFR_Text_BirthBirchWhich:
	.string "Which POKéMON should I hold?$"

MPFR_Text_RayquazaJoined:
	.string "RAYQUAZA joined your team!$"

MPFR_Text_BirthBirchGo:
	.string "BIRCH: Now go! Stop DEOXYS!$"

MPFR_Text_BirthBirchReturned:
	.string "BIRCH gave your POKéMON back.$"

MPFR_Text_BirthBirchFormidable:
	.string "BIRCH: You did it!\p"
	.string "RAYQUAZA watched how you fought.\n"
	.string "It found you formidable!\p"
	.string "It wants to battle you now,\n"
	.string "one on one! Good luck, {PLAYER}!$"

MPFR_Text_BirthBirchRan:
	.string "BIRCH: DEOXYS is still here.\n"
	.string "Here's your POKéMON back.\p"
	.string "Talk to me when you want to\n"
	.string "try again!$"

MPFR_Text_BirthBirchLater:
	.string "BIRCH: Talk to me when you're\n"
	.string "ready!$"


@ One Island Pokemon Center: Hyper Trainer (Bottle Caps from Celio)
MPFR_EventScript_HyperTrainer::
	lock
	faceplayer
	msgbox MPFR_Text_HyperIntro
	checkitem ITEM_GOLD_BOTTLE_CAP
	copyvar VAR_0x8006, VAR_RESULT
	checkitem ITEM_BOTTLE_CAP
	copyvar VAR_0x8007, VAR_RESULT
	goto_if_ne VAR_0x8006, FALSE, MPFR_EventScript_HyperHasCaps
	goto_if_ne VAR_0x8007, FALSE, MPFR_EventScript_HyperHasCaps
	msgbox MPFR_Text_HyperNoCaps
	release
	end

MPFR_EventScript_HyperHasCaps:
	msgbox MPFR_Text_HyperWhich
	closemessage
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, MPFR_EventScript_HyperBye
	special MpfrHyperTrainCheck
	goto_if_eq VAR_RESULT, 1, MPFR_EventScript_HyperBye
	goto_if_eq VAR_RESULT, 2, MPFR_EventScript_HyperTooLow
	goto_if_eq VAR_RESULT, 3, MPFR_EventScript_HyperMaxed
	goto_if_eq VAR_0x8006, FALSE, MPFR_EventScript_HyperPickStat
	msgbox MPFR_Text_HyperUseGold, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_HyperPickStatIfCaps
	setvar VAR_0x8005, NUM_STATS
	special MpfrHyperTrainStat
	removeitem ITEM_GOLD_BOTTLE_CAP
	goto MPFR_EventScript_HyperDone

MPFR_EventScript_HyperPickStatIfCaps:
	goto_if_eq VAR_0x8007, FALSE, MPFR_EventScript_HyperBye
MPFR_EventScript_HyperPickStat:
	msgbox MPFR_Text_HyperWhichStat
	dynmultichoice 0, 0, TRUE, 7, 0, DYN_MULTICHOICE_CB_NONE, MPFR_Text_StatHP, MPFR_Text_StatAtk, MPFR_Text_StatDef, MPFR_Text_StatSpe, MPFR_Text_StatSpA, MPFR_Text_StatSpD, MPFR_Text_StatCancel
	goto_if_ge VAR_RESULT, NUM_STATS, MPFR_EventScript_HyperBye
	copyvar VAR_0x8005, VAR_RESULT
	special MpfrHyperTrainStat
	goto_if_eq VAR_RESULT, FALSE, MPFR_EventScript_HyperStatMaxed
	removeitem ITEM_BOTTLE_CAP
MPFR_EventScript_HyperDone:
	playfanfare MUS_LEVEL_UP
	msgbox MPFR_Text_HyperDone
	waitfanfare
	release
	end

MPFR_EventScript_HyperStatMaxed:
	msgbox MPFR_Text_HyperStatMaxed
	release
	end

MPFR_EventScript_HyperTooLow:
	msgbox MPFR_Text_HyperTooLow
	release
	end

MPFR_EventScript_HyperMaxed:
	msgbox MPFR_Text_HyperMaxed
	release
	end

MPFR_EventScript_HyperBye:
	msgbox MPFR_Text_HyperBye
	release
	end

MPFR_Text_HyperIntro:
	.string "I'm the HYPER TRAINER!\p"
	.string "Bring me BOTTLE CAPS and I'll\n"
	.string "train a POKéMON of Lv. 50 or\l"
	.string "higher to its very limit!$"

MPFR_Text_HyperNoCaps:
	.string "No BOTTLE CAPS? Then come back\n"
	.string "when you've found some!$"

MPFR_Text_HyperWhich:
	.string "Which POKéMON should I train?$"

MPFR_Text_HyperUseGold:
	.string "Use a GOLD BOTTLE CAP to max\n"
	.string "out every stat at once?$"

MPFR_Text_HyperWhichStat:
	.string "Which stat should I max out?$"

MPFR_Text_HyperDone:
	.string "Hyper Training complete!\n"
	.string "Your POKéMON is at its peak!$"

MPFR_Text_HyperStatMaxed:
	.string "That stat is already at its\n"
	.string "peak. Nothing to train there!$"

MPFR_Text_HyperTooLow:
	.string "That POKéMON needs to be at least\n"
	.string "Lv. 50 first!$"

MPFR_Text_HyperMaxed:
	.string "Every stat of that POKéMON is\n"
	.string "already at its peak!$"

MPFR_Text_HyperBye:
	.string "Come back anytime!$"

MPFR_Text_StatHP:
	.string "HP$"
MPFR_Text_StatAtk:
	.string "ATTACK$"
MPFR_Text_StatDef:
	.string "DEFENSE$"
MPFR_Text_StatSpe:
	.string "SPEED$"
MPFR_Text_StatSpA:
	.string "SP. ATK$"
MPFR_Text_StatSpD:
	.string "SP. DEF$"
MPFR_Text_StatCancel:
	.string "CANCEL$"
