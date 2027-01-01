#pragma once 

#include "game/livingentity.h"
#include <raylib.h>

typedef struct Player {
	Entity base;
	bool wasHit;
} Player;

Entity* PlayerCreate(Vector2 position);
