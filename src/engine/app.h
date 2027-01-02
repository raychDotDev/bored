#pragma once

typedef struct _st AppState;
#define GAME_VERSION "0.1a"

// Call before AppRun(). Initializes application context
void AppInit();
// Call after AppInit(). Starts the application loop
void AppRun();
// First call must be after AppInit() and BEFORE AppRun(). Sets new state, disposes previous state and calls AppStateUnload() if implemented.
void AppSetState(AppState *screen);
// Stops the application softly. Calls AppSetState(nullptr) to dispose current state
void AppStop();
// Changes locale of current application
void AppSetLocale(const char* key);
// Returns locale code for current application
const char* AppGetLocale();
