// Server-side entity distance updates, vector helpers, render colors, and hierarchy selection.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <float.h>
#include <intrin.h>

struct DistTarget
{
    u8 pad00[0x554];
    Vector m_vecOrigin; // +0x554
    u8 pad560[0x5b0];
    f32 m_flDistSq;     // +0xb10
    u8 m_bDisabled;     // +0xb14
};

struct CUtlVectorDistTarget
{
    DistTarget** m_pMemory; // +0x00
    s64 m_nAlloc;           // +0x08
    s64 m_nGrow;            // +0x10
    s32 m_Size;             // +0x18
};

extern "C" CUtlVectorDistTarget g_DistTargetList;

// Updates each target's cached squared distance to origin (or FLT_MAX if disabled).
// @decomp va=0x140cb7bf0 symbol=DistTargets_UpdateDistances status=cleaned name=DistTargets::UpdateDistances subsys=server_and_world
extern "C" DECOMP_NOINLINE void DistTargets_UpdateDistances(const Vector* origin)
{
    s64 count = g_DistTargetList.m_Size;
    for (s64 i = 0; i < count; ++i)
    {
        DistTarget* ent = g_DistTargetList.m_pMemory[i];
        f32 distSq;
        if (!ent->m_bDisabled)
        {
            f32 dx = ent->m_vecOrigin.x - origin->x;
            f32 dy = ent->m_vecOrigin.y - origin->y;
            f32 dz = ent->m_vecOrigin.z - origin->z;
            distSq = dy * dy + dx * dx + dz * dz;
        }
        else
        {
            distSq = FLT_MAX;
        }
        ent->m_flDistSq = distSq;
    }
}

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T>
static FORCEINLINE s64 UtlMemory_CalcNewAllocationCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = ((1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize);
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = (31 + nBytesItem) / nBytesItem;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

template <typename T>
struct CUtlMemory64
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;

        s64 nAllocationRequested = num;
        s64 nNewAllocationCount = UtlMemory_CalcNewAllocationCount<T>(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));

        if (nNewAllocationCount < nAllocationRequested)
        {
            if (nNewAllocationCount == 0 && nAllocationRequested < 0)
                nNewAllocationCount = -1;
            else
            {
                while (nNewAllocationCount < nAllocationRequested)
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }

        m_nAllocationCount = nNewAllocationCount;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <typename T>
struct CUtlVector64
{
    CUtlMemory64<T> m_Memory; // +0x00
    s32 m_Size;               // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }
};

extern "C" CUtlVector64<void*> g_ServerEntityPtrVec;

// Appends a pointer entry to the global server entity pointer vector and returns its index.
// @decomp va=0x140e5bd80 symbol=ServerEntityPtrVec_AddToTail status=cleaned name=CUtlVector<void*>::AddToTail_Server subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ServerEntityPtrVec_AddToTail(void* unused, void* const* src)
{
    return g_ServerEntityPtrVec.AddToTail(*src);
}

struct CEdictFlags
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobalVars
{
    u8 pad00[0x78];
    CEdictFlags* m_pEdicts; // +0x78
};

extern "C" CGlobalVars* g_pServerGlobals_14D4EC368;

static FORCEINLINE void MarkEdictChanged(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pServerGlobals_14D4EC368->m_pEdicts->m_Flags[idx], 0x200);
}

// Unpacks RGB channels from a variant payload at src+0x10 and updates entity render color (+0xE0..+0xE2).
// @decomp va=0x140cfba90 symbol=Entity_SetColorPacked status=cleaned name=CBaseEntity::SetColorPacked subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetColorPacked(u8* self, const u8* src)
{
    u32 c = *reinterpret_cast<const u32*>(src + 0x10);
    u8 r = static_cast<u8>(c);
    u8 g = static_cast<u8>(c >> 8);
    u8 b = static_cast<u8>(c >> 16);
    if (self[0xe0] != r)
    {
        MarkEdictChanged(self);
        self[0xe0] = r;
    }
    if (self[0xe1] != g)
    {
        MarkEdictChanged(self);
        self[0xe1] = g;
    }
    if (self[0xe2] != b)
    {
        MarkEdictChanged(self);
        self[0xe2] = b;
    }
}

// Updates entity RGB render color bytes at +0xE0..+0xE2, marking the edict dirty per modified channel.
// @decomp va=0x140c30530 symbol=Entity_SetColorRGB status=cleaned name=CBaseEntity::SetColorRGB subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetColorRGB(u8* self, u8 r, u8 g, u8 b)
{
    if (self[0xe0] != r)
    {
        MarkEdictChanged(self);
        self[0xe0] = r;
    }
    if (self[0xe1] != g)
    {
        MarkEdictChanged(self);
        self[0xe1] = g;
    }
    if (self[0xe2] != b)
    {
        MarkEdictChanged(self);
        self[0xe2] = b;
    }
}

struct RangeBounds
{
    s32 lo;    // +0x00
    s32 hi;    // +0x04
    u64 pad08;
    s32 extra; // +0x10
};

struct RangeOwner
{
    u64 pad00;
    RangeBounds* m_pData; // +0x08
};

struct RangePairOutput
{
    u64 pad00;
    s32 aHi[3]; // +0x08
    s32 aLo[2]; // +0x14
    s32 bHi[3]; // +0x1c
    s32 bLo[2]; // +0x28
    u64 z30;    // +0x30
    u32 z38;    // +0x38
    s32 bExtra; // +0x3c
    s32 aExtra; // +0x40
    u32 z44;    // +0x44
};

// Broadcasts bounds (hi, lo, extra) from optional owner a (defaulting to -1/0)
// and required owner b into RangePairOutput.
// @decomp va=0x140d54160 symbol=RangePair_Fill status=cleaned name=RangePair_Fill subsys=server_and_world
extern "C" DECOMP_NOINLINE void RangePair_Fill(const RangeOwner* a, const RangeOwner* b, RangePairOutput* out)
{
    s32 ahi = a ? a->m_pData->hi : -1;
    out->aHi[0] = ahi;
    out->aHi[1] = ahi;
    out->aHi[2] = ahi;
    s32 alo = a ? a->m_pData->lo : -1;
    out->aLo[0] = alo;
    out->aLo[1] = alo;
    s32 bhi = b->m_pData->hi;
    out->bHi[0] = bhi;
    out->bHi[1] = bhi;
    out->bHi[2] = bhi;
    s32 blo = b->m_pData->lo;
    out->bLo[0] = blo;
    out->bLo[1] = blo;
    out->z30 = 0;
    out->z38 = 0;
    out->z44 = 0;
    out->bExtra = b->m_pData->extra;
    out->aExtra = a ? a->m_pData->extra : 0;
}

struct HierarchyNode
{
    u8 pad00[0x5b4];
    u32 m_Flags;            // +0x5b4
    u8 pad5b8[0x558];
    HierarchyNode* m_pPrev; // +0xb10
    HierarchyNode* m_pNext; // +0xb18
    HierarchyNode* m_pAlt;  // +0xb20
};

// Selects the alternate link (+0xB20) when flags & 0x8004 == 0x8004, otherwise next (+0xB18);
// falls back to node if ctx[0x66D0] is set or the target is missing/flagged with bit 0x1.
// @decomp va=0x140caddc0 symbol=HierarchyNode_SelectTarget status=cleaned name=HierarchyNode::SelectTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE HierarchyNode* HierarchyNode_SelectTarget(const u8* ctx, HierarchyNode* node)
{
    if (ctx[0x66d0])
        return node;
    HierarchyNode* first = (node->m_pAlt && (node->m_Flags & 0x8004) == 0x8004) ? node->m_pAlt : node->m_pNext;
    if (!first || (first->m_Flags & 1))
        return node;
    HierarchyNode* second = (node->m_pAlt && (node->m_Flags & 0x8004) == 0x8004) ? node->m_pAlt : node->m_pNext;
    if (!second)
        return nullptr;
    return (second->m_Flags & 1) ? nullptr : second;
}
