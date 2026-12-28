// Source Tier1: CUtlVector / CUtlPriorityQueue pure growth and insertion templates

#include "tier0/platform.h"
#include <intrin.h>

struct IMemAlloc_UP2
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_UP2* g_pMemAlloc;
extern "C" IMemAlloc_UP2* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_UP2* GetMemAlloc_UP2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct UtlMem_UP2
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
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
            m_pMemory = (T*)GetMemAlloc_UP2()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc_UP2()->Alloc(nBytes);
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct UtlVec_UP2
{
    UtlMem_UP2<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18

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

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        return elem;
    }

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

struct Elem16_UP2 { u64 a, b; };
struct Elem20_UP2 { u8 d[20]; };
struct Elem64_UP2 { u64 d[8]; };
struct Elem68_UP2 { u32 d[17]; };
struct alignas(16) Elem96_UP2 { u8 d[96]; };
struct Elem520_UP2 { u8 d[0x208]; };

#pragma pack(push, 4)
struct Elem40A_UP2
{
    s32 m_nType;     // +0x00
    u64 m_q04;       // +0x04
    u64 m_q0C;       // +0x0C
    u16 m_w14;       // +0x14
    u8  m_b16;       // +0x16
    u8  m_b17;       // +0x17
    u8  m_pad18[16]; // total 40
};
static_assert(sizeof(Elem40A_UP2) == 40, "Elem40A_UP2");

struct Elem40B_UP2
{
    u64 m_pad00;     // +0x00
    s32 m_nType;     // +0x08
    u64 m_q0C;       // +0x0C
    u64 m_q14;       // +0x14
    u16 m_w1C;       // +0x1C
    u8  m_b1E;       // +0x1E
    u8  m_b1F;       // +0x1F
    u8  m_pad20[8];  // total 40
};
static_assert(sizeof(Elem40B_UP2) == 40, "Elem40B_UP2");
#pragma pack(pop)

extern "C" void Func_1401f9930();
extern "C" void Func_14047f000();

struct Elem120_UP2
{
    u64 m_q00;    // +0x00
    u64 m_q08;    // +0x08
    u64 m_q10;    // +0x10
    u64 m_q18;    // +0x18
    u64 m_q20;    // +0x20
    u64 m_q28;    // +0x28
    u64 m_q30;    // +0x30
    u64 m_q38;    // +0x38
    u64 m_q40;    // +0x40
    u16 m_w48;    // +0x48
    u16 m_pad4A;  // +0x4A
    u32 m_d4C;    // +0x4C
    u64 m_q50;    // +0x50
    u64 m_q58;    // +0x58
    void (*m_fn60)(); // +0x60
    void (*m_fn68)(); // +0x68
    u32 m_b0 : 1;     // +0x70
    u32 m_b1 : 1;
    u32 m_pad70 : 30;
    u32 m_pad74;      // +0x74
};
static_assert(sizeof(Elem120_UP2) == 0x78, "Elem120_UP2");

struct PrioQueueU64_UP2
{
    UtlVec_UP2<u64, 4> m_Heap;
    bool (*m_LessFunc)(const u64& a, const u64& b); // +0x20
};

extern "C" UtlVec_UP2<u64, 4>        g_Vec_223bf0;
extern "C" UtlVec_UP2<Elem20_UP2, 2> g_Vec_26a8f0;

extern "C" {

// @decomp va=0x1401e97e0 symbol=UtlVecAddU64_1401e97e0 status=matched name=sub_1401e97e0 subsys=engine_core
s32 UtlVecAddU64_1401e97e0(UtlVec_UP2<u64, 4>* self, const u64* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x1403455a0 symbol=UtlVecAdd16_1403455a0 status=matched name=sub_1403455a0 subsys=network
s32 UtlVecAdd16_1403455a0(UtlVec_UP2<Elem16_UP2, 2>* self, const Elem16_UP2* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x140316900 symbol=UtlVecAdd40A_140316900 status=matched name=sub_140316900 subsys=network
s32 UtlVecAdd40A_140316900(UtlVec_UP2<Elem40A_UP2, 1>* self)
{
    s32 elem = self->AddToTailNoInit();
    Elem40A_UP2& e = self->m_Memory.m_pMemory[elem];
    e.m_nType = 2;
    e.m_q04 = 0;
    e.m_q0C = 0;
    e.m_w14 = 0;
    e.m_b17 = 0;
    return elem;
}

// @decomp va=0x1402dab30 symbol=UtlVecAdd40B_1402dab30 status=matched name=sub_1402dab30 subsys=network
s32 UtlVecAdd40B_1402dab30(UtlVec_UP2<Elem40B_UP2, 1>* self)
{
    s32 elem = self->AddToTailNoInit();
    Elem40B_UP2& e = self->m_Memory.m_pMemory[elem];
    e.m_nType = 2;
    e.m_q0C = 0;
    e.m_q14 = 0;
    e.m_w1C = 0;
    e.m_b1F = 0;
    return elem;
}

// @decomp va=0x1402696f0 symbol=UtlVecAdd64_1402696f0 status=matched name=sub_1402696f0 subsys=engine_core
s32 UtlVecAdd64_1402696f0(UtlVec_UP2<Elem64_UP2, 1>* self, const Elem64_UP2* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x1403167a0 symbol=UtlVecAdd68_1403167a0 status=matched name=sub_1403167a0 subsys=network
s32 UtlVecAdd68_1403167a0(UtlVec_UP2<Elem68_UP2, 1>* self, const Elem68_UP2* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x140223bf0 symbol=UtlVecAddMult_140223bf0 status=matched name=sub_140223bf0 subsys=engine_core
void UtlVecAddMult_140223bf0(void* unused, s32 num)
{
    g_Vec_223bf0.AddMultipleToTail(num);
}

// @decomp va=0x14026a8f0 symbol=UtlVecAddMult_14026a8f0 status=matched name=sub_14026a8f0 subsys=engine_core
void UtlVecAddMult_14026a8f0(void* unused, s32 num)
{
    g_Vec_26a8f0.AddMultipleToTail(num);
}

// @decomp va=0x1402227b0 symbol=UtlVecAdd96_1402227b0 status=matched name=sub_1402227b0 subsys=engine_core
s32 UtlVecAdd96_1402227b0(UtlVec_UP2<Elem96_UP2, 1>* self, const Elem96_UP2* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x140222610 symbol=UtlVecAdd520_140222610 status=matched name=sub_140222610 subsys=engine_core
s32 UtlVecAdd520_140222610(UtlVec_UP2<Elem520_UP2, 1>* self, const Elem520_UP2* src)
{
    return self->AddToTail(*src);
}

} // extern "C"
