// @decomp-ltcg
// Source Engine (ODE): Sweep-and-prune space cleanGeoms with pooled temporary array allocation.

#include "tier0/platform.h"

namespace OdeCleanGeoms
{
struct Geom
{
    struct VTable
    {
        void* pad0[1];
        void (*ComputeAABB)(Geom*); // 0x08
    }* vtable;
    u8 pad08[0x0c];
    int m_nSweepId;      // 0x14
    u8 pad18[0x08];
    Geom* m_pNext;       // 0x20
    u8 pad28[0x10];
    u32 m_nFlags;        // 0x38
    u8 pad3c[0xdc];
    u32 m_nCollideBits;  // 0x118
};

struct Space
{
    u8 pad00[0x2e98];
    Geom* m_pFirst;      // 0x2e98
};

struct ActiveObjects
{
    u8 pad00[0x3f020];
    u64 m_Masks[0x400];  // 0x3f020
    u8 m_41020[0x30e48]; // 0x41020
    u32 m_nRevision;     // 0x71e68
};

struct ArenaNode
{
    u8* m_pPtr;          // 0x00
    u64 m_nSize;         // 0x08 (bit 31 = free flag)
    int m_nPrev;         // 0x10
    int m_nNext;         // 0x14
    int m_nColor;        // 0x18
    int m_nLeft;         // 0x1c
    int m_nRight;        // 0x20
    int m_nPad;          // 0x24
};
static_assert(sizeof(ArenaNode) == 0x28, "ArenaNode size");

struct Arena
{
    u8 pad00[0x18];
    ArenaNode* m_pNodes; // 0x18
    int m_nListHead;     // 0x20
    int m_nFreeList;     // 0x24
    u64 m_nUsedBytes;    // 0x28
    int m_nUsedCount;    // 0x30
    u32 pad34;           // 0x34
    u64 m_nFreeBytes;    // 0x38
    int m_nFreeCount;    // 0x40
    int m_nPoolFree;     // 0x44
    int m_nUsedRoot;     // 0x48
    int m_nFreeRoot;     // 0x4c
    u8 pad50[8];
    bool m_bInClean;     // 0x58
};

extern "C" void* ArenaAlloc_140F79CB0(Arena* arena, size_t size);
extern "C" void TreeRemove_140F79FF0(Arena* arena, int idx, int* root);
extern "C" void TreeInsert_140F7A3D0(Arena* arena, int idx, int flag);

struct Unused {};

extern "C"
{
void RemoveGeom(int* pIdx);
void InsertGeoms(Geom** arr, int count);
void RemoveGeomServer(int* pIdx);
void InsertGeomsServer(Geom** arr, int count);

static DECOMP_NOINLINE void RemoveGeom_140AA3070(Unused, int* pIdx) { RemoveGeom(pIdx); }
static DECOMP_NOINLINE void InsertGeoms_140AA2FD0(Unused, Geom** arr, int count) { InsertGeoms(arr, count); }
static DECOMP_NOINLINE void RemoveGeom_140F6AF20(Unused, int* pIdx) { RemoveGeomServer(pIdx); }
static DECOMP_NOINLINE void InsertGeoms_140F6AE80(Unused, Geom** arr, int count) { InsertGeomsServer(arr, count); }
}

extern "C" ActiveObjects* g_ActiveObjects_141723888;
extern "C" Arena g_Arena_1423476C0;
extern "C" Geom* g_SpecialGeom_14D4E6D38;
extern "C" void UpdateGeoms_140AA3C70(void* ctx, Geom** arr, int count);

extern "C" ActiveObjects* g_ActiveObjects_14172BFB0;
extern "C" Arena g_Arena_1427C5680;
extern "C" Geom* g_SpecialGeom_14D4ED1D8;
extern "C" void UpdateGeoms_140F6BA40(void* ctx, Geom** arr, int count);

static FORCEINLINE void ArenaFree(Arena* arena, void* ptr)
{
    ArenaNode* nodes = arena->m_pNodes;
    if (!ptr)
        return;
    int idx = arena->m_nUsedRoot;
    ArenaNode* node;
    while (idx != 0)
    {
        node = &nodes[idx];
        if (node->m_pPtr == ptr)
            goto found;
        if (ptr < node->m_pPtr)
            idx = node->m_nLeft;
        else
            idx = node->m_nRight;
    }
    return;
found:
    TreeRemove_140F79FF0(arena, idx, &arena->m_nUsedRoot);
    u64 sz = node->m_nSize;
    arena->m_nUsedBytes -= sz;
    arena->m_nFreeBytes += node->m_nSize;
    --arena->m_nUsedCount;
    ++arena->m_nFreeCount;

    int prev = node->m_nPrev;
    if (prev >= 0)
    {
        u64 prevSize = arena->m_pNodes[prev].m_nSize;
        if (prevSize & 0x80000000ull)
        {
            prevSize = static_cast<u32>(prevSize) & ~0x80000000u;
            TreeRemove_140F79FF0(arena, prev, &arena->m_nFreeRoot);
            --arena->m_nFreeCount;
            ++arena->m_nPoolFree;
            ArenaNode* pNodes = arena->m_pNodes;
            int pNext = pNodes[prev].m_nNext;
            ArenaNode* pn = &pNodes[prev];
            int pPrev = pn->m_nPrev;
            if (pNext >= 0)
                arena->m_pNodes[pNext].m_nPrev = pPrev;
            else
                arena->m_nListHead = pPrev;
            if (pn->m_nPrev >= 0)
                arena->m_pNodes[pn->m_nPrev].m_nNext = pn->m_nNext;
            pn->m_nSize = 0;
            pn->m_pPtr = reinterpret_cast<u8*>(static_cast<u64>(-1));
            pn->m_nPrev = arena->m_nFreeList;
            pn->m_nNext = -1;
            arena->m_nFreeList = prev;
            node->m_nSize += prevSize;
        }
    }

    int next = node->m_nNext;
    if (next > 0)
    {
        u64 nextSize = arena->m_pNodes[next].m_nSize;
        if (nextSize & 0x80000000ull)
        {
            nextSize = static_cast<u32>(nextSize) & ~0x80000000u;
            TreeRemove_140F79FF0(arena, next, &arena->m_nFreeRoot);
            --arena->m_nFreeCount;
            ++arena->m_nPoolFree;
            ArenaNode* nNodes = arena->m_pNodes;
            int nNext = nNodes[next].m_nNext;
            ArenaNode* nn = &nNodes[next];
            int nPrev = nn->m_nPrev;
            if (nNext >= 0)
                arena->m_pNodes[nNext].m_nPrev = nPrev;
            else
                arena->m_nListHead = nPrev;
            if (nn->m_nPrev >= 0)
                arena->m_pNodes[nn->m_nPrev].m_nNext = nn->m_nNext;
            nn->m_nSize = 0;
            nn->m_pPtr = reinterpret_cast<u8*>(static_cast<u64>(-1));
            nn->m_nPrev = arena->m_nFreeList;
            nn->m_nNext = -1;
            arena->m_nFreeList = next;
            node->m_nSize += nextSize;
            node->m_pPtr -= nextSize;
        }
    }

    node->m_nSize |= 0x80000000ull;
    TreeInsert_140F7A3D0(arena, idx, 0);
}

template<bool IsServer>
static FORCEINLINE void CleanGeoms(Space* space)
{
    ActiveObjects*& activePtr = IsServer ? g_ActiveObjects_14172BFB0 : g_ActiveObjects_141723888;
    Arena& arena = IsServer ? g_Arena_1427C5680 : g_Arena_1423476C0;
    Geom*& specialGeom = IsServer ? g_SpecialGeom_14D4ED1D8 : g_SpecialGeom_14D4E6D38;

    activePtr->m_nRevision += 2;
    int newCount = 0;
    int updateCount = 0;
    arena.m_bInClean = true;
    Geom** newGeoms = reinterpret_cast<Geom**>(ArenaAlloc_140F79CB0(&arena, 0x2000));
    Geom** updateList = reinterpret_cast<Geom**>(ArenaAlloc_140F79CB0(&arena, 0x2000));

    for (Geom* g = space->m_pFirst; g; g = g->m_pNext)
    {
        u32 flags = g->m_nFlags;
        if (!(flags & 1))
            break;
        if (flags & 2)
        {
            g->vtable->ComputeAABB(g);
            g->m_nFlags &= ~2u;
            flags = g->m_nFlags;
        }
        flags &= ~1u;
        g->m_nFlags = flags;
        if ((flags & 8) && g != specialGeom && (g->m_nCollideBits & ~1u))
        {
            if (g->m_nSweepId == -1)
                newGeoms[newCount++] = g;
            else
                updateList[updateCount++] = g;
        }
        else if (g->m_nSweepId != -1)
        {
            if (IsServer)
                RemoveGeom_140F6AF20({}, &g->m_nSweepId);
            else
                RemoveGeom_140AA3070({}, &g->m_nSweepId);
        }
    }

    if (updateCount > 0)
    {
        ActiveObjects* active = activePtr;
        for (int i = 0; i < updateCount; ++i)
            active->m_Masks[updateList[i]->m_nSweepId] |= 1;
        if (IsServer)
            UpdateGeoms_140F6BA40(active->m_41020, updateList, updateCount);
        else
            UpdateGeoms_140AA3C70(active->m_41020, updateList, updateCount);
    }
    if (newCount > 0)
    {
        if (IsServer)
            InsertGeoms_140F6AE80({}, newGeoms, newCount);
        else
            InsertGeoms_140AA2FD0({}, newGeoms, newCount);
    }

    ArenaFree(&arena, updateList);
    ArenaFree(&arena, newGeoms);
    arena.m_bInClean = false;
}
} // namespace OdeCleanGeoms

// @decomp va=0x140aa4470 symbol=SweepSpace_CleanGeoms_140AA4470 status=cleaned name=SweepSpace::cleanGeoms subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SweepSpace_CleanGeoms_140AA4470(OdeCleanGeoms::Space* space)
{
    OdeCleanGeoms::CleanGeoms<false>(space);
}

// @decomp va=0x140f6c560 symbol=SweepSpace_CleanGeoms_140F6C560 status=cleaned name=SweepSpace::cleanGeoms subsys=particles
extern "C" DECOMP_NOINLINE void SweepSpace_CleanGeoms_140F6C560(OdeCleanGeoms::Space* space)
{
    OdeCleanGeoms::CleanGeoms<true>(space);
}
