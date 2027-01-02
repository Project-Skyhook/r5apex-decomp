#include "tier0/platform.h"

namespace {
struct LinkNode_8af { u8* ent; u16 pad08; u16 next; u32 pad0C; };
extern "C" u16 g_Head_14233F340;
extern "C" LinkNode_8af* g_pNodes_14233F328;
}

// @decomp va=0x1408af850 size=117 status=cleaned symbol=CollectMaskedEnts_8af850
extern "C" DECOMP_NOINLINE void CollectMaskedEnts_8af850(u8** out, s32* __restrict outCount, s32 maxCount, void* /*unused*/, u64 mask)
{
    u16 cur = g_Head_14233F340;
    while (cur != 0xFFFFu)
    {
        s32 n = *outCount;
        if (n >= maxCount)
            break;
        u8* ent = g_pNodes_14233F328[cur].ent;
        if (*reinterpret_cast<const u64*>(ent + 0x9E8) & mask)
        {
            out[n] = ent;
            *outCount = n + 1;
        }
        cur = g_pNodes_14233F328[cur].next;
    }
}
