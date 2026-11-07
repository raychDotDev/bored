#include "livingentity.h"
#include "engine/entity.h"
#include <raylib.h>

typedef struct LivingEntity {
    Entity base;
    i32 hp;
    i32 maxHP;
} LivingEntity;

Entity *LivingEntityCreate(v2 pos, f32 rad, i32 maxHP) {
    LivingEntity *self = MemAlloc(sizeof(LivingEntity));
    self->base = EntityEmpty(pos, rad);
	self->base.flag = 0;
    self->maxHP = maxHP;
    self->hp = self->maxHP;
    return (Entity *)self;
}
