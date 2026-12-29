// Particle entity target handle validation helper.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgW4mTargetValid
{
struct EntInfo48
{
    void* ptr;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(EntInfo48) == 0x30, "EntInfo48 size");
extern "C" EntInfo48 g_EntList_14241F1A8[];

struct TargetHolder
{
    u8 pad00[0x67d4];
    u32 target;
};
extern "C" void* TargetCheck_140FD89F0(void* ent);

struct ArrEntVtbl
{
    u8 pad00[0xa60];
    u8* (*GetArr)(void* self);
};
struct ArrEnt { ArrEntVtbl* vtbl; };
} // namespace AgW4mTargetValid

using namespace AgW4mTargetValid;

// @decomp va=0x140bf5480 symbol=Target_IsValid_140BF5480 status=cleaned name=sub_140bf5480 subsys=particles
extern "C" DECOMP_NOINLINE bool Target_IsValid_140BF5480(TargetHolder* self)
{
    u32 h = self->target;
    u32 tmp;
    _addcarry_u32(0, h, 0, &tmp);
    if (h != 0xffffffffu)
    {
        EntInfo48* e = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (e->serial == (h >> 16) && e->ptr)
            return TargetCheck_140FD89F0(e->ptr) != nullptr;
    }
    return false;
}

// @decomp va=0x140b531b0 symbol=ArrEnt_CheckRange_140B531B0 status=cleaned name=sub_140b531b0 subsys=particles
extern "C" DECOMP_NOINLINE bool ArrEnt_CheckRange_140B531B0(ArrEnt* self, s32 idx)
{
    u8* arr = self->vtbl->GetArr(self);
    u32 h = *reinterpret_cast<u32*>(arr + 0x44 + static_cast<s64>(idx) * 4);
    u32 tmp;
    _addcarry_u32(0, h, 0, &tmp);
    if (h != 0xffffffffu)
    {
        EntInfo48* slot = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (slot->serial == (h >> 16) && slot->ptr)
        {
            u32 v = *reinterpret_cast<u32*>(static_cast<u8*>(slot->ptr) + 0x2750);
            if (v >= 1u && v <= 5u)
                return true;
        }
    }
    return false;
}
