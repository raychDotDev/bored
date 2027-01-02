#pragma once

#include "types.h"
#include <raylib.h>

typedef struct World World;
typedef struct Entity Entity;

typedef enum {
    COLRES_DISPLACE = 0,
    COLRES_BOUNCE = 1,
} EntityCollisionResolveType;

typedef struct Entity {
    /*
     *	It does basically nothing.
     *	You can use it for some AI logic or anything like that.
     *	defaults to zero.
     **/
    u32 flag;
    /*
     *	Used for world borders collision.
     *	You can use:
     *	COLRES_DISPLACE
     *	COLRES_BOUNCE
     **/
    EntityCollisionResolveType collisionResolveType;
    void (*on_update)(Entity *self, World *ctx, f32 dt);
    void (*on_draw)(Entity *self, World *ctx);
	/*
	 *	If not set, defaults to basic implementation that returns true.
	 *	If returns false - entity will be removed from World context.
	 **/
    bool (*is_alive)(Entity *self);
	/*
	 *	Called when two entities collide. 
	 *	normal parameter shows where collision comes from by unit vector.
	 **/
    void (*on_collide)(Entity *self, Entity *other, Vector2 normal);

	/*
	 *	the.... position of the entity. dunno what to put here
	 **/
    Vector2 position;
	/*
	 *	velocity of the entity. adds to position automatically by WorldUpdate().
	 *	modify it for entity to move.
	 **/
    Vector2 velocity;

	/*
	 *	DO NOT SET MANUALLY. Shows collision normal against world borders.
	 *	if entity collides with right border - collisionNormal.x will be -1,
	 *	if bottom border - collisionNormal.y will be -1 and etc.
	 * */
    Vector2 collisionNormal;
	/*
	 *	Modifies gravity for this entity. Defaults to Vector2One().
	 *	For example, to make entity not affected by world gravity at all,
	 *	you can do this: 
	 *	self->gravityModifier = Vector2Zero();
	 *	or to negate the gravity:
	 *	self->gravityModifier = (Vector2){-1.f,-1.f};
	 * */
    Vector2 gravityModifier;
	/*
	 *	Radius of the entity.
	 * */
    f32 radius;
	/*
	 *	tint\color of the entity. defaults to BLACK from raylib 
	 * */
    Color tint;
} Entity;


/* Creates basic Entity with all callbacks set to nullptr.
 * Basic usage:
 * typedef struct MyCoolEntity {
 *     Entity base;
 * } MyCoolEntity;
 *
 * Entity* MyCoolEntityCreate() {
 *     MyCoolEntity* self = MemAlloc(sizeof(MyCoolEntity));
 *     self->base = EntityBase();
 *     return (Entity*)self;
 * }
 **/
Entity EntityBase(Vector2 pos, f32 rad);
/*
 * Calls self->on_update() if implemented.
 * Cast Entity pointer to your Entity implementation to use it properly.
 * */
void EntityUpdate(Entity *self, World *ctx, f32 dt);
/*
 * Calls self->on_draw() if implemented.
 * Cast Entity pointer to your Entity implementation to use it properly.
 * */
void EntityDraw(Entity *self, World *ctx);
/*
 * Calls self->on_collide() if implemented.
 * Cast Entity pointer to your Entity implementation to use it properly.
 * */
void EntityCollide(Entity *self, Entity *other, Vector2 normal);
/*
 * Calls self->isAlive() if implemented.
 * Cast Entity pointer to your Entity implementation to use it properly.
 * If false - entity will be removed from world context.
 * */
bool EntityIsAlive(Entity *self);
/*
 *	Disposes entity pointer.
 * */
void EntityDispose(Entity *self);
