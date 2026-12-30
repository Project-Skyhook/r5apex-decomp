#include "tier0/platform.h"

namespace
{
struct Entry
{
    byte* entity;
    u32 serial;
    byte reserved[36];
};

extern "C" Entry g_Entities_14241F1A8[];

struct Inventory
{
    byte reserved[0x1690];
    u32 handles[9];

    FORCEINLINE byte* Get(int index) const
    {
        if (static_cast<u32>(index) >= 9)
            return nullptr;
        const u32& handle = handles[index];
        if (handle == 0xffffffff)
            return nullptr;
        const Entry& entry = g_Entities_14241F1A8[handle & 0xffff];
        return entry.serial == (handle >> 16) ? entry.entity : nullptr;
    }
};
}

// @decomp va=0x140b54990 symbol=Ent_FindFlaggedSlot_140B54990 status=cleaned name=FindFlaggedSlot subsys=particles
extern "C" DECOMP_NOINLINE byte* Ent_FindFlaggedSlot_140B54990(Inventory* self)
{
    byte* found = nullptr;
    for (s64 i = 0; i < 9; ++i)
    {
        byte* ent = self->Get(static_cast<int>(i));
        if (!ent)
            continue;
        u32 state = *reinterpret_cast<u32*>(ent + 0x2750) - 1;
        if (state <= 4)
            continue;
        byte* sub = *reinterpret_cast<byte**>(ent + 0x15a8);
        if (*reinterpret_cast<int*>(sub + 0x264) == 2)
            continue;
        if (ent[0x1238])
            found = ent;
    }
    return found;
}
