#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct BikItem
{
    int handle;
    byte data[0x34];
};
static_assert(sizeof(BikItem) == 0x38, "Movie material size");

struct BikSlot16
{
    BikItem* item;  // +0x00
    u16 pad08;      // +0x08
    u16 nextFree;   // +0x0a
    u32 pad0C;
};

struct BikContainerVtbl
{
    void* pad00[0x10];
    u16 (__fastcall* GetSlot)(void* self); // +0x80
};

struct BikContainer
{
    BikContainerVtbl* vtbl;
    u8 pad08[0x30];
    BikSlot16* slots; // +0x38
    u8 pad40[0x14];
    u16 freeHead;     // +0x54
};

extern "C" void BikMaterial_SetParams(BikItem*);
extern "C" void UnlinkMaterial_1402ACA30(void*, u16);
extern "C" void FreeMaterial_14117FCF0(void*, size_t);
}

// @decomp va=0x1402b0f90 symbol=RemoveMovieMaterial_1402B0F90 status=cleaned name=CBik::RemoveMovieMaterial subsys=engine_core
extern "C" DECOMP_NOINLINE void RemoveMovieMaterial_1402B0F90(BikContainer* self)
{
    u16 idx = self->vtbl->GetSlot(self);
    if (idx == 0xffff)
        return;
    BikItem* item = self->slots[idx].item;
    if (item)
    {
        if (item->handle >= 0)
            BikMaterial_SetParams(item);
        FreeMaterial_14117FCF0(item, sizeof(BikItem));
    }
    u64 selfValue;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &selfValue);
    self = reinterpret_cast<BikContainer*>(selfValue);
    UnlinkMaterial_1402ACA30(&self->slots, idx);
    self->slots[idx].nextFree = self->freeHead;
    self->freeHead = idx;
}
