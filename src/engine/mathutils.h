#pragma once

#include "types.h"
#include <raylib.h>

/*
 * framerate independent linear interpolation.
 * works as shit, i think i need to fix it sometime later
 **/
f32 FILerp(f32 a, f32 b, f32 step, f32 dt);
