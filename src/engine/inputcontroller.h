#pragma once

#include <raylib.h>

void InputControllerCreate();
void InputControllerDispose();

void InputControllerBind(const char *key, KeyboardKey value);
void InputControllerReset(const char *key);

bool InputControllerPressed(const char *key);
bool InputControllerReleased(const char *key);
bool InputControllerDown(const char *key);
bool InputControllerUp(const char *key);
