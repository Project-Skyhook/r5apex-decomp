// Source Engine Core: Composite container purge, append, and graph traversal helpers

#include "tier0/platform.h"

struct IMemAlloc_GJ
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_GJ* g_pMemAlloc;
extern "C" IMemAlloc_GJ* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_GJ* GetMemAlloc_GJ()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct UtlMem_GJ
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
            m_pMemory = (T*)GetMemAlloc_GJ()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc_GJ()->Alloc(nBytes);
        }
    }

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_GJ()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct UtlVec_GJ
{
    UtlMem_GJ<T, InitCount> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
    u32                     m_pad1C;  // +0x1C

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

    FORCEINLINE void AddToTailVal(const T& val)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = val;
    }
};
static_assert(sizeof(UtlVec_GJ<u64, 4>) == 0x20, "UtlVec_GJ");

struct Obj1ea550_GJ
{
    u64                 m_q00;
    u64                 m_q08;
    UtlVec_GJ<u64, 4>   m_Vecs[7]; // +0x10..+0xEF
};
static_assert(sizeof(Obj1ea550_GJ) == 0xF0, "Obj1ea550_GJ");

struct Obj223440_GJ
{
    u8                m_pad00[0x10];
    u8                m_Sub10[0x4070];
    UtlVec_GJ<u64, 4> m_Vecs[3]; // +0x4080, +0x40A0, +0x40C0
};

struct Obj2a9260_GJ
{
    UtlVec_GJ<u64, 4> m_Vecs[3]; // +0x00, +0x20, +0x40
};

extern "C" void Func_1401b3420();
extern "C" void SubDtor_140214780(void* p);

struct Sub48_GJ
{
    void (*m_fn00)(); // +0x00
    u64    m_q08;     // +0x08
    u64    m_q10;     // +0x10
    u64    m_q18;     // +0x18
    s32    m_d20;     // +0x20
    s32    m_d24;     // +0x24
    u64    m_q28;     // +0x28

    FORCEINLINE void Init()
    {
        m_fn00 = nullptr;
        m_q08 = 0;
        m_q10 = 0;
        m_q18 = 0;
        m_d20 = 0xFFFF;
        m_d24 = -1;
        m_q28 = 0;
        if (!m_fn00)
            m_fn00 = &Func_1401b3420;
    }
};
static_assert(sizeof(Sub48_GJ) == 0x30, "Sub48_GJ");

struct Elem96_GJ
{
    Sub48_GJ m_A;
    Sub48_GJ m_B;
};
static_assert(sizeof(Elem96_GJ) == 0x60, "Elem96_GJ");

struct GraphEdge_GJ
{
    u16 m_w00;
    u16 m_w02;
    u8  m_pad04[0x0C];
    u16 m_NextA; // +0x10
    u16 m_NextB; // +0x12
    u32 m_pad14;
};
static_assert(sizeof(GraphEdge_GJ) == 0x18, "GraphEdge_GJ");

struct GraphNode_GJ
{
    u16 m_FirstB; // +0x00
    u16 m_FirstA; // +0x02
    u16 m_pad04[3];
};
static_assert(sizeof(GraphNode_GJ) == 0x0A, "GraphNode_GJ");

struct Graph_GJ
{
    u8            m_pad00[0x18];
    GraphEdge_GJ* m_pEdges; // +0x18
    u8            m_pad20[0x10];
    GraphNode_GJ* m_pNodes; // +0x30
    u8            m_pad38[0x40];
    u16           m_IdxA;   // +0x78
    u16           m_IdxB;   // +0x7A
};

extern "C" UtlVec_GJ<Elem96_GJ, 1> g_Vec_15fa44c00;

extern "C" {

// @decomp va=0x1401ea550 symbol=Obj_Purge7_1401ea550 status=matched name=sub_1401ea550 subsys=engine_core
void Obj_Purge7_1401ea550(Obj1ea550_GJ* self)
{
    self->m_Vecs[6].ClearAndPurge();
    self->m_Vecs[5].ClearAndPurge();
    self->m_Vecs[4].ClearAndPurge();
    self->m_Vecs[3].ClearAndPurge();
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
}

// @decomp va=0x140223440 symbol=Obj_Purge3Tail_140223440 status=matched name=sub_140223440 subsys=engine_core
void Obj_Purge3Tail_140223440(Obj223440_GJ* self)
{
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
    SubDtor_140214780(self->m_Sub10);
}

// @decomp va=0x1402a9260 symbol=Obj_Purge3_1402a9260 status=matched name=sub_1402a9260 subsys=engine_core
void Obj_Purge3_1402a9260(Obj2a9260_GJ* self)
{
    self->m_Vecs[2].ClearAndPurge();
    self->m_Vecs[1].ClearAndPurge();
    self->m_Vecs[0].ClearAndPurge();
}

// @decomp va=0x1401e95a0 symbol=UtlVec_AddObjF0_1401e95a0 status=matched name=sub_1401e95a0 subsys=engine_core
s32 UtlVec_AddObjF0_1401e95a0(UtlVec_GJ<Obj1ea550_GJ, 1>* self)
{
    s32 elem = self->AddToTailNoInit();
    Obj1ea550_GJ& e = self->m_Memory.m_pMemory[elem];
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
