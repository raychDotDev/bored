#pragma once

#include "engine/entity.h"

typedef struct SharEvil {
	Entity base;
	Vector2 *target;
} SharEvil;

Entity *SharEvilNew(Vector2 pos, float rad, Vector2* target);
