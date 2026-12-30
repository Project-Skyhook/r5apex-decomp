// Source Tier1: CUtlMemory / CUtlVector growth, append, and typed insertion template instantiations.

#include "tier1/utl_int_memory.h"
#include "tier0/platform.h"
#include <intrin.h>

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

// Internal alias model matches whole-program optimization of g_pMemAlloc.
static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize, s64 InitCount>
struct CUtlMemorySized
{
    u8* m_pMemory;          // +0x00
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
        EnsureCapacity(m_nAllocationCount + num);
    }
};

template <size_t ElemSize, s64 InitCount>
struct CUtlVectorSized
{
    CUtlMemorySized<ElemSize, InitCount> m_Memory; // +0x00
    s32                                  m_Size;   // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

    FORCEINLINE void AddToTailVoid()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
    }

    FORCEINLINE s32 AddToTailRetIdx()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        return elem;
    }

    FORCEINLINE s32 AddToTailU16(const u16* src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        ((u16*)m_Memory.m_pMemory)[elem] = *src;
        return elem;
    }
};

extern "C" {

// @decomp va=0x1401c8320 symbol=UtlMem1_Grow status=cleaned name=CUtlMemory<u8>::Grow subsys=engine_core
void UtlMem1_Grow(CUtlMemorySized<1, 32>* self, s64 num) { self->Grow(num); }

// @decomp va=0x1401ea950 symbol=UtlMem2_Grow status=cleaned name=CUtlMemory<u16>::Grow subsys=engine_core
void UtlMem2_Grow(CUtlMemorySized<2, 16>* self, s64 num) { self->Grow(num); }

// @decomp va=0x1401e9c50 symbol=UtlMem4_Grow status=cleaned name=CUtlMemory<u32>::Grow subsys=engine_core
void UtlMem4_Grow(void* storage, s64 num)
{
    static_cast<CUtlMemorySized<4, 8>*>(storage)->Grow(num);
}

// @decomp va=0x1401e1080 symbol=UtlVec1_AddMultipleToTail status=cleaned name=CUtlVector<u8>::AddMultipleToTail subsys=engine_core
void UtlVec1_AddMultipleToTail(CUtlVectorSized<1, 32>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x1401e2c00 symbol=UtlVec32_AddToTail status=cleaned name=CUtlVector<Elem32>::AddToTail subsys=engine_core
void UtlVec32_AddToTail(CUtlVectorSized<32, 1>* self) { self->AddToTailVoid(); }

// @decomp va=0x14029f440 symbol=UtlVec8_AddToTail status=cleaned name=CUtlVector<u64>::AddToTail subsys=engine_core
void UtlVec8_AddToTail(CUtlVectorSized<8, 4>* self) { self->AddToTailVoid(); }

// @decomp va=0x14033fae0 symbol=UtlVec16_AddMultipleToTail_Net status=cleaned name=CUtlVector<Elem16>::AddMultipleToTail_Net subsys=network
void UtlVec16_AddMultipleToTail_Net(CUtlVectorSized<16, 2>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x14029aa10 symbol=UtlVec16_AddToTailIndex status=cleaned name=CUtlVector<Elem16>::AddToTailIndex subsys=engine_core
s32 UtlVec16_AddToTailIndex(CUtlVectorSized<16, 2>* self) { return self->AddToTailRetIdx(); }

// @decomp va=0x1402224e0 symbol=UtlVecU16_AddToTail status=cleaned name=CUtlVector<u16>::AddToTail subsys=engine_core
s32 UtlVecU16_AddToTail(CUtlVectorSized<2, 16>* self, const u16* src) { return self->AddToTailU16(src); }

// @decomp va=0x1401d1aa0 symbol=UtlVec144_AddMultipleToTail status=cleaned name=CUtlVector<Elem144>::AddMultipleToTail subsys=engine_core
void UtlVec144_AddMultipleToTail(CUtlVectorSized<144, 1>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x1401e2d20 symbol=UtlVec40_AddMultipleToTail status=cleaned name=CUtlVector<Elem40>::AddMultipleToTail subsys=engine_core
void UtlVec40_AddMultipleToTail(CUtlVectorSized<40, 1>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x1401ee550 symbol=UtlVec24_AddMultipleToTail status=cleaned name=CUtlVector<Elem24>::AddMultipleToTail subsys=engine_core
void UtlVec24_AddMultipleToTail(CUtlVectorSized<24, 2>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x1401ee690 symbol=UtlVec8_AddMultipleToTail status=cleaned name=CUtlVector<u64>::AddMultipleToTail subsys=engine_core
void UtlVec8_AddMultipleToTail(CUtlVectorSized<8, 4>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x140223740 symbol=UtlVec12_AddMultipleToTail status=cleaned name=CUtlVector<Elem12>::AddMultipleToTail subsys=engine_core
void UtlVec12_AddMultipleToTail(CUtlVectorSized<12, 3>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x140225f70 symbol=UtlVec4_AddMultipleToTail status=cleaned name=CUtlVector<u32>::AddMultipleToTail subsys=engine_core
void UtlVec4_AddMultipleToTail(CUtlVectorSized<4, 8>* self, s32 num) { self->AddMultipleToTail(num); }

} // extern "C"

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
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
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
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

struct Elem16 { u64 a, b; };
struct Elem20 { u8 d[20]; };
struct Elem64 { u64 d[8]; };
struct Elem68 { u32 d[17]; };
struct alignas(16) Elem96 { u8 d[96]; };
struct Elem520 { u8 d[0x208]; };

#pragma pack(push, 4)
struct NetAddrRecord40
{
    s32 m_nType;     // +0x00
    u64 m_q04;       // +0x04
    u64 m_q0C;       // +0x0C
    u16 m_w14;       // +0x14
    u8  m_b16;       // +0x16
    u8  m_b17;       // +0x17
    u8  m_pad18[16];
};
static_assert(sizeof(NetAddrRecord40) == 40, "NetAddrRecord40");

struct NetAddrSlot40
{
    u64 m_pad00;     // +0x00
    s32 m_nType;     // +0x08
    u64 m_q0C;       // +0x0C
    u64 m_q14;       // +0x14
    u16 m_w1C;       // +0x1C
    u8  m_b1E;       // +0x1E
    u8  m_b1F;       // +0x1F
    u8  m_pad20[8];
};
static_assert(sizeof(NetAddrSlot40) == 40, "NetAddrSlot40");
#pragma pack(pop)

extern "C" CUtlVector<u64, 4>    g_GlobalU64Vec;
extern "C" CUtlVector<Elem20, 2> g_GlobalElem20Vec;

extern "C" {

// @decomp va=0x1401e97e0 symbol=UtlVecU64_AddToTail status=cleaned name=CUtlVector<u64>::AddToTailValue subsys=engine_core
s32 UtlVecU64_AddToTail(CUtlVector<u64, 4>* self, const u64* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x1403455a0 symbol=UtlVec16_AddToTailValue_Net status=cleaned name=CUtlVector<Elem16>::AddToTailValue_Net subsys=network
s32 UtlVec16_AddToTailValue_Net(CUtlVector<Elem16, 2>* self, const Elem16* src)
{
    return self->AddToTail(*src);
}

// Appends a zeroed NetAddrRecord40 (type = 2) and returns its index.
// @decomp va=0x140316900 symbol=NetAddrRecord40_AddToTail status=cleaned name=CUtlVector<NetAddrRecord40>::AddToTail subsys=network
s32 NetAddrRecord40_AddToTail(CUtlVector<NetAddrRecord40, 1>* self)
{
    s32 elem = self->AddToTailNoInit();
    NetAddrRecord40& e = self->m_Memory.m_pMemory[elem];
    e.m_nType = 2;
    e.m_q04 = 0;
    e.m_q0C = 0;
    e.m_w14 = 0;
    e.m_b17 = 0;
    return elem;
}

// Appends a zeroed NetAddrSlot40 (type = 2) and returns its index.
// @decomp va=0x1402dab30 symbol=NetAddrSlot40_AddToTail status=cleaned name=CUtlVector<NetAddrSlot40>::AddToTail subsys=network
s32 NetAddrSlot40_AddToTail(CUtlVector<NetAddrSlot40, 1>* self)
{
    s32 elem = self->AddToTailNoInit();
    NetAddrSlot40& e = self->m_Memory.m_pMemory[elem];
    e.m_nType = 2;
    e.m_q0C = 0;
    e.m_q14 = 0;
    e.m_w1C = 0;
    e.m_b1F = 0;
    return elem;
}

// @decomp va=0x1402696f0 symbol=UtlVec64_AddToTail status=cleaned name=CUtlVector<Elem64>::AddToTail subsys=engine_core
s32 UtlVec64_AddToTail(CUtlVector<Elem64, 1>* self, const Elem64* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x1403167a0 symbol=UtlVec68_AddToTail_Net status=cleaned name=CUtlVector<Elem68>::AddToTail_Net subsys=network
s32 UtlVec68_AddToTail_Net(CUtlVector<Elem68, 1>* self, const Elem68* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x140223bf0 symbol=GlobalU64Vec_AddMultipleToTail status=cleaned name=CUtlVector<u64>::AddMultipleToTail_Global subsys=engine_core
void GlobalU64Vec_AddMultipleToTail(void* unused, s32 num)
{
    g_GlobalU64Vec.AddMultipleToTail(num);
}

// @decomp va=0x14026a8f0 symbol=GlobalElem20Vec_AddMultipleToTail status=cleaned name=CUtlVector<Elem20>::AddMultipleToTail_Global subsys=engine_core
void GlobalElem20Vec_AddMultipleToTail(void* unused, s32 num)
{
    g_GlobalElem20Vec.AddMultipleToTail(num);
}

// @decomp va=0x1402227b0 symbol=UtlVec96_AddToTail status=cleaned name=CUtlVector<Elem96>::AddToTail subsys=engine_core
s32 UtlVec96_AddToTail(CUtlVector<Elem96, 1>* self, const Elem96* src)
{
    return self->AddToTail(*src);
}

// @decomp va=0x140222610 symbol=UtlVec520_AddToTail status=cleaned name=CUtlVector<Elem520>::AddToTail subsys=engine_core
s32 UtlVec520_AddToTail(CUtlVector<Elem520, 1>* self, const Elem520* src)
{
    return self->AddToTail(*src);
}

} // extern "C"
