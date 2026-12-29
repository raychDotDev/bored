#include "game/states/mmst.h"
#include "engine/app.h"
#include "engine/appstate.h"
#include "engine/inputcontroller.h"
#include "types.h"
#include <raylib.h>
#include <raymath.h>

typedef struct _mmst {
    AppState base;
	bool u, d, p, r;
} MainMenuState;

void _msc_load(AppState *s) {
    MainMenuState *self = (MainMenuState *)s;
	InputControllerBind("test", KEY_SPACE);
}

void _msc_unload(AppState *s) {
    MainMenuState *self = (MainMenuState *)s;
	InputControllerReset("test");
}

void _msc_draw(AppState *s) {
    MainMenuState *self = (MainMenuState *)s;
	DrawText(TextFormat("U: %d\nD: %d\nP: %d\nR: %d", self->u, self->d, self->p, self->r), 10, 10, 20, WHITE);
}

void _msc_update(AppState *s, f32 dt) {
    MainMenuState *self = (MainMenuState *)s;
	self->u = InputControllerUp("test");
	self->d = InputControllerDown("test");
	self->p = InputControllerPressed("test");
	self->r = InputControllerReleased("test");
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
