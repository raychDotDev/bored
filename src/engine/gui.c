#include "gui.h"
#include "types.h"
#include <raylib.h>
#include <stdlib.h>

GuiContainer *GuiContainerCreate() {
    GuiContainer *self = MemAlloc(sizeof(GuiContainer));
    self->size = 0;
    self->capactiy = 1;
    self->items = MemAlloc(sizeof(GuiElement *) * self->capactiy);
    self->index = 0;
    return self;
}

void GuiContainerDispose(GuiContainer *self) {
    if (self == nullptr)
        return;
    for (i32 i = 0; i < self->size; i++) {
        GuiElement *e = self->items[i];
        if (e != nullptr)
            GuiElementDestroy(e);
    }
    MemFree(self->items);
    MemFree(self);
}

void GuiContainerPush(GuiContainer *self, GuiElement *item) {
    if (self == nullptr)
        return;
    if (self->size >= self->capactiy) {
        self->capactiy *= 2;
        self->items =
            MemRealloc(self->items, sizeof(GuiElement *) * self->capactiy);
    }
    self->items[self->size++] = item;
}

i32 GuiContainerSort(const void *_a, const void *_b) {
    GuiElement *a = (GuiElement *)_a;
    GuiElement *b = (GuiElement *)_b;
    i32 i = a == nullptr ? 0 : 1;
    i32 k = b == nullptr ? 0 : 1;
    return k - i;
}

GuiElement *GuiContainerPop(GuiContainer *self) {
    if (self == nullptr)
        return nullptr;
    GuiElement *out = self->size > 0 ? self->items[self->size--] : nullptr;
    return out;
}

void GuiContainerRemove(GuiContainer *self, GuiElement *value) {
    if (!self || !value)
        return;
    for (i32 i = 0; i < self->size; i++) {
        if (self->items[i] == value) {
            GuiContainerRemoveAt(self, i);
            return;
        }
    }
}

void GuiContainerRemoveAt(GuiContainer *self, i32 index) {
    if (!self || index < 0 || index > self->size)
        return;
    GuiElementDestroy(self->items[index]);
    self->items[index] = nullptr;
    qsort(self->items, self->size, sizeof(GuiElement *), GuiContainerSort);
    self->size--;
}

void GuiContainerUpdate(GuiContainer *self) {
    if (!self)
        return;
    if (self->index < 0 || self->index > self->size)
        self->index = ((self->index % self->size) + self->size) % self->size;
    GuiElementUpdate(self->items[self->index], self);
}

void GuiContainerDraw(GuiContainer *self) {
    for (int i = 0; i < self->size; i++) {
        GuiElementDraw(self->items[self->index], self);
    }
}

GuiElement GuiElementCreate(Vector2 pos, Vector2 size) {
    GuiElement self = {};
    self.pos = pos;
    self.size = size;
    self.canFocus = true;
    self.focused = false;
    self.visible = false;
    self.onDraw = nullptr;
    self.onUpdate = nullptr;
    return self;
}

void GuiElementDestroy(GuiElement *self) {
    if (!self)
        return;
    MemFree(self);
}

void GuiElementUpdate(GuiElement *self, GuiContainer *ctx) {
    if (!self || !ctx)
        return;
    if (self->onUpdate)
        self->onUpdate(self, ctx);
}

void GuiElementDraw(GuiElement *self, GuiContainer *ctx) {
    if (!self || !ctx)
        return;
    if (self->onDraw)
        self->onDraw(self, ctx);
}
