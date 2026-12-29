// @decomp-flags /d2SSAOptimizer-
// Client entity helpers compiled with SSA optimizer disabled.
#include "tier0/platform.h"

namespace
{
struct CVarInt_s1
{
    u8 pad00[0x6C];
    s32 m_nValue;
};

struct Entry_912a40_s1
{
    u8 pad00[0x0C];
    u8 m_bActive;
    u8 pad0D[0x0F];
    u32 m_nFlags;
};
static_assert(sizeof(Entry_912a40_s1) == 0x20, "Entry_912a40 size");

extern "C" {
    extern CVarInt_s1* g_pCVar_912a40_s1;
    extern u32 g_nCount_912a40_s1;
    extern Entry_912a40_s1* g_pEntries_912a40_s1;
    extern u32* g_pRefs_912a40_s1;
}
} // namespace

// @decomp va=0x140912a40 size=105 status=cleaned symbol=MarkStaleEntries_912a40
extern "C" DECOMP_NOINLINE void MarkStaleEntries_912a40()
{
    u32 count = g_nCount_912a40_s1;
    s32 maxAge = g_pCVar_912a40_s1->m_nValue;
    if (maxAge < 0)
        maxAge = 0;
    if (count == 0)
        return;
    Entry_912a40_s1* entry = g_pEntries_912a40_s1;
    u32* ref = g_pRefs_912a40_s1;
    for (u32 i = 0; i < count; ++i, ++entry, ++ref)
    {
        if (entry->m_bActive && (*ref - (entry->m_nFlags & 0xFFu)) > static_cast<u32>(maxAge))
            entry->m_nFlags |= 0x80000000u;
        else
            entry->m_nFlags &= 0x7FFFFFFFu;
    }
}
