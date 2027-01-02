#include <cstddef>
#include "tier0/platform.h"

namespace
{
struct Item48
{
    s32 field00;
    s16 field04;
    u16 pad06;
    u32 field08[2];
    u16 field10[2];
    u32 field14[2];
    u32 pad1C;
    u32 field20;
    u32 pad24;
    u64 field28;
    u64 field30;
    u32 field38;
    u32 pad3C;
    u64 field40;
};
static_assert(sizeof(Item48) == 0x48, "Item stride");

struct ItemList
{
    byte reserved[0x780];
    s32 count;
    u32 pad;
    Item48 items[];
};
static_assert(offsetof(ItemList, items) == 0x788, "Item buffer offset");
static_assert(offsetof(Item48, field38) == 0x38, "Item field offset");
}

// @decomp va=0x140bd4330 symbol=ItemList_Reset_140BD4330 status=cleaned name=ItemList_Reset subsys=particles
extern "C" DECOMP_NOINLINE void ItemList_Reset_140BD4330(ItemList* self, s32 count)
{
    self->count = count;
    Item48* items = self->items;
    for (s32 i = 0; i < self->count; ++i)
    {
        Item48* it = &items[i];
        it->field00 = -1;
        it->field04 = -1;
        u32* __restrict field38 = &it->field38;
        it->field08[0] = ~0u;
        it->field08[1] = ~0u;
        it->field14[0] = 0;
        it->field14[1] = 0;
        it->field20 = 0;
        it->field28 = 0;
        it->field30 = 0;
        *field38 = 0;
        it->field40 = 0;
        it->field10[0] = 0xffff;
        it->field10[1] = 0xffff;
    }
}
