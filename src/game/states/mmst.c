#include "game/states/mmst.h"
#include "engine/app.h"
#include "engine/appstate.h"
#include "engine/inputcontroller.h"
#include "game/states/gst.h"
#include "raygui.h"
#include "types.h"
#include <raylib.h>
#include <raymath.h>

typedef struct _mmst {
    AppState base;
    bool buttonStart, buttonQuit;
} MainMenuState;

void _msc_load(AppState *s) { MainMenuState *self = (MainMenuState *)s; }

void _msc_unload(AppState *s) { MainMenuState *self = (MainMenuState *)s; }

void _msc_draw(AppState *s) {
    MainMenuState *self = (MainMenuState *)s;
    Rectangle boundsStart = {100, 200, 200, 90};
    Rectangle boundsQuit= {100, 300, 200, 90};
    self->buttonStart = GuiButton(boundsStart, "START");
    self->buttonQuit = GuiButton(boundsQuit, "QUIT");
}

void _msc_update(AppState *s, f32 dt) {
    MainMenuState *self = (MainMenuState *)s;
	if (self->buttonStart) {
		AppSetState(GameScreenState_New());
	}
	if (self->buttonQuit) {
		AppStop();
	}
}

AppState *MainMenuState_New() {
    MainMenuState *self = MemAlloc(sizeof(MainMenuState));
    self->base = AppStateBase();
    self->base.on_draw = _msc_draw;
    self->base.on_load = _msc_load;
    self->base.on_unload = _msc_unload;
    self->base.on_update = _msc_update;
    return (AppState *)self;
}
