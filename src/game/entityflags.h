#pragma once

typedef enum {
    ENTITY_DEFAULT = 1 << 1,
    ENTITY_LIVING = 1 << 2,
    ENTITY_PROJETILE = 1 << 3,
    ENTITY_PLAYER = 1 << 4,

} EntityFlags;
