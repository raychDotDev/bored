#include "shar_evil.h"
#include "engine/app.h"
#include "engine/entity.h"
#include "engine/world.h"
#include <raylib.h>
#include <raymath.h>

void _sharevil_update(Entity *self, World *ctx, float dt);
void _sharevil_draw(Entity *self, World *ctx);
void _sharevil_on_collide(Entity *self, Entity *other, Vector2 normal);

Entity *SharEvilNew(Vector2 pos, float rad, Vector2 *target) {
    SharEvil *self = MemAlloc(sizeof(SharEvil));
    self->base = EntityEmpty(pos, rad);
    self->base.collisionResolveType = COLRES_BOUNCE;
    self->target = target;
    self->base.gravityModifier = Vector2Zero();
    self->base.on_update = _sharevil_update;
    // self->base.on_draw = _sharevil_draw;
    self->base.on_collide = _sharevil_on_collide;
    return (Entity *)self;
}

void _sharevil_update(Entity *s, World *ctx, float dt) {
    SharEvil *self = (SharEvil *)s;
    Vector2 dirToTarget =
        Vector2Normalize(Vector2Subtract(*self->target, self->base.position));
    float speed = 190.f;
    self->base.velocity =
        Vector2Add(self->base.velocity, Vector2Scale(dirToTarget, speed * dt));
	self->base.velocity = Vector2ClampValue(self->base.velocity, -speed, speed);
}

void _sharevil_draw(Entity *self, World *ctx) {}
void _sharevil_on_collide(Entity *self, Entity *other, Vector2 normal) {}
