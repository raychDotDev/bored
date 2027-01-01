#include "game/states/gst.h"
#define HASHTABLE_IMPL
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "engine/app.h"
#include "game/states/mmst.h"
#include "types.h"
#include <hashtable.h>

i32 main(void) {
    AppInit();
    AppSetState(GameScreenState_New());
    AppRun();
    return 0;
}
