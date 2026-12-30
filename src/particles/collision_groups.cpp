#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Collision
{
    u8 pad[0x2f];
    bool enabled;
    u16 handle;
    s16 group;
};

struct DirtyList
{
    u8 pad[0x10400];
    u16 groups[0x4100];
    u32 boundaries[8];
    volatile s16 masks[8];
    volatile s16 combined;
    u16 reserved;
    s32 count;
};
extern "C" DirtyList g_Dirty_14234C4A0;
}

// @decomp va=0x140b74ff0 symbol=UpdateCollisionGroup_140B74FF0 status=cleaned name=sub_140b74ff0 subsys=particles
extern "C" DECOMP_NOINLINE void UpdateCollisionGroup_140B74FF0(Collision* self, u16 mask)
{
    if (!self->enabled)
        return;
    s16 idx = static_cast<volatile Collision*>(self)->group;
    while (idx < 0)
        idx = static_cast<volatile Collision*>(self)->group;
    auto* entry = &g_Dirty_14234C4A0.groups[idx];
    u16 added = static_cast<u16>((~(*entry)) & mask);
    *entry = mask;
    if (!added)
        return;
    _InterlockedOr16(&g_Dirty_14234C4A0.combined, mask);
    s32 i = g_Dirty_14234C4A0.count - 1;
    while (i >= 0)
    {
        u32 cur = g_Dirty_14234C4A0.boundaries[i];
        if (cur <= static_cast<u32>(self->group))
            break;
        _InterlockedOr16(&g_Dirty_14234C4A0.masks[i], mask);
        i--;
    }
}
