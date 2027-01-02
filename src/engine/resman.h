#pragma once

#include "types.h"
#include <raylib.h>

/*
 *	ABOUT
 *
 *	ResMan automatically loads resources from "assets" directory
 *	of your game and sets they're keys by the name of the file.
 *
 *	The types of assets that you can use:
 *
 *	RES_SOUND - uses Sound structure from raylib
 *  RES_IMAGE - uses Image structure from raylib
 *  RES_TEXTURE - uses Texture2D structure from raylib
 *  RES_FONT - uses Font structure from raylib
 *  RES_SHADER - uses Shader structure from raylib
 *
 *	Another feature of the ResMan is language strings.
 *	Locale tables are loaded from .locale files.
 *	
 *	Example .locale files:
 *
 *	"en.locale"
 *	-------------------------
 *	title=THE SHAR GAME
 *	startgame=Start game
 *	exit=Exit
 *	-------------------------
 *	"ru.locale"
 *	-------------------------
 *	title=ИГРА ШАР
 *	startgame=Начать игру
 *	exit=Выйти
 *	-------------------------
 *
 *	You can set locale of the application by AppSetLocale 
 *	and then use 
 *
 *	ResManGetLocaleString(AppGetLocale(), "[SOME_KEY]")
 *
 *	to get the localized string.
 *
 *  ALL OF THE RESOURCES ARE ALLOCATED BY MemAlloc
 *	DO NOT USE MemFree MANUALLY SINCE THE ResManDispose
 *	FUNCTION FREES THE MEMORY AUTOMATICALLY
 **/

/*
 *	Called at the start of the application.
 *	Loads all of the data from "assets" directory
 **/
void ResManInit();

/*
 *	Called at the end of the program.
 *	Unloads all of the assets.
 **/
void ResManDispose();

typedef enum {
    RES_SOUND = 0,
    RES_IMAGE = 1 << 1,
    RES_TEXTURE = 1 << 2,
    RES_FONT = 1 << 3,
    RES_SHADER = 1 << 4,
} ResourceType;

/*
 *	Returns locale string specified by it's key and language(*lang
 * parameter)
 **/
char *ResManGetLocaleString(const char *lang, const char *key, i32 *length);

/*
 *	Returns true if resource exists and sets out to the resource pointer.
 *	Cast *out to the resource you need
 *	RES_SOUND - uses Sound structure from raylib
 *  RES_IMAGE - uses Image structure from raylib
 *  RES_TEXTURE - uses Texture2D structure from raylib
 *  RES_FONT - uses Font structure from raylib
 *  RES_SHADER - uses Shader structure from raylib
 **/
bool ResManGetResource(const char *key, ResourceType type, void *out);

/*
 *	Returns all asset names of specified type.
 *	*count parameter sets to the count of found assets
 **/
const char **ResManGetKeys(ResourceType type, i32 *count);
/*
 *	Returns all languages of the program.
 *	*count parameter sets to the count of found languages
 **/
const char **ResManGetLocales(i32 *count);
