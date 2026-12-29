#pragma once

#include "engine/entity.h"

typedef struct LivingEntity {
    Entity base;
    i32 hp;
    i32 maxHP;
} LivingEntity;

Entity* LivingEntityCreate(v2 pos, f32 rad, i32 maxHP);
