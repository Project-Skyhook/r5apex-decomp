// Server-side CUtlVector growth/append helpers, entity list registration, and memory pool slab allocation.

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void ConstructPairItem(void* p);

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct CUtlMemorySized
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, (s64)ElemSize);
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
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
            m_pMemory = (u8*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

struct CUtlVectorPair16
{
    CUtlMemorySized<16> m_Memory;
    s32 m_Size;
};

extern "C" CUtlVectorPair16 g_GlobalPair16Vec;

// Appends a 16-byte entry to g_GlobalPair16Vec, initializes the member at +0x8, and returns its index.
// @decomp va=0x140d855a0 symbol=GlobalPair16Vec_AddToTail status=cleaned name=CUtlVector<Pair16>::AddToTail_Global subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 GlobalPair16Vec_AddToTail()
{
    s32 elem = g_GlobalPair16Vec.m_Size;
    s64 need = (s64)(elem + 1) - g_GlobalPair16Vec.m_Memory.m_nAllocationCount;
    if (need > 0)
        g_GlobalPair16Vec.m_Memory.EnsureCapacity((s64)(elem + 1));
    g_GlobalPair16Vec.m_Size++;
    ConstructPairItem(g_GlobalPair16Vec.m_Memory.m_pMemory + (s64)elem * 16 + 8);
    return elem;
}

struct CUtlVectorPtr
{
    CUtlMemorySized<8> m_Memory;
    s32 m_Size;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    f32 curtime; // +0x10
};

extern "C" CGlobalVars* g_pServerGlobals_14D4EC368;
extern "C" s32 g_CachedEntityDescOffset;
extern "C" CUtlVectorPtr g_RegisteredEntityList;
extern "C" void SetCollisionFlag(void* sub, s32 flag);
extern "C" void SetNextThink(void* ent, f32 when, s32 slot);
extern "C" void InitEntityObj(void* ent);

// Clears collision flag, schedules optional think delay (+0xB1C), caches descriptor offset,
// and appends ent to g_RegisteredEntityList.
// @decomp va=0x140e0ad80 symbol=Entity_RegisterInGlobalList status=cleaned name=Entity::RegisterInGlobalList subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_RegisterInGlobalList(u8* ent)
{
    SetCollisionFlag(ent + 0x328, 0);
    f32 delay = *reinterpret_cast<f32*>(ent + 0xb1c);
    if (delay > 0.0f)
        SetNextThink(ent, delay + g_pServerGlobals_14D4EC368->curtime, 0);
    InitEntityObj(ent);
    if (g_CachedEntityDescOffset == 0)
    {
        u8* desc = reinterpret_cast<u8*(*)(void*)>((*reinterpret_cast<void***>(ent))[0x18 / 8])(ent);
        g_CachedEntityDescOffset = *reinterpret_cast<s32*>(desc + 0x18);
    }
    s32 elem = g_RegisteredEntityList.m_Size;
    s64 need = (s64)(elem + 1) - g_RegisteredEntityList.m_Memory.m_nAllocationCount;
    if (need > 0)
        g_RegisteredEntityList.m_Memory.Grow(need);
    u8* mem = g_RegisteredEntityList.m_Memory.m_pMemory;
    g_RegisteredEntityList.m_Size++;
    reinterpret_cast<void**>(mem)[elem] = ent;
}

extern "C" void ReportOutOfMemory(const char* msg);
extern "C" const char g_szPoolOomMsg[];

struct PoolBlobHeader
{
    PoolBlobHeader* m_pPrev;
    s64 m_NumBlocks;
};

struct CMemoryPool24
{
    PoolBlobHeader* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

extern "C" CMemoryPool24 g_MemPool24;

// Allocates a new slab of 24-byte blocks (rounded up to a multiple of m_BlocksPerBlob)
// and appends it to the tail of g_MemPool24's intrusive blob chain.
// @decomp va=0x140d87c20 symbol=MemPool24_AddBlob status=cleaned name=CMemoryPool24::AddBlob subsys=server_and_world
extern "C" DECOMP_NOINLINE void MemPool24_AddBlob(s64 numBlocks)
{
    s64 b = g_MemPool24.m_BlocksPerBlob;
    if (!b)
        b = g_MemPool24.m_NumAllocated ? g_MemPool24.m_NumAllocated : 2;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    g_MemPool24.m_NumAllocated += b;
    PoolBlobHeader* pBlob = (PoolBlobHeader*)GetMemAlloc()->Alloc(sizeof(PoolBlobHeader) + (size_t)b * 24);
    if (!pBlob)
        ReportOutOfMemory(g_szPoolOomMsg);
    PoolBlobHeader* head = g_MemPool24.m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        g_MemPool24.m_pHead = pBlob;
        return;
    }
    PoolBlobHeader* cur = head;
    PoolBlobHeader* next = cur->m_pPrev;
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

template <typename T>
struct CUtlMemory
{
    T* m_pMemory;           // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, sizeof(T));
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
struct CUtlVector
{
    CUtlMemory<T> m_Memory; // +0x00
    s32 m_Size;             // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }
};

struct Elem24 { u64 a, b, c; };
struct EntHandleHolder { u8 pad00[8]; u32 m_hEnt; };

extern "C" CUtlVector<u32> g_ServerHandleVec;
extern "C" CUtlVector<Elem24> g_ServerElem24Vec;

// Appends ent->m_hEnt (or INVALID_EHANDLE_INDEX if ent is null) to g_ServerHandleVec.
// @decomp va=0x140dedd80 symbol=ServerHandleVec_AddToTail status=cleaned name=CUtlVector<EHANDLE>::AddToTail_Server subsys=server_and_world
extern "C" DECOMP_NOINLINE void ServerHandleVec_AddToTail(EntHandleHolder* ent)
{
    u32 h = ent ? ent->m_hEnt : 0xffffffffu;
    g_ServerHandleVec.AddToTail(h);
}

// Appends a 24-byte struct entry to g_ServerElem24Vec and returns its index.
// @decomp va=0x140d85750 symbol=ServerElem24Vec_AddToTail status=cleaned name=CUtlVector<Elem24>::AddToTail_Server subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 ServerElem24Vec_AddToTail(void* unused, const Elem24* src)
{
    return g_ServerElem24Vec.AddToTail(*src);
}
