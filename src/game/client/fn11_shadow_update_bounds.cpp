#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include <intrin.h>

// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast

struct ShadowEntry
{
    u8 pad00[0x98];
    u8* m_pSubObj;
    u8 padA0[0x12C];
    u8 m_bForceVisible;
    u8 pad1CD[0x03];
    float m_bounds[6];
    u8 pad1E8[0x578];
    void* m_pRenderable;
    u16 m_shadowHandle;
    u8 pad76A[0x14A];
    u8 m_bVisible;
    u8 pad8B5[0x03];
    float m_cachedBounds[6];
};

struct ShadowList
{
    ShadowEntry* m_entries[8192];
    u32 m_count;
};

struct ShadowSlot
{
    u32 pad00;
    u32 m_flags;
};

struct ShadowMgr
{
    u8 pad0000[0x1438];
    u64 m_bitsA[128];
    u64 m_bitsB[128];
    u8 pad1C38[0x1008];
    ShadowSlot m_slots[1];
    u8 pad2C48[0x124080];
    u16 m_dirtyList[1];
};

extern "C" ShadowList* g_Global_14171FCF8;
extern "C" ShadowMgr g_Global_16434FF20;
extern "C" volatile long g_Global_16447ABE8;

// Updates shadow visibility bits and queues entries whose world bounds changed.
// @decomp va=0x1407300b0 symbol=Func_1407300B0 status=cleaned name=ShadowList_UpdateBoundsAndVisibility subsys=client_entities
extern "C" DECOMP_NOINLINE void Func_1407300B0()
{
    ShadowList* pList = g_Global_14171FCF8;
    for (u32 i = 0; i < pList->m_count; ++i)
    {
        ShadowEntry* entry = pList->m_entries[i];
        if (entry->m_shadowHandle == 0xFFFF)
            continue;

        typedef u8(__fastcall* QueryFn)(void*, int);
        void* pRenderable = &entry->m_pRenderable;
        int q0 = (*(QueryFn**)pRenderable)[32](pRenderable, 0) != 0;
        int q1 = (*(QueryFn**)pRenderable)[33](pRenderable, 0) != 0;

        bool visible = (entry->m_bForceVisible || entry->m_pSubObj[0x1A7]) && (q0 || q1);

        entry->m_bVisible = visible;
        u16 handle = entry->m_shadowHandle;
        u32 flags = g_Global_16434FF20.m_slots[handle * 2].m_flags;
        u32 sf = flags | 0x100000u;
        u32 nf = flags & ~0x100000u;
        g_Global_16434FF20.m_slots[handle * 2].m_flags = !visible ? sf : nf;

        u16 hA = entry->m_shadowHandle;
        u64 bitA = 1ull << (hA & 0x3F);
        u64* pWordA = &g_Global_16434FF20.m_bitsA[hA >> 6];
        *pWordA = (*pWordA & ~bitA) | ((u64)q0 * bitA);

        u16 hB = entry->m_shadowHandle;
        u64 bitB = 1ull << (hB & 0x3F);
        u64* pWordB = &g_Global_16434FF20.m_bitsB[hB >> 6];
        *pWordB = (*pWordB & ~bitB) | ((u64)q1 * bitB);

        if (!entry->m_bVisible)
        {
            entry->m_cachedBounds[0] = 3.402823466e+38f;
            entry->m_cachedBounds[1] = 3.402823466e+38f;
            entry->m_cachedBounds[2] = 3.402823466e+38f;
            entry->m_cachedBounds[3] = -3.402823466e+38f;
            entry->m_cachedBounds[4] = -3.402823466e+38f;
            entry->m_cachedBounds[5] = -3.402823466e+38f;
        }
        else
        {
            float b0 = entry->m_bounds[0];
            if (!(entry->m_cachedBounds[0] == b0 &&
                  entry->m_cachedBounds[1] == entry->m_bounds[1] &&
                  entry->m_cachedBounds[2] == entry->m_bounds[2] &&
                  entry->m_cachedBounds[3] == entry->m_bounds[3] &&
                  entry->m_cachedBounds[4] == entry->m_bounds[4] &&
                  entry->m_cachedBounds[5] == entry->m_bounds[5]))
            {
                float* dst = entry->m_cachedBounds;
                const float* src = entry->m_bounds;
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = src[3];
                dst[4] = src[4];
                dst[5] = src[5];

                u16 dirtyHandle = entry->m_shadowHandle;
                if (!(g_Global_16434FF20.m_slots[dirtyHandle * 2].m_flags & 0x200000u))
                {
                    g_Global_16434FF20.m_slots[dirtyHandle * 2].m_flags |= 0x200000u;
                    long idx = _InterlockedExchangeAdd(&g_Global_16447ABE8, 1);
                    g_Global_16434FF20.m_dirtyList[idx] = dirtyHandle;
                }
            }
        }

        pList = g_Global_14171FCF8;
    }

    pList->m_count = 0;
}
