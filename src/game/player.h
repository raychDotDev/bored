#pragma once 

#include "game/livingentity.h"
#include <raylib.h>

typedef struct Player {
	LivingEntity base;
} Player;

Entity* PlayerCreate(Vector2 position);
