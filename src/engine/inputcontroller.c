#include "inputcontroller.h"
#include "hashtable.h"
#include <raylib.h>


typedef struct InputController {
    HashTable *keyMap;
} InputController;

InputController *__InputControllerInstance;

void InputControllerCreate() {
	if (__InputControllerInstance) return;
    __InputControllerInstance = MemAlloc(sizeof(InputController));
    __InputControllerInstance->keyMap = HTCreate();
    TraceLog(LOG_INFO, "INPUTCONTROLLER: InputController was initiasized");
}

void InputControllerDispose() {
    if (!__InputControllerInstance)
        return;
    HTDestroy(__InputControllerInstance->keyMap);
    MemFree(__InputControllerInstance);
    __InputControllerInstance = nullptr;
    TraceLog(LOG_INFO, "INPUTCONTROLLER: InputController was disposed");
}

void InputControllerBind(const char *key, KeyboardKey value) {
    KeyboardKey *v = MemAlloc(sizeof(KeyboardKey));
    *v = value;
    HTSet(__InputControllerInstance->keyMap, key, v);
    TraceLog(LOG_INFO, "INPUTCONTROLLER: action '%s' was bounded to %d", key,
             value);
}

void InputControllerReset(const char *key) {
    HTDelete(__InputControllerInstance->keyMap, key);
    TraceLog(LOG_INFO, "INPUTCONTROLLER: action '%s' was unbound", key);
}

bool InputControllerPressed(const char *key) {
    if (!__InputControllerInstance)
        return false;
    KeyboardKey *v = HTGet(__InputControllerInstance->keyMap, key);
    if (!v)
        return false;
    return IsKeyPressed(*v);
}
bool InputControllerReleased(const char *key) {
    if (!__InputControllerInstance)
        return false;
    KeyboardKey *v = HTGet(__InputControllerInstance->keyMap, key);
    if (!v)
        return false;
    return IsKeyReleased(*v);
}
bool InputControllerDown(const char *key) {
    if (!__InputControllerInstance)
        return false;
    KeyboardKey *v = HTGet(__InputControllerInstance->keyMap, key);
    if (!v)
        return false;
    return IsKeyDown(*v);
}
bool InputControllerUp(const char *key) {
    if (!__InputControllerInstance)
        return false;
    KeyboardKey *v = HTGet(__InputControllerInstance->keyMap, key);
    if (!v)
        return false;
    return IsKeyUp(*v);
}
