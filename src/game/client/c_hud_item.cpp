#include "mathlib/vector.h"

#include <string.h>

namespace
{
struct Text
{
    char* data;
    size_t capacity, grow, length;
};
struct Item
{
    Text text;
    Vector2D position;
    int x, y, width, height;
    u32 flags, color;
    bool visible;
};
extern "C" void AssignText_14047FA30(Text*, const char*, size_t);
}

// @decomp va=0x1409a5f30 symbol=CopyHudItem_1409A5F30 status=cleaned name=CopyHudItem subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Item* CopyHudItem_1409A5F30(Item* self, const Item& source)
{
    self->text.data = nullptr;
    self->text.capacity = 0;
    self->text.grow = 0;
    self->text.length = 0;
    const char* value = !source.text.length ? "" : source.text.data;
    AssignText_14047FA30(&self->text, value, value ? strlen(value) + 1 : 0);
    self->position = source.position;
    self->x = source.x;
    self->y = source.y;
    self->width = source.width;
    self->height = source.height;
    self->flags = source.flags;
    self->color = source.color;
    self->visible = source.visible;
    return self;
}
