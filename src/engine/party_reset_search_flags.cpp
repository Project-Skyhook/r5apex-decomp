// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct MatchHandleSlot
{
    u8  m_pad00[0x14];
    u32 m_nHandle; // +0x14
    u8  m_pad18[0x560];
};
static_assert(sizeof(MatchHandleSlot) == 0x578, "MatchHandleSlot");

struct MatchHandleEntry
{
    void* m_pObj;   // +0x00
    s32*  m_pState; // +0x08
};

struct MatchSearchObj
{
    s32 m_nState;  // +0x00
    u32 m_nToken;  // +0x04
    u8  m_pad08[0x490];
    s32 m_nFlags;  // +0x498
};

extern "C" {
extern MatchHandleSlot  g_MatchHandleSlots_14C064480[];
extern MatchHandleEntry g_MatchHandleEntries_14C113490[];
extern volatile long    g_nMatchSearchSeq_14C05F53C;
}

static DECOMP_NOINLINE void Matchmaking_AbortSearchHandle_14032A670(u32 h)
{
    u32 idx = h & 0xFFFF;
    if (idx <= 0x200 && g_MatchHandleSlots_14C064480[idx].m_nHandle == h)
    {
        MatchHandleEntry* pEnt = &g_MatchHandleEntries_14C113490[idx];
        if (pEnt)
        {
            MatchSearchObj* pObj = (MatchSearchObj*)pEnt->m_pObj;
            if (pObj->m_nState != 3 && pObj->m_nState != 0)
            {
                u16 low = (u16)pObj->m_nToken;
                u32 seq = (u32)_InterlockedIncrement(&g_nMatchSearchSeq_14C05F53C);
                ((MatchSearchObj*)pEnt->m_pObj)->m_nToken = (seq << 16) | low;
                ((MatchSearchObj*)pEnt->m_pObj)->m_nFlags = 0;
                ((MatchSearchObj*)pEnt->m_pObj)->m_nState = 3;
            }
        }
    }
}

struct SearchManager
{
    struct Methods
    {
        void* pad00[16];
        void (*Reset)(SearchManager*, int);
    }* methods;
};

struct SearchSlot
{
    bool active;
    bool cancelled;
    byte reserved[0xed0e];
    u32 handle;
    byte tail[0xf840 - 0xed14];
};
static_assert(sizeof(SearchSlot) == 0xf840, "Search slot stride");
extern "C" SearchManager* g_SearchA_141872B18;
extern "C" SearchManager* g_SearchB_14173E758;
extern "C" byte g_Status_14B37C530[0x1c4];
extern "C" SearchSlot g_Slots_162C612E8[130];
extern "C" u16 g_SearchFlags_141845E62;
extern "C" void Party_UpdatePartySearchStatus_140332360(void*);

static FORCEINLINE void ResetSearches()
{
    g_SearchA_141872B18->methods->Reset(g_SearchA_141872B18, 0);
    g_SearchB_14173E758->methods->Reset(g_SearchB_14173E758, 0);
    memset(g_Status_14B37C530, 0, sizeof(g_Status_14B37C530));
    Party_UpdatePartySearchStatus_140332360(g_Status_14B37C530);
    auto* slotPtr = g_Slots_162C612E8;
    for (size_t remaining = 130; remaining > 0; --remaining, ++slotPtr)
    {
        auto& slot = *slotPtr;
        if (slot.active)
        {
            slot.cancelled = true;
            Matchmaking_AbortSearchHandle_14032A670(slot.handle);
            slot.active = false;
        }
    }
}
}

// @decomp va=0x140249820 symbol=Party_ResetSearchFlags status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Party_ResetSearchFlags()
{
    auto* flags = reinterpret_cast<byte*>(&g_SearchFlags_141845E62);
    flags[0] = flags[1] = 0;
    ResetSearches();
}

// @decomp va=0x140249790 symbol=Party_AbortAllSearches status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Party_AbortAllSearches()
{
    ResetSearches();
}
