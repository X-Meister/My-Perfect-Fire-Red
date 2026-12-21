@ My Perfect Fire Red note 68: facing water with the WATER BIKE in the bag offers a ride instead of Surf
@ (src/field_control_avatar.c GetInteractedWaterScript).
MPFR_EventScript_RideWaterBike::
	lockall
	msgbox MPFR_Text_RideWaterBike, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MPFR_EventScript_RideWaterBikeEnd
	special MpfrMountWaterBike
MPFR_EventScript_RideWaterBikeEnd::
	releaseall
	end

MPFR_Text_RideWaterBike::
	.string "The water is dyed a deep blue…\n"
	.string "Ride the WATER BIKE?$"
