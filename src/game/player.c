#include "engine/entity.h"
#include "types.h"
#include "game/player.h"
#include <raylib.h>

void PlayerUpdate(Entity* self, World* ctx, f32 dt) {}
void PlayerDraw(Entity* self, World* ctx) {}

Entity* PlayerCreate(Vector2 position) {
	Player* self = MemAlloc(sizeof(Player));
	Entity* base = (Entity*)self;
	return (Entity*)self;
}
