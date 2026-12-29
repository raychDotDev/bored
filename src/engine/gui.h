#pragma once

#include "raylib.h"
#include "types.h"

typedef struct GuiElement GuiElement;

typedef struct GuiContainer {
    GuiElement **items;
    u64 size;
    u64 capactiy;
	i32 index;
} GuiContainer;

GuiContainer *GuiContainerCreate();
void GuiContainerDispose(GuiContainer *self);

void GuiContainerPush(GuiContainer *self, GuiElement *item);
GuiElement *GuiContainerPop(GuiContainer *self);

void GuiContainerRemoveAt(GuiContainer *self, i32 index);
void GuiContainerRemove(GuiContainer *self, GuiElement *value);

void GuiContainerUpdate(GuiContainer* self);
void GuiContainerDraw(GuiContainer* self);

typedef struct GuiElement {
    Vector2 pos, size;
    bool canFocus, focused, visible;
    void (*onUpdate)(GuiElement *, GuiContainer *);
    void (*onDraw)(GuiElement *, GuiContainer *);
} GuiElement;

GuiElement GuiElementCreate(Vector2 pos, Vector2 size);
void GuiElementDestroy(GuiElement* self);
void GuiElementUpdate(GuiElement *self, GuiContainer *ctx);
void GuiElementDraw(GuiElement *self, GuiContainer *ctx);
