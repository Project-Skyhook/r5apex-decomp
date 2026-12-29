// Server-side CUtlVector AddToTail helpers (entity handle and 24-byte struct).

#include "tier0/platform.h"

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

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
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
