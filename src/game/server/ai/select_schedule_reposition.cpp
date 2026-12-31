// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" u8* g_pPlayerTable_165E4B850;
extern "C" s32 SelectSchedule_BackwardDodge_140ED9040(u8*);

namespace
{
struct NpcRef { u8* entity; };
}

// @decomp va=0x140d71150 size=147 symbol=AI_SelectSchedule_Reposition_140D71150 status=cleaned name=SelectSchedule_Reposition subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 AI_SelectSchedule_Reposition_140D71150(NpcRef npc)
{
    u8* self = npc.entity;
    if ((*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x3f8))(self) == nullptr)
        goto finish;
    _ReadBarrier();
    {
        u32 f1 = *reinterpret_cast<u32*>(self + 0x5a34);
        if (!(static_cast<u8>(f1 >> 24) & 1))
            goto finish;
        if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x5a38) >> 3) & 1)
        {
            if (!(static_cast<u8>(f1 >> 7) & 1) || (static_cast<u8>(f1 >> 10) & 1))
                return 0x1b;
        }
        if (static_cast<u8>(f1 >> 26) & 1)
            goto finish;
        s64 slot = *reinterpret_cast<s32*>(self + 0x5b40);
        float val = *reinterpret_cast<float*>(g_pPlayerTable_165E4B850 + slot * 0x1e10 + 0x1974);
        _ReadBarrier();
        if (!(val >= *reinterpret_cast<float*>(self + 0x5ba0)))
            goto finish;
        s32 res = SelectSchedule_BackwardDodge_140ED9040(self);
        _ReadBarrier();
        if (res != 0)
            return res;
    }
finish:
    return 0;
}
