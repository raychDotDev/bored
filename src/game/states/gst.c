#include "gst.h"
#include "engine/app.h"
#include "engine/appstate.h"
#include "engine/entitylist.h"
#include "engine/inputcontroller.h"
#include "engine/mathutils.h"
#include "engine/world.h"
#include "game/entities/shar_evil.h"
#include "game/player.h"
#include "game/worldrenderer.h"
#include "types.h"
#include <raylib.h>
#include <stdio.h>

void _gst_load(AppState *s) {
    GameScreenState *self = (GameScreenState *)s;
    self->world = WorldCreate((Vector2){200, 100});
    self->world->gravity = (Vector2){0, 400.f};
    self->renderer = WorldRendererCreate((Vector2){100, 50});
    self->renderer.zoom = 0.8f;
    self->renderer.step = 0.01f;
    self->player = (Player *)PlayerCreate((Vector2){100, 50});
    self->playerAlreadyHit = false;
    EntityListPush(self->world->entities, (Entity *)self->player);
    EntityListPush(
        self->world->entities,
        SharEvilNew((Vector2){50, 50}, 10, &self->player->base.position));
    EntityListPush(
        self->world->entities,
        SharEvilNew((Vector2){150, 50}, 10, &self->player->base.position));
    SetWindowTitle(TextFormat("SHAR %s | CONTROLS: [%s]\\[%s] MOVE, [%s] JUMP",
                              GAME_VERSION, InputControllerGetAlias("LEFT"),
                              InputControllerGetAlias("RIGHT"),
                              InputControllerGetAlias("C")));
}

void _gst_unload(AppState *s) {
    GameScreenState *self = (GameScreenState *)s;
    WorldDestroy(self->world);
}

void _gst_draw(AppState *s) {
    GameScreenState *self = (GameScreenState *)s;
    WorldRendererRender(&self->renderer, self->world);

    if (!self->started) {
        DrawText(
            TextFormat("PRESS [%s] \nTO START", InputControllerGetAlias("A")), 20,
            20, 60, RED);
        return;
    }
    const char *k = InputControllerGetAlias("A");
    if (self->player->wasHit) {
        DrawText(TextFormat("YOUR TIME: %.2f\nPRESS [%s] TO RESTART",
                            self->record, k),
                 20, 20, 60, RED);
    }
}

void _gst_update(AppState *s, f32 dt) {
    GameScreenState *self = (GameScreenState *)s;
    if (!self->started) {
        if (InputControllerPressed("A")) {
            self->started = true;
        }
        return;
    }
    if (self->player->wasHit) {
        if (!self->playerAlreadyHit) {
            self->playerAlreadyHit = true;
            self->record = self->world->time;
        }
        self->renderer.zoom = FILerp(self->renderer.zoom, 3.f, 0.5f, dt);
        self->renderer.step = 0.00001f;
        dt *= 0.5f;
        if (InputControllerPressed("A")) {
            AppStateUnload(s);
            AppStateLoad(s);
            return;
        }
    }
    WorldUpdate(self->world, dt);
    self->renderer.target = self->player->base.position;
    WorldRendererUpdate(&self->renderer, self->world, dt);
}

AppState *GameScreenState_New() {
    GameScreenState *self = MemAlloc(sizeof(GameScreenState));
    self->base = AppStateBase();
    self->base.on_load = _gst_load;
    self->base.on_unload = _gst_unload;
    self->base.on_draw = _gst_draw;
    self->base.on_update = _gst_update;
    self->world = nullptr;
    return (AppState *)self;
}
