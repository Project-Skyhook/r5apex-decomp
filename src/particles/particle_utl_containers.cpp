// Particle memory pool, linked list, red-black tree, and CUtlVector helpers.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "tier0/memalloc_init.h"
#include <string.h>
#include <intrin.h>


// --- particles_clones ---
namespace detail_particles_clones
{
// vector block insertion helper.


struct VectorAllocatorW11Pt
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocatorW11Pt* g_pMemAlloc;
static FORCEINLINE VectorAllocatorW11Pt* CreateGlobalMemAlloc()
{
    return reinterpret_cast<VectorAllocatorW11Pt*>(::CreateGlobalMemAlloc());
}

static FORCEINLINE VectorAllocatorW11Pt* MemAllocW11Pt()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlStorageW11Pt
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)MemAllocW11Pt()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)MemAllocW11Pt()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVectorW11Pt
{
    UtlStorageW11Pt<ElemSize> m_Memory; // +0x00
    s32 m_Size;                         // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};

// @decomp va=0x140b1cfd0 symbol=Vector_InsertBlock277_b1cfd0 status=cleaned name=sub_140b1cfd0 subsys=particles
extern "C" DECOMP_NOINLINE int Vector_InsertBlock277_b1cfd0(UtlVectorW11Pt<277>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}
} // namespace detail_particles_clones

// --- particles_linked_list ---
namespace detail_particles_linked_list
{
// linked list allocator and vector growth helper


struct LinkedAlloc_IMemAlloc_W11
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

extern LinkedAlloc_IMemAlloc_W11* g_pMemAlloc_W11L;

struct LinkedAlloc_Iter_W11
{
    u16 index;
    LinkedAlloc_Iter_W11(u16 i) : index(i) {}
};

template<typename Elem>
struct LinkedAlloc_List_W11
{
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    typename Elem::GrowthType m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_ElementCount;
    u16 m_TotalElements;
    LinkedAlloc_Iter_W11 m_LastAlloc;
    u8 pad_24[4];
    Elem* m_pElements;

    FORCEINLINE bool valid(const LinkedAlloc_Iter_W11& i) const { return i.index < u16(m_nAllocationCount); }
    FORCEINLINE LinkedAlloc_Iter_W11 next(const LinkedAlloc_Iter_W11& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? LinkedAlloc_Iter_W11(idx) : LinkedAlloc_Iter_W11(0xffff);
    }
    FORCEINLINE LinkedAlloc_Iter_W11 first() const
    {
        return !valid(0) ? LinkedAlloc_Iter_W11(0xffff) : LinkedAlloc_Iter_W11(0);
    }
};

struct LinkedAlloc_Elem16_W11
{
    using GrowthType = s64;
    static constexpr bool cacheFirst = false;
    u64 m_Data;
    u16 m_Previous;
    u16 m_Next;
    u32 m_pad0c;
};

template<typename Elem, s64 MinGrow>
static __forceinline void LinkedAlloc_Grow_W11(LinkedAlloc_List_W11<Elem>* self)
{
    s64 nGrowSize = self->m_nGrowSize;
    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_W11L)
            g_pMemAlloc_W11L = MemAlloc_CreateAs<LinkedAlloc_IMemAlloc_W11>();
        self->m_pMemory = (Elem*)g_pMemAlloc_W11L->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_W11L)
            g_pMemAlloc_W11L = MemAlloc_CreateAs<LinkedAlloc_IMemAlloc_W11>();
        self->m_pMemory = (Elem*)g_pMemAlloc_W11L->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 LinkedAlloc_AllocInternal_W11(LinkedAlloc_List_W11<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedAlloc_Iter_W11 candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            LinkedAlloc_Grow_W11<Elem, MinGrow>(self);

            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10)
                    ++overflow;
                return 0xFFFF;
            }
        }
        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10)
                ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = Elem::cacheFirst ? first : self->m_FirstFree;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }
    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

extern LinkedAlloc_List_W11<LinkedAlloc_Elem16_W11> g_list_14236F1B0;
extern int g_overflow_W11L;
extern int g_invalid_W11L;

// @decomp va=0x140bcab80 symbol=UtlLinkedList16_AllocGlobal_140bcab80 status=cleaned name=sub_140bcab80 subsys=particles
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_140bcab80()
{
    return LinkedAlloc_AllocInternal_W11<LinkedAlloc_Elem16_W11, 2>(&g_list_14236F1B0, g_overflow_W11L, g_invalid_W11L);
}

static LinkedAlloc_IMemAlloc_W11* g_pMemAlloc_VecW11;

static FORCEINLINE LinkedAlloc_IMemAlloc_W11* GetMemAlloc_VecW11()
{
    if (!g_pMemAlloc_VecW11)
        g_pMemAlloc_VecW11 = MemAlloc_CreateAs<LinkedAlloc_IMemAlloc_W11>();
    return g_pMemAlloc_VecW11;
}

template <size_t ElemSize, s64 InitCount>
struct UtlMem_W11V
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc_VecW11()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc_VecW11()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize, s64 InitCount>
struct UtlVec_W11V
{
    UtlMem_W11V<ElemSize, InitCount> m_Memory;
    s32 m_Size;

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

// @decomp va=0x140bca490 symbol=UtlVecAddMult_140bca490 status=cleaned name=sub_140bca490 subsys=particles
extern "C" DECOMP_NOINLINE void UtlVecAddMult_140bca490(UtlVec_W11V<32, 1>* self, s32 num)
{
    self->AddMultipleToTail(num);
}
} // namespace detail_particles_linked_list

// --- part1_vec_helpers ---
namespace detail_part1_vec_helpers
{
// Particle vector block helpers and render/settings copy routines.


struct VecMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static VecMemAlloc* g_pMemAlloc;
static FORCEINLINE VecMemAlloc* CreateGlobalMemAlloc()
{
    return reinterpret_cast<VecMemAlloc*>(::CreateGlobalMemAlloc());
}

static FORCEINLINE VecMemAlloc* GetVecMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlVecStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetVecMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetVecMemAlloc()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVecBlock
{
    UtlVecStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                        // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE void Shift(int index, int n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};

// Inserts n uninitialized 32-byte elements at index by growing the vector and shifting the tail.
// @decomp va=0x140b1ce60 symbol=Vector_InsertBlock32_b1ce60 status=cleaned name=CUtlVector32::InsertMultipleBefore subsys=particles
extern "C" DECOMP_NOINLINE int Vector_InsertBlock32_b1ce60(UtlVecBlock<32>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}

struct UtlStringData
{
    char* m_pStr;     // +0x00
    s64 m_nCap;       // +0x08
    s64 m_nGrow;      // +0x10
    s64 m_nLen;       // +0x18
};

extern "C" void sub_14047fa30(UtlStringData* pDst, const char* pSrc, s64 nLen);

struct ParticleSystemSettings
{
    s32 f00;
    s32 f04;
    UtlStringData s08;      // +0x08..+0x28
    s32 f28[8];         // +0x28..+0x48
    UtlStringData s48;      // +0x48..+0x68
    s32 f68[21];        // +0x68..+0xbc
    u8 bBC;             // +0xbc
    u8 _padBD[3];
    s32 fC0;            // +0xc0
    u8 bC4[7];          // +0xc4..+0xcb
    u8 _padCB;
    s32 fCC[8];         // +0xcc..+0xec
    u8 bEC[7];          // +0xec..+0xf3
    u8 _padF3;
    s32 fF4;            // +0xf4
    u8 bF8[5];          // +0xf8..+0xfd
    u8 _padFD[3];
    s32 f100;           // +0x100
    u8 b104;            // +0x104
    u8 _pad105[3];

    DECOMP_NOINLINE ParticleSystemSettings(const ParticleSystemSettings& o)
        : f00(o.f00), f04(o.f04)
    {
        sub_14047fa30(&s08, o.s08.m_pStr, o.s08.m_nLen);
        for (s32 i = 0; i < 8; ++i) f28[i] = o.f28[i];
        sub_14047fa30(&s48, o.s48.m_pStr, o.s48.m_nLen);
        for (s32 i = 0; i < 21; ++i) f68[i] = o.f68[i];
        bBC = o.bBC;
        fC0 = o.fC0;
        for (s32 i = 0; i < 7; ++i) bC4[i] = o.bC4[i];
        for (s32 i = 0; i < 8; ++i) fCC[i] = o.fCC[i];
        for (s32 i = 0; i < 7; ++i) bEC[i] = o.bEC[i];
        fF4 = o.fF4;
        for (s32 i = 0; i < 5; ++i) bF8[i] = o.bF8[i];
        f100 = o.f100;
        b104 = o.b104;
    }
};

// Copies all particle system settings fields and both CUtlString members from pSrc to pDst.
// @decomp va=0x140b11c80 symbol=ParticleSysSettings_Copy_140b11c80 status=cleaned name=ParticleSystemSettings::Copy subsys=particles
extern "C" DECOMP_NOINLINE ParticleSystemSettings* ParticleSysSettings_Copy_140b11c80(ParticleSystemSettings* pDst, const ParticleSystemSettings* pSrc)
{
    pDst->f00 = pSrc->f00;
    pDst->f04 = pSrc->f04;
    sub_14047fa30(&pDst->s08, pSrc->s08.m_pStr, pSrc->s08.m_nLen);
    for (s32 i = 0; i < 8; ++i) pDst->f28[i] = pSrc->f28[i];
    sub_14047fa30(&pDst->s48, pSrc->s48.m_pStr, pSrc->s48.m_nLen);
    for (s32 i = 0; i < 21; ++i) pDst->f68[i] = pSrc->f68[i];
    pDst->bBC = pSrc->bBC;
    pDst->fC0 = pSrc->fC0;
    for (s32 i = 0; i < 7; ++i) pDst->bC4[i] = pSrc->bC4[i];
    for (s32 i = 0; i < 8; ++i) pDst->fCC[i] = pSrc->fCC[i];
    for (s32 i = 0; i < 7; ++i) pDst->bEC[i] = pSrc->bEC[i];
    pDst->fF4 = pSrc->fF4;
    for (s32 i = 0; i < 5; ++i) pDst->bF8[i] = pSrc->bF8[i];
    pDst->f100 = pSrc->f100;
    pDst->b104 = pSrc->b104;
    return pDst;
}
} // namespace detail_part1_vec_helpers

// --- particle_pool ---
namespace detail_particle_pool
{
// Particle memory pool block allocator.


struct IMemAlloc_PP
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_PP* g_pMemAlloc;
static FORCEINLINE IMemAlloc_PP* CreateGlobalMemAlloc()
{
    return reinterpret_cast<IMemAlloc_PP*>(::CreateGlobalMemAlloc());
}
extern "C" void OutOfMem_140464c60(const char* msg);
extern "C" const char g_OomMsg_f41e50[];

static FORCEINLINE IMemAlloc_PP* GetMemAlloc_PP()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_PP
{
    PoolBlob_PP* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool64_PP
{
    PoolBlob_PP* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

// Allocates a new 64-byte-block memory slab rounded up to the pool growth step and appends it to the blob chain.
// @decomp va=0x140f41e50 symbol=MemPool64_AddBlob_f41e50 status=cleaned name=MemPool64::AddBlob subsys=particles
extern "C" DECOMP_NOINLINE void MemPool64_AddBlob_f41e50(MemPool64_PP* self, s64 numBlocks)
{
    s64 b = self->m_BlocksPerBlob;
    if (!b)
        b = self->m_NumAllocated ? self->m_NumAllocated : 1;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    self->m_NumAllocated += b;
    PoolBlob_PP* pBlob = (PoolBlob_PP*)GetMemAlloc_PP()->Alloc(sizeof(PoolBlob_PP) + (size_t)b * 64);
    if (!pBlob)
        OutOfMem_140464c60(g_OomMsg_f41e50);
    PoolBlob_PP* head = self->m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        self->m_pHead = pBlob;
        return;
    }
    PoolBlob_PP* cur = head;
    PoolBlob_PP* next = cur->m_pPrev;
    if (next)
    {
        do
        {
            cur = next;
            next = next->m_pPrev;
        } while (next);
    }
    cur->m_pPrev = pBlob;
}
} // namespace detail_particle_pool

// --- particle_tiny ---
namespace detail_particle_tiny
{
// Particle-side tiny integer helpers.


struct CEdictFlags_PT
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_PT
{
    u8 pad00[0x78];
    CEdictFlags_PT* m_pEdicts; // +0x78
};

extern "C" CGlobals_PT* g_pGlobals_PT;
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);

static FORCEINLINE void MarkChanged_PT(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_PT->m_pEdicts->m_Flags[idx], 0x200);
}

struct TreeNode_PT
{
    u8 pad00[0x18];
    s32 parent; // +0x18
    s32 left;   // +0x1c
    s32 right;  // +0x20
    u8 red;     // +0x24
    u8 pad25[3];
};
static_assert(sizeof(TreeNode_PT) == 0x28, "Tree node stride");
static_assert(offsetof(TreeNode_PT, red) == 0x24, "Tree color offset");

struct Tree_PT
{
    u8 pad00[0x18];
    TreeNode_PT* nodes; // +0x18
};

// Performs a left rotation at node index x in an indexed binary search tree, updating *root when needed.
// @decomp va=0x140f7a630 symbol=Tree_RotateLeft_f7a630 status=cleaned name=CRBTree::RotateLeft subsys=particles
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_f7a630(Tree_PT* self, s32 x, s32* root)
{
    TreeNode_PT* nodes = self->nodes;
    s32 y = nodes[x].right;
    if (!y)
        return;
    s32 yl = nodes[y].left;
    nodes[x].right = yl;
    if (yl)
        self->nodes[yl].parent = x;
    nodes[y].parent = nodes[x].parent;
    if (nodes[x].parent > 0)
    {
        if (x == self->nodes[nodes[x].parent].left)
            self->nodes[nodes[x].parent].left = y;
        else
            self->nodes[nodes[x].parent].right = y;
    }
    else
    {
        *root = y;
    }
    nodes[y].left = x;
    nodes[x].parent = y;
}

// Performs a right rotation at node index x in an indexed binary search tree, updating *root when needed.
// @decomp va=0x140f7a6e0 symbol=Tree_RotateRight_f7a6e0 status=cleaned name=CRBTree::RotateRight subsys=particles
extern "C" DECOMP_NOINLINE void Tree_RotateRight_f7a6e0(Tree_PT* self, s32 x, s32* root)
{
    TreeNode_PT* nodes = self->nodes;
    s32 y = nodes[x].left;
    if (!y)
        return;
    s32 yr = nodes[y].right;
    nodes[x].left = yr;
    if (yr)
        self->nodes[yr].parent = x;
    nodes[y].parent = nodes[x].parent;
    if (nodes[x].parent > 0)
    {
        if (x == self->nodes[nodes[x].parent].right)
            self->nodes[nodes[x].parent].right = y;
        else
            self->nodes[nodes[x].parent].left = y;
    }
    else
    {
        *root = y;
    }
    nodes[y].right = x;
    nodes[x].parent = y;
}

// Unlinks node z from the tree rooted at *root and restores the red-black invariants.
// @decomp va=0x140f79ff0 size=979 symbol=TreeRemove_140F79FF0 status=cleaned name=CRBTree::Remove subsys=particles
extern "C" DECOMP_NOINLINE void TreeRemove_140F79FF0(Tree_PT* self, s32 z, s32* root)
{
    TreeNode_PT* nodes = self->nodes;
    TreeNode_PT* zn = &nodes[z];
    s32 y;
    TreeNode_PT* yn;
    if (zn->left && (y = zn->right) != 0)
    {
        yn = &nodes[y];
        while (yn->left)
        {
            y = yn->left;
            yn = &nodes[y];
        }
    }
    else
    {
        y = z;
        yn = zn;
    }

    s32 x = yn->left;
    if (x || (x = yn->right) != 0)
        nodes[x].parent = yn->parent;

    if (!yn->parent)
    {
        *root = x;
    }
    else
    {
        TreeNode_PT* p = &self->nodes[yn->parent];
        if (y == p->left)
            p->left = x;
        else
            p->right = x;
    }

    u8 wasRed = yn->red;
    if (y != z)
    {
        yn->parent = zn->parent;
        if (yn->parent > 0)
        {
            TreeNode_PT* p = &self->nodes[yn->parent];
            if (p->left == z)
                p->left = y;
            else
                p->right = y;
        }
        else
        {
            *root = y;
        }
        yn->left = zn->left;
        if (yn->left > 0)
            self->nodes[yn->left].parent = y;
        yn->right = zn->right;
        if (yn->right > 0)
            self->nodes[yn->right].parent = y;
        yn->red = zn->red;
    }

    if (!wasRed)
    {
        while (x != *root)
        {
            TreeNode_PT* n = self->nodes;
            TreeNode_PT* xn = &n[x];
            if (xn->red)
                break;
            s32 p = xn->parent;
            if (x == n[p].left)
            {
                s32 w = n[p].right;
                if (n[w].red)
                {
                    n[w].red = 0;
                    self->nodes[xn->parent].red = 1;
                    Tree_RotateLeft_f7a630(self, xn->parent, root);
                    p = xn->parent;
                    n = self->nodes;
                    w = n[p].right;
                }
                TreeNode_PT* wn = &n[w];
                s32 wl = wn->left;
                if (!n[wl].red && !n[wn->right].red)
                {
                    wn->red = 1;
                    x = xn->parent;
                    continue;
                }
                if (!n[n[w].right].red)
                {
                    n[wl].red = 0;
                    PointerOps::ThroughSimd(self->nodes)[w].red = 1;
                    Tree_RotateRight_f7a6e0(self, w, root);
                    p = xn->parent;
                    n = self->nodes;
                    w = n[p].right;
                }
                n[w].red = n[p].red;
                self->nodes[xn->parent].red = 0;
                self->nodes[self->nodes[w].right].red = 0;
                Tree_RotateLeft_f7a630(self, xn->parent, root);
                break;
            }
            else
            {
                s32 w = n[p].left;
                if (n[w].red)
                {
                    n[w].red = 0;
                    self->nodes[xn->parent].red = 1;
                    Tree_RotateRight_f7a6e0(self, xn->parent, root);
                    p = xn->parent;
                    n = self->nodes;
                    w = n[p].left;
                }
                TreeNode_PT* wn = &n[w];
                s32 wr = wn->right;
                if (!n[wr].red && !n[wn->left].red)
                {
                    wn->red = 1;
                    x = xn->parent;
                    continue;
                }
                if (!n[n[w].left].red)
                {
                    n[wr].red = 0;
                    PointerOps::ThroughSimd(self->nodes)[w].red = 1;
                    Tree_RotateLeft_f7a630(self, w, root);
                    p = xn->parent;
                    n = self->nodes;
                    w = n[p].left;
                }
                n[w].red = n[p].red;
                self->nodes[xn->parent].red = 0;
                self->nodes[self->nodes[w].left].red = 0;
                Tree_RotateRight_f7a6e0(self, xn->parent, root);
                break;
            }
        }
        self->nodes[*root].red = 0;
    }
}

struct LinkNode_PT
{
    u64 data;
    u16 prev; // +0x08
    u16 next; // +0x0a
    u32 pad;
}; // size 0x10

extern "C" LinkNode_PT* g_pNodes_bcb2e0;
extern "C" u16 g_nCap_bcb2e0;
extern "C" u16 g_nMaxUsed_bcb2e0;
extern "C" u16 g_nHead_bcb2e0;
extern "C" u16 g_nTail_bcb2e0;
extern "C" u16 g_nCount_bcb2e0;

struct TeamFlags_PT
{
    u8 pad00[0x8028];
    u64 m_Bits[2]; // +0x8028
};

extern "C" TeamFlags_PT g_TeamFlags_bb6760;
extern "C" u8* g_pWorldEnt_bb6760;
extern "C" const char g_szTeamErr_bb6760[];

struct AttrDesc_PT
{
    s32 m_nOffset; // +0x00
    s32 m_nStride; // +0x04
};

extern "C" AttrDesc_PT g_AttrDesc_b8ab40;
} // namespace detail_particle_tiny

