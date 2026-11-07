#include "game/states/mmst.h"
#include "engine/app.h"
#include "engine/appstate.h"
#include "engine/entity.h"
#include "engine/world.h"
#include "game/worldrenderer.h"
#include "types.h"
#include <raylib.h>
#include <raymath.h>

typedef struct _mmst {
    AppState base;
    Entity *player;
    World *world;
    WorldRenderer renderer;
} MainMenuState;

void _msc_load(AppState *s) {
    MainMenuState *self = (MainMenuState *)s;
    self->world = WorldCreate((Vector2){40, 22});
    self->world->gravity = (Vector2){0.f, 90.f};
    self->renderer = WorldRendererCreate(
        (Vector2){self->world->size.x / 2, self->world->size.y / 2});
    self->renderer.step = 0.01f;
}

void _msc_unload(AppState *s) {
    MainMenuState *self = (MainMenuState *)s;
    WorldDestroy(self->world);
}

void _msc_draw(AppState *s) {
    MainMenuState *self = (MainMenuState *)s;
    WorldRendererRender(&self->renderer, self->world);
    DrawFPS(10, 10);
}
void _msc_update(AppState *s, f32 dt) {
    MainMenuState *self = (MainMenuState *)s;
    WorldUpdate(self->world, dt);
    WorldRendererUpdate(&self->renderer, self->world, dt);
}

AppState *MainMenuState_New(bool started) {
    MainMenuState *self = MemAlloc(sizeof(MainMenuState));
    self->base = AppStateBase();
    self->base.on_draw = _msc_draw;
    self->base.on_load = _msc_load;
    self->base.on_unload = _msc_unload;
    self->base.on_update = _msc_update;
    return (AppState *)self;
}
