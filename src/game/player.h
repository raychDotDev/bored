#pragma once 

#include "engine/entity.h"
#include "types.h"
#include <raylib.h>

static const i32 __PLAYER_MAX_JUMPS__ = 2;
// time in seconds
static const f32 __PLAYER_TIME_TO_JUMP__ = 0.3f;
static const f32 __PLAYER_DASH_DURATION__ = 0.4f;

typedef struct Player {
	Entity base;
	// ----- JUMP -----
	i32 jumpLeft;
	f32 jumpTimer;
	bool jumpBuffer;
	// ----------------
	// ----- DASH -----
	i32 dashLeft;
	bool dashing;

	// ----------------
	bool wasHit;
} Player;

Entity* PlayerCreate(Vector2 position);
