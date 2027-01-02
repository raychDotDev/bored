#pragma once

#include "types.h"
typedef struct Entity Entity;

/*
 *	Basically a dynamic array for entities. Used in engine/world.h
 **/
typedef struct _entityList {
	/*
	 *	DO NOT MODIFY MANUALLY.
	 *	Stores all Entity pointers.
	 *	Use it to get some entity or do foreach cycle.
	 **/
    Entity **items;
	/*
	 *	Count of Entity pointers that not nullptr
	 **/
    u64 size;
	/*
	 *	Physical size of array
	 **/
    u64 capactiy;
} EntityList;

/*
 *	Creates an EntityList. Do not forget to call EntityListDispose() to dispose the list.
 **/
EntityList *EntityListCreate();

/*
 *	Disposes the EntityList instance
 **/
void EntityListDispose(EntityList *self);

/*
 *	Adds item to the beginning of the array
 **/
void EntityListPush(EntityList *self, Entity *item);

/*
 *	Returns last item of the array and removes it from the list.
 **/
Entity *EntityListPop(EntityList *self);

/*
 *	Removes item at specified index. (O(1))
 **/
void EntityListRemoveAt(EntityList *self, i32 index);

/*
 *	Removes specified entity by it's pointer. (O(n))
 **/
void EntityListRemove(EntityList *self, Entity* value);
