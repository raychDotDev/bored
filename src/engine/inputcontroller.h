#pragma once

#include <raylib.h>

/*
 *	Initializes InputController
 **/
void InputControllerInit();
/*
 *	Disposes InputController
 **/
void InputControllerDispose();

/*
 *	ABOUT ALIASES
 *
 *	Since raylib's GetKeyName function does not
 *	return special key names, such as KEY_SPACE and others,
 *	i've decided to write this keys manually into the 
 *	InputController.
 *	
 *	For example usage of aliases see engine/inputcontroller.c
 */

/*
 *	Returns KeyboardKey by it's action name(*key parameter).
 *	If there's no such key returns KEY_NULL
 **/
KeyboardKey InputControllerGet(const char *key);

/*
 *	Returns key alias by it's action name.
 **/
char* InputControllerGetAlias(const char *key);

/*
 *	Sets specified KeyboardKey value to action name(*key) with specified alias.
 *
 *	How to use:
 *
 *	InputControllerBind("DOWN", KEY_S, "S");
 *	bool down_is_down = InputControllerDown("DOWN");
 *	if (down_is_down) {
 *		printf("THE DOWN KEY ALIAS IS: %s\n", InputControllerGetAlias("DOWN"));
 *	}
 **/
void InputControllerBind(const char *key, KeyboardKey value, const char* alias);

/*
 *	Removes keybind from InputController.
 **/
void InputControllerReset(const char *key);

/*
 *	Basically the same function as IsKeyPressed from raylib
 **/
bool InputControllerPressed(const char *key);
/*
 *	Basically the same function as IsKeyReleased from raylib
 **/
bool InputControllerReleased(const char *key);
/*
 *	Basically the same function as IsKeyDown from raylib
 **/
bool InputControllerDown(const char *key);
/*
 *	Basically the same function as IsKeyUp from raylib
 **/
bool InputControllerUp(const char *key);
