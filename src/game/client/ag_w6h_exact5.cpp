// Exact small client entity helpers (wave 6H, batch 5).
#include "tier0/platform.h"

namespace
{
struct EntFlagEntry
{
    u8* m_pEntity;
    u64 m_nFlags;
};

extern "C" {
    extern s32 g_nCallPairCount_5fb;
    extern EntFlagEntry* g_pCallPairItems_5fb;
}
} // namespace

// @decomp va=0x1405fbd10 size=96 status=cleaned symbol=CallPair_5fbd10
extern "C" DECOMP_NOINLINE void CallPair_5fbd10(s32 start)
{
    s32 end = (start + 2 < g_nCallPairCount_5fb) ? (start + 2) : g_nCallPairCount_5fb;
    for (s32 i = start; i < end; ++i)
    {
        if (g_pCallPairItems_5fb[i].m_nFlags & 1)
        {
            u8* ent = g_pCallPairItems_5fb[i].m_pEntity;
            using Fn = void (*)(void*);
            reinterpret_cast<Fn>((*reinterpret_cast<void***>(ent))[0x7A8 / 8])(ent);
        }
    }
}
