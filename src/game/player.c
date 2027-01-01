#include "game/player.h"
#include "engine/entity.h"
#include "engine/inputcontroller.h"
#include "types.h"
#include <raylib.h>
#include <raymath.h>

void PlayerUpdate(Entity *s, World *ctx, f32 dt) {
    Player *self = (Player *)s;
    if (self->wasHit)
        return;
    int hor = InputControllerDown("RIGHT") - InputControllerDown("LEFT");
    float horspeed = 110.f;
    float jumpforce = 160.f;
    s->velocity = (Vector2){horspeed * hor, s->velocity.y};
    if (InputControllerPressed("A")) {
        s->velocity.y = -jumpforce;
    }
}

void PlayerOnCollide(Entity *s, Entity *o, Vector2 n) {
    Player *self = (Player *)s;
	self->base.collisionResolveType = COLRES_BOUNCE;
    self->wasHit = true;
    self->base.gravityModifier = Vector2Zero();
}

void PlayerDraw(Entity *self, World *ctx) {}

Entity *PlayerCreate(Vector2 position) {
    Player *self = MemAlloc(sizeof(Player));
    Entity *base = (Entity *)self;
    *base = EntityEmpty(position, 5.f);
    base->on_collide = PlayerOnCollide;
    base->tint = RED;
    base->on_update = PlayerUpdate;
    self->wasHit = false;
    // base->on_draw = PlayerDraw;
    return (Entity *)self;
}
