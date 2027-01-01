#pragma once

#include <raylib.h>

void InputControllerCreate();
void InputControllerDispose();

KeyboardKey InputControllerGet(const char *key);
char* InputControllerGetAlias(const char *key);
void InputControllerBind(const char *key, KeyboardKey value, const char* alias);
void InputControllerReset(const char *key);

bool InputControllerPressed(const char *key);
bool InputControllerReleased(const char *key);
bool InputControllerDown(const char *key);
bool InputControllerUp(const char *key);
