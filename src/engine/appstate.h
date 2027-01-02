#pragma once

#include "types.h"

typedef struct _st AppState;
typedef struct _st {
	/*
	 * Called by AppSetState(). Use it to load resorces on your scene.
	 **/
    void (*on_load)(AppState *self);
	/*
	 * Called by AppSetState(). Use it to unload resorces from your scene.
	 **/
    void (*on_unload)(AppState *self);
	/*
	 * Called by AppDraw() 
	 **/
    void (*on_draw)(AppState *self);
	/*
	 * Called by AppUpdate() OUTSIDE the rendering logic.
	 **/
    void (*on_update)(AppState *self, f32 dt);
} AppState;

/*
 * Calls self->on_load() if implemented.
 * Cast AppState pointer to your AppState implementation to use it properly.
 **/
void AppStateLoad(AppState *self);

/*
 * Calls self->on_unload() if implemented.
 * Does not dispose the AppState pointer, so you can call it inside your scene context.
 * Cast AppState pointer to your AppState implementation to use it properly.
 **/
void AppStateUnload(AppState *self);

/*
 * Calls self->on_draw() if implemented.
 * Cast AppState pointer to your AppState implementation to use it properly.
 **/
void AppStateDraw(AppState *self);

/*
 * Calls self->on_update() if implemented.
 * Cast AppState pointer to your AppState implementation to use it properly.
 **/
void AppStateUpdate(AppState *self, f32 dt);

/* Creates basic AppState with all callbacks set to nullptr.
 * Basic usage:
 * typedef struct MyAppState {
 *     AppState base;
 * } MyAppState;
 *
 * AppState* MyAppStateCreate() {
 *     MyAppState* self = MemAlloc(sizeof(MyAppState));
 *     self->base = AppStateBase();
 *
 *     return (AppState*)self;
 * }
 **/
AppState AppStateBase();

/*
 * Disposes AppState pointer. DOES NOT CALL AppStateUnload()!!!
 **/
void AppStateDispose(AppState *self);
