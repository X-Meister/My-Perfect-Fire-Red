SSAnne_1F_Corridor_Frlg_MapScripts::
	.byte 0

SSAnne_1F_Corridor_EventScript_WorkerM::
	lock
	faceplayer
	message SSAnne_1F_Corridor_Text_LeStrongSilentType
	waitmessage
	pokemart SSAnne_1F_Corridor_WaiterItems
	msgbox SSAnne_1F_Corridor_Text_WaiterComeAgain
	release
	end

	.align 2
SSAnne_1F_Corridor_WaiterItems::
	.2byte ITEM_RAGE_CANDY_BAR
	.2byte ITEM_OLD_GATEAU
	.2byte ITEM_CASTELIACONE
	.2byte ITEM_LUMIOSE_GALETTE
	.2byte ITEM_BIG_MALASADA
	.2byte ITEM_NONE
	release
	end

SSAnne_1F_Corridor_EventScript_Sailor::
	msgbox SSAnne_1F_Corridor_Text_PassengersAreRestless, MSGBOX_NPC
	end

SSAnne_1F_Corridor_Text_LeStrongSilentType::
	.string "Bonjour!\n"
	.string "I am le waiter on this ship!\p"
	.string "We stock treats from every port\n"
	.string "we visit. Each one heals any\l"
	.string "status problem.\p"
	.string "What would you like?$"

SSAnne_1F_Corridor_Text_WaiterComeAgain::
	.string "Merci! Enjoy le voyage!$"

SSAnne_1F_Corridor_Text_PassengersAreRestless::
	.string "The passengers are restless from\n"
	.string "this long voyage.\p"
	.string "You might be challenged by the\n"
	.string "more bored ones!$"

