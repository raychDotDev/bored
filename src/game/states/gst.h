#pragma once

#include "engine/appstate.h"
#include "engine/entity.h"
#include "engine/world.h"
#include "game/player.h"
#include "game/worldrenderer.h"

typedef struct GameScreenState {
	AppState base;
	World *world;
	WorldRenderer renderer;
	Player* player;
	bool playerAlreadyHit;
	f32 record;
	bool started;
} GameScreenState;

AppState* GameScreenState_New();
