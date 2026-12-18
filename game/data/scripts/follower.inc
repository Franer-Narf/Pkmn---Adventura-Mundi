gText_FollowerLovesYou::
	.string "{STR_VAR_1} is regarding you with\nadoration!$"

gText_FollowerLostInThought::
	.string "{STR_VAR_1} seems lost in thought.$"

gText_FollowerDefault::
	.string "ERROR 404: Script not found.$"

EventScript_Follower::
	lock
	getfolloweraction
EventScript_FollowerEnd::
	waitfieldeffect FLDEFF_EMOTE
	waitmoncry
	release
	end

EventScript_FollowerLovesYou::
	applymovement VAR_LAST_TALKED, ContestHall_Movement_Heart
	waitmovement VAR_LAST_TALKED
	waitmoncry
	msgbox gText_FollowerLovesYou, MSGBOX_DEFAULT
	return

@ Message address must be loaded into bank 0
EventScript_FollowerGeneric:: @ similar to Std_MsgboxDefault
	faceplayer
EventScript_FollowerGenericSkipFace:
	waitfieldeffect FLDEFF_EMOTE
	message 0x0
	waitmessage
	waitbuttonpress
	return

EventScript_FollowerJump::
	faceplayer
	applymovement VAR_LAST_TALKED, FollowerSplashMovement
	waitmovement VAR_LAST_TALKED
	waitfieldeffect FLDEFF_EMOTE
	message 0x0
	waitmessage
	waitbuttonpress
	return

EnterPokeballMovement::
	enter_pokeball
	step_end

@ Movement scripts below, movements are defined in movement.inc

FollowerSplashMovement::
	jump_in_place_down
	delay_4
	jump_in_place_down
	face_player
	step_end

FollowerShiverVerticalMovement:
	lock_facing_direction
	slide_left
	slide_right
	slide_right
	slide_left
	unlock_facing_direction
	step_end

FollowerShiverHorizontalMovement:
	lock_facing_direction
	slide_up
	slide_down
	slide_down
	slide_up
	unlock_facing_direction
	step_end

FollowerShiverInPlaceMovement:
	lock_facing_direction
	walk_in_place_fast_down
	walk_in_place_fast_down
	unlock_facing_direction
	step_end

FollowerNostalgiaMovement:
	face_away_player
	lock_facing_direction
	jump_in_place_down
	jump_in_place_down
	jump_in_place_down
	unlock_facing_direction
	face_player
	lock_facing_direction
	jump_in_place_down
	unlock_facing_direction
	step_end

FollowerSkippingMovement:
	lock_facing_direction
	jump_in_place_down
	delay_4
	jump_in_place_down
	unlock_facing_direction
	step_end

FollowerJumpOnPlayerNorth:
	jump_up
	delay_4
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	step_end

FollowerJumpOnPlayerSouth:
	jump_down
	delay_4
	lock_facing_direction
	walk_fast_up
	unlock_facing_direction
	step_end

FollowerJumpOnPlayerEast:
	jump_right
	delay_4
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	step_end

FollowerJumpOnPlayerWest:
	jump_left
	delay_4
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

FollowerCuddlingNorth:
	face_left
	lock_facing_direction
	walk_up
	walk_in_place_left
	walk_in_place_left
	unlock_facing_direction
	walk_down
	face_player
	step_end

FollowerCuddlingSouth:
	face_right
	lock_facing_direction
	walk_down
	walk_in_place_right
	walk_in_place_right
	unlock_facing_direction
	walk_up
	face_player
	step_end

FollowerCuddlingEast:
	face_down
	lock_facing_direction
	walk_right
	walk_in_place_down
	walk_in_place_down
	unlock_facing_direction
	walk_left
	face_player
	step_end

FollowerCuddlingWest:
	face_down
	lock_facing_direction
	walk_left
	walk_in_place_down
	walk_in_place_down
	unlock_facing_direction
	walk_right
	face_player
	step_end

FollowerGetCloserNorth:
	walk_up
	delay_16
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

FollowerGetCloserSouth:
	walk_down
	delay_16
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

FollowerGetCloserEast:
	walk_right
	delay_16
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

FollowerGetCloserWest:
	walk_left
	delay_16
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

FollowerPokeNorth:
	walk_faster_up
	delay_8
	lock_facing_direction
	walk_faster_down
	delay_4
	walk_faster_up
	delay_4
	walk_faster_down
	unlock_facing_direction
	step_end

FollowerPokeSouth:
	walk_faster_down
	delay_8
	lock_facing_direction
	walk_faster_up
	delay_4
	walk_faster_down
	delay_4
	walk_faster_up
	unlock_facing_direction
	step_end

FollowerPokeEast:
	walk_faster_right
	delay_8
	lock_facing_direction
	walk_faster_left
	delay_4
	walk_faster_right
	delay_4
	walk_faster_left
	unlock_facing_direction
	step_end

FollowerPokeWest:
	walk_faster_left
	delay_8
	lock_facing_direction
	walk_faster_right
	delay_4
	walk_faster_left
	delay_4
	walk_faster_right
	unlock_facing_direction
	step_end

FollowerLookAround:
	face_away_player
	delay_16
	delay_16
	face_left
	delay_16
	delay_16
	face_up
	delay_16
	delay_16
	face_down
	delay_16
	delay_16
	step_end

FollowerLookAway:
	face_away_player
	delay_16
	delay_16
	step_end

FollowerLookAwayBark:
	face_away_player
	lock_facing_direction
	jump_in_place_down
	jump_in_place_down
	unlock_facing_direction
	step_end

FollowerLookAwayPokeG:
	face_away_player
	lock_facing_direction
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	unlock_facing_direction
	step_end

FollowerPokeGround:
	lock_facing_direction
	walk_in_place_down
	walk_in_place_down
	walk_in_place_down
	unlock_facing_direction
	step_end

FollowerStartled:
	face_away_player
	lock_facing_direction
	jump_in_place_down
	unlock_facing_direction
	face_player
	step_end

FollowerHopFast:
	jump_in_place_up
	jump_in_place_down
	jump_in_place_left
	jump_in_place_right
	face_player
	step_end

FollowerDizzy:
	walk_in_place_left
	walk_in_place_fast_right
	walk_in_place_slow_up
	walk_in_place_fast_down
	delay_4
	face_away_player
	step_end

FollowerLookAroundScared:
	face_up
	delay_16
	face_down
	delay_16
	face_left
	delay_16
	face_right
	delay_16
	face_up
	delay_16
	face_down
	delay_16
	face_left
	delay_16
	face_right
	delay_16
	face_player
	step_end

FollowerDance:
	lock_facing_direction
	jump_in_place_up
	unlock_facing_direction
	walk_in_place_fast_up
	walk_in_place_fast_left
	walk_in_place_fast_down
	walk_in_place_fast_right
	walk_in_place_fast_up
	walk_in_place_fast_left
	walk_in_place_fast_down
	walk_in_place_fast_right
	jump_in_place_up
	jump_in_place_down
	jump_in_place_up
	face_player
	step_end

@ Movement scripts

EventScript_FollowerIsShivering::
	faceplayer
	compare VAR_FACING, DIR_NORTH
	call_if_eq ShiverVertical
	compare VAR_FACING, DIR_SOUTH
	call_if_eq ShiverVertical
	compare VAR_FACING, DIR_WEST
	call_if_eq ShiverHorizontal
	compare VAR_FACING, DIR_EAST
	call_if_eq ShiverHorizontal
	goto EventScript_FollowerGeneric

ShiverVertical:
	applymovement VAR_LAST_TALKED, FollowerShiverVerticalMovement
	waitmovement VAR_LAST_TALKED
	return

ShiverHorizontal:
	applymovement VAR_LAST_TALKED, FollowerShiverHorizontalMovement
	waitmovement VAR_LAST_TALKED
	return

EventScript_GardenPokemonShivering::
	faceplayer
	applymovement VAR_LAST_TALKED, FollowerShiverInPlaceMovement
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGeneric

EventScript_FollowerNostalgia::
	applymovement VAR_LAST_TALKED, FollowerNostalgiaMovement
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGeneric

EventScript_FollowerHopping::
	faceplayer
	applymovement VAR_LAST_TALKED, FollowerSkippingMovement
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGeneric

JumpOnN:
	applymovement VAR_LAST_TALKED, FollowerJumpOnPlayerNorth
	waitmovement VAR_LAST_TALKED
	return

JumpOnS:
	applymovement VAR_LAST_TALKED, FollowerJumpOnPlayerSouth
	waitmovement VAR_LAST_TALKED
	return

JumpOnE:
	applymovement VAR_LAST_TALKED, FollowerJumpOnPlayerEast
	waitmovement VAR_LAST_TALKED
	return

JumpOnW:
	applymovement VAR_LAST_TALKED, FollowerJumpOnPlayerWest
	waitmovement VAR_LAST_TALKED
	return

EventScript_FollowerJumpOnPlayer::
	faceplayer
	compare VAR_FACING, DIR_NORTH
	call_if_eq JumpOnS
	compare VAR_FACING, DIR_SOUTH
	call_if_eq JumpOnN
	compare VAR_FACING, DIR_WEST
	call_if_eq JumpOnE
	compare VAR_FACING, DIR_EAST
	call_if_eq JumpOnW
	goto EventScript_FollowerGeneric

CuddleN:
	applymovement VAR_LAST_TALKED, FollowerCuddlingNorth
	waitmovement VAR_LAST_TALKED
	return

CuddleS:
	applymovement VAR_LAST_TALKED, FollowerCuddlingSouth
	waitmovement VAR_LAST_TALKED
	return

CuddleE:
	applymovement VAR_LAST_TALKED, FollowerCuddlingEast
	waitmovement VAR_LAST_TALKED
	return

CuddleW:
	applymovement VAR_LAST_TALKED, FollowerCuddlingWest
	waitmovement VAR_LAST_TALKED
	return

EventScript_FollowerCuddling:: @ similar to Std_MsgboxDefault
	faceplayer
	compare VAR_FACING, DIR_NORTH
	call_if_eq CuddleS
	compare VAR_FACING, DIR_SOUTH
	call_if_eq CuddleN
	compare VAR_FACING, DIR_WEST
	call_if_eq CuddleE
	compare VAR_FACING, DIR_EAST
	call_if_eq CuddleW
	goto EventScript_FollowerGeneric

ShCuddleN:
	applymovement VAR_LAST_TALKED FollowerShiverVerticalMovement
	waitmovement VAR_LAST_TALKED
	applymovement VAR_LAST_TALKED FollowerCuddlingNorth
	waitmovement VAR_LAST_TALKED
	return

ShCuddleS:
	applymovement VAR_LAST_TALKED FollowerShiverVerticalMovement
	waitmovement VAR_LAST_TALKED
	applymovement VAR_LAST_TALKED FollowerCuddlingSouth
	waitmovement VAR_LAST_TALKED
	return

ShCuddleE:
	applymovement VAR_LAST_TALKED FollowerShiverHorizontalMovement
	waitmovement VAR_LAST_TALKED
	applymovement VAR_LAST_TALKED FollowerCuddlingEast
	waitmovement VAR_LAST_TALKED
	return

ShCuddleW:
	applymovement VAR_LAST_TALKED FollowerShiverHorizontalMovement
	waitmovement VAR_LAST_TALKED
	applymovement VAR_LAST_TALKED FollowerCuddlingWest
	waitmovement VAR_LAST_TALKED
	return

EventScript_FollowerShiverCuddling::
	faceplayer
	compare VAR_FACING, DIR_NORTH
	call_if_eq ShCuddleS
	compare VAR_FACING, DIR_SOUTH
	call_if_eq ShCuddleN
	compare VAR_FACING, DIR_WEST
	call_if_eq ShCuddleE
	compare VAR_FACING, DIR_EAST
	call_if_eq ShCuddleW
	goto EventScript_FollowerGeneric

CreepCloserN:
	applymovement VAR_LAST_TALKED FollowerGetCloserNorth
	waitmovement VAR_LAST_TALKED
	return

CreepCloserS:
	applymovement VAR_LAST_TALKED FollowerGetCloserSouth
	waitmovement VAR_LAST_TALKED
	return

CreepCloserE:
	applymovement VAR_LAST_TALKED FollowerGetCloserEast
	waitmovement VAR_LAST_TALKED
	return

CreepCloserW:
	applymovement VAR_LAST_TALKED FollowerGetCloserWest
	waitmovement VAR_LAST_TALKED
	return

EventScript_FollowerGetCloser::
	faceplayer
	compare VAR_FACING, DIR_NORTH
	call_if_eq CreepCloserS
	compare VAR_FACING, DIR_SOUTH
	call_if_eq CreepCloserN
	compare VAR_FACING, DIR_WEST
	call_if_eq CreepCloserE
	compare VAR_FACING, DIR_EAST
	call_if_eq CreepCloserW
	goto EventScript_FollowerGeneric

PokePlayerN:
	applymovement VAR_LAST_TALKED FollowerGetCloserNorth
	waitmovement VAR_LAST_TALKED
	return

PokePlayerS:
	applymovement VAR_LAST_TALKED FollowerGetCloserSouth
	waitmovement VAR_LAST_TALKED
	return

PokePlayerE:
	applymovement VAR_LAST_TALKED FollowerGetCloserEast
	waitmovement VAR_LAST_TALKED
	return

PokePlayerW:
	applymovement VAR_LAST_TALKED FollowerGetCloserWest
	waitmovement VAR_LAST_TALKED
	return

EventScript_FollowerPokingPlayer::
	faceplayer
	compare VAR_FACING, DIR_NORTH
	call_if_eq PokePlayerS
	compare VAR_FACING, DIR_SOUTH
	call_if_eq PokePlayerN
	compare VAR_FACING, DIR_WEST
	call_if_eq PokePlayerE
	compare VAR_FACING, DIR_EAST
	call_if_eq PokePlayerW
	goto EventScript_FollowerGeneric

EventScript_FollowerLookAround::
	applymovement VAR_LAST_TALKED FollowerLookAround
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGeneric

EventScript_FollowerLookAway::
	applymovement VAR_LAST_TALKED FollowerLookAway
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerLookAwayBark::
	applymovement VAR_LAST_TALKED FollowerLookAwayBark
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerLookAwayPoke::
	applymovement VAR_LAST_TALKED FollowerLookAwayPokeG
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerPokeGround::
	faceplayer
	applymovement VAR_LAST_TALKED FollowerPokeGround
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGeneric

EventScript_FollowerStartled::
	applymovement VAR_LAST_TALKED FollowerStartled
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerFastHopping::
	applymovement VAR_LAST_TALKED FollowerHopFast
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerDizzy::
	applymovement VAR_LAST_TALKED FollowerDizzy
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerLookAroundScared::
	applymovement VAR_LAST_TALKED FollowerLookAroundScared
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGeneric

EventScript_FollowerDance::
	faceplayer
	applymovement VAR_LAST_TALKED FollowerDance
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerFaceUp::
	applymovement VAR_LAST_TALKED Common_Movement_FaceUp
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerFaceResult:: @ Face towards direction in VAR_RESULT
	switch VAR_RESULT
	case DIR_SOUTH, EventScript_FollowerFaceDown
	case DIR_NORTH, EventScript_FollowerFaceUp
	case DIR_WEST, EventScript_FollowerFaceLeft
	case DIR_EAST, EventScript_FollowerFaceRight
	goto EventScript_FollowerGeneric

EventScript_FollowerFaceDown:
	applymovement VAR_LAST_TALKED Common_Movement_FaceDown
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerFaceLeft:
	applymovement VAR_LAST_TALKED Common_Movement_FaceLeft
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace

EventScript_FollowerFaceRight:
	applymovement VAR_LAST_TALKED Common_Movement_FaceRight
	waitmovement VAR_LAST_TALKED
	goto EventScript_FollowerGenericSkipFace
