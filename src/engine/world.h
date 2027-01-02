#pragma once

#include "entitylist.h"
#include "types.h"
typedef struct World {
    EntityList *entities;
    Vector2 size;
	Vector2 gravity;
	f32 time;
} World;


/*
 *	Creates World instance. Since it allocates memory,
 *	you need to free it by the WorldDestroy function.
 **/
World *WorldCreate(Vector2 size);

/*
 *	Destroys World instnce created by WorldCreate() function
 **/
void WorldDestroy(World *self);

/*
 *	Updates World instance, all of the entities inside it 
 *	and handles collisions between them.
 **/
void WorldUpdate(World *self, f32 dt);

/*
 *	Pushes entity onto *entities list.
 **/
void WorldEntityPush(World *self, Entity *value);

/*
 *	Returns last entity from *entities list and removes it from the list.
 **/
Entity *WorldEntityPop(World *self);

/*
 * Removes entity from the world specified by index
 **/
void WorldEntityRemove(World *self, i32 index);
