// Source Engine Core: Composite vector purge and AddToTail helpers

#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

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
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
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

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18
    u32                      m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        return elem;
    }
};
static_assert(sizeof(CUtlVector<u64, 4>) == 0x20, "CUtlVector");

struct SevenVecRecord
{
    u64                 m_q00;
    u64                 m_q08;
    CUtlVector<u64, 4>  m_Vecs[7]; // +0x10..+0xEF
};
static_assert(sizeof(SevenVecRecord) == 0xF0, "SevenVecRecord");

struct TailThreeVecOwner
{
    u8                 m_pad00[0x10];
    u8                 m_Sub10[0x4070];
    CUtlVector<u64, 4> m_Vecs[3]; // +0x4080, +0x40A0, +0x40C0
};

struct ThreeVecGroup
{
    CUtlVector<u64, 4> m_Vecs[3]; // +0x00, +0x20, +0x40
};

extern "C" void TailSubObj_Dtor(void* p);

extern "C" {

// Purges all 7 vectors of a SevenVecRecord in reverse order.
// @decomp va=0x1401ea550 symbol=SevenVecRecord_Purge status=cleaned name=SevenVecRecord::Purge subsys=engine_core
void SevenVecRecord_Purge(SevenVecRecord* self)
{
    self->m_Vecs[6].ClearAndPurge();
    self->m_Vecs[5].ClearAndPurge();
    self->m_Vecs[4].ClearAndPurge();
    self->m_Vecs[3].ClearAndPurge();
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
}

// Purges the 3 trailing vectors in reverse order and destroys the embedded sub-object.
// @decomp va=0x140223440 symbol=TailThreeVecOwner_Dtor status=cleaned name=TailThreeVecOwner::~TailThreeVecOwner subsys=engine_core
void TailThreeVecOwner_Dtor(TailThreeVecOwner* self)
{
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
    TailSubObj_Dtor(self->m_Sub10);
}

// Purges all 3 vectors of a ThreeVecGroup in reverse order.
// @decomp va=0x1402a9260 symbol=ThreeVecGroup_Purge status=cleaned name=ThreeVecGroup::Purge subsys=engine_core
void ThreeVecGroup_Purge(ThreeVecGroup* self)
{
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
}

// Appends a zero-initialized SevenVecRecord to the vector and returns its index.
// @decomp va=0x1401e95a0 symbol=SevenVecRecord_AddToTail status=cleaned name=CUtlVector<SevenVecRecord>::AddToTail subsys=engine_core
s32 SevenVecRecord_AddToTail(CUtlVector<SevenVecRecord, 1>* self)
{
    s32 elem = self->AddToTailNoInit();
    SevenVecRecord& e = self->m_Memory.m_pMemory[elem];
    for (s32 i = 0; i < 7; ++i)
    {
        e.m_Vecs[i].m_Memory.m_pMemory = nullptr;
        e.m_Vecs[i].m_Memory.m_nAllocationCount = 0;
        e.m_Vecs[i].m_Memory.m_nGrowSize = 0;
        e.m_Vecs[i].m_Size = 0;
    }
    e.m_q00 = 0;
    return elem;
}

} // extern "C"
