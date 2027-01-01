#include "inputcontroller.h"
#include "hashtable.h"
#include <raylib.h>
#include <string.h>

typedef struct InputController {
    HashTable *keyMap;
    HashTable *keyAliasMap;
} InputController;

InputController *__InputControllerInstance;

void InputControllerCreate() {
    if (__InputControllerInstance)
        return;
    __InputControllerInstance = MemAlloc(sizeof(InputController));
    __InputControllerInstance->keyMap = HTCreate();
    __InputControllerInstance->keyAliasMap = HTCreate();
    TraceLog(LOG_INFO, "INPUTCONTROLLER: InputController was initiasized");
    InputControllerBind("UP", KEY_W, "W");
    InputControllerBind("DOWN", KEY_S, "S");
    InputControllerBind("LEFT", KEY_A, "A");
    InputControllerBind("RIGHT", KEY_D, "D");
    InputControllerBind("A", KEY_SPACE, "SPACE");
    InputControllerBind("B", KEY_LEFT_SHIFT, "LEFTSHIFT");
    InputControllerBind("C", KEY_ESCAPE, "ESCAPE");
}

void InputControllerDispose() {
    if (!__InputControllerInstance)
        return;
    HTDestroy(__InputControllerInstance->keyMap);
    HTDestroy(__InputControllerInstance->keyAliasMap);
    MemFree(__InputControllerInstance);
    __InputControllerInstance = nullptr;
    TraceLog(LOG_INFO, "INPUTCONTROLLER: InputController was disposed");
}

void InputControllerBind(const char *key, KeyboardKey value,
                         const char *alias) {
    KeyboardKey *v = MemAlloc(sizeof(KeyboardKey));
    *v = value;
    HTSet(__InputControllerInstance->keyMap, key, v);
    char *a = MemAlloc(sizeof(char) * strlen(alias));
    TextCopy(a, alias);
    HTSet(__InputControllerInstance->keyAliasMap, key, a);
    TraceLog(LOG_INFO,
             "INPUTCONTROLLER: action '%s' was bounded to %d with alias [%s]",
             key, value, alias);
}

void InputControllerReset(const char *key) {
    HTDelete(__InputControllerInstance->keyMap, key);
    HTDelete(__InputControllerInstance->keyAliasMap, key);
    TraceLog(LOG_INFO, "INPUTCONTROLLER: action '%s' was unbound", key);
}

KeyboardKey InputControllerGet(const char *key) {
    return *(KeyboardKey *)HTGet(__InputControllerInstance->keyMap, key);
}
char *InputControllerGetAlias(const char *key) {
    return (char *)HTGet(__InputControllerInstance->keyAliasMap, key);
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
