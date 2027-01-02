#include "game/player.h"
#include "engine/entity.h"
#include "engine/inputcontroller.h"
#include "types.h"
#include <raylib.h>
#include <raymath.h>
#include <stdio.h>

void PlayerUpdate(Entity *s, World *ctx, f32 dt) {
    Player *self = (Player *)s;
    if (self->wasHit)
        return;
    int hor = InputControllerDown("RIGHT") - InputControllerDown("LEFT");
    float horspeed = 110.f;
    float jumpforce = 160.f;
    s->velocity = (Vector2){horspeed * hor, s->velocity.y};

	self->jumpTimer += dt;

	// ----- JUMP -----
	bool shouldJump = false;
	
	if (self->jumpTimer > __PLAYER_TIME_TO_JUMP__) {
		self->jumpBuffer = false;
	}

	if (self->base.collisionNormal.y < 0) {
		self->jumpLeft = __PLAYER_MAX_JUMPS__;
		if (self->jumpBuffer && self->jumpTimer <= __PLAYER_TIME_TO_JUMP__) {
			shouldJump = true;
		}
	}
	
	if (self->jumpLeft > 0 && self->jumpBuffer) {
			shouldJump = true;
	}
	
    if (InputControllerPressed("A")) {
		self->jumpBuffer = true;
		self->jumpTimer = 0.f;
    }

	if (shouldJump) {
        s->velocity.y = -jumpforce;
		self->jumpBuffer = false;
		self->jumpLeft--;
	}
	// ----------------

	// ----- DASH -----
	
	// ----------------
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

    *base = EntityBase(position, 5.f);

    base->on_collide = PlayerOnCollide;
    base->on_update = PlayerUpdate;
    base->tint = RED;

    self->wasHit = false;
	self->jumpBuffer = false;
	self->jumpTimer = 0.f;
	self->jumpLeft = __PLAYER_MAX_JUMPS__;
    return (Entity *)self;
}
