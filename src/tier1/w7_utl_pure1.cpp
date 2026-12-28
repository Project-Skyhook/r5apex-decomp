// Source Tier1: CUtlMemory / CUtlVector pure growth and append templates

#include "tier0/platform.h"

struct IMemAlloc_UP
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

// Internal alias model matches whole-program optimization of g_pMemAlloc.
static IMemAlloc_UP* g_pMemAlloc;
extern "C" IMemAlloc_UP* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_UP* GetMemAlloc_UP()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize, s64 InitCount>
struct UtlMem_UP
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
            m_pMemory = (u8*)GetMemAlloc_UP()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc_UP()->Alloc(nBytes);
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        EnsureCapacity(m_nAllocationCount + num);
    }
};

template <size_t ElemSize, s64 InitCount>
struct UtlVec_UP
{
    UtlMem_UP<ElemSize, InitCount> m_Memory; // +0x00
    s32                            m_Size;   // +0x18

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

// @decomp va=0x1401c8320 symbol=UtlMemGrow_1401c8320 status=matched name=sub_1401c8320 subsys=engine_core
void UtlMemGrow_1401c8320(UtlMem_UP<1, 32>* self, s64 num) { self->Grow(num); }

// @decomp va=0x1401ea950 symbol=UtlMemGrow_1401ea950 status=matched name=sub_1401ea950 subsys=engine_core
void UtlMemGrow_1401ea950(UtlMem_UP<2, 16>* self, s64 num) { self->Grow(num); }

// @decomp va=0x1401e9c50 symbol=UtlMemGrow_1401e9c50 status=matched name=sub_1401e9c50 subsys=engine_core
void UtlMemGrow_1401e9c50(UtlMem_UP<4, 8>* self, s64 num) { self->Grow(num); }

// @decomp va=0x1401e1080 symbol=UtlVecAddMult_1401e1080 status=matched name=sub_1401e1080 subsys=engine_core
void UtlVecAddMult_1401e1080(UtlVec_UP<1, 32>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x1401e2c00 symbol=UtlVecAdd_1401e2c00 status=matched name=sub_1401e2c00 subsys=engine_core
void UtlVecAdd_1401e2c00(UtlVec_UP<32, 1>* self) { self->AddToTailVoid(); }

// @decomp va=0x14029f440 symbol=UtlVecAdd_14029f440 status=matched name=sub_14029f440 subsys=engine_core
void UtlVecAdd_14029f440(UtlVec_UP<8, 4>* self) { self->AddToTailVoid(); }

// @decomp va=0x14033fae0 symbol=UtlVecAddMult_14033fae0 status=matched name=sub_14033fae0 subsys=network
void UtlVecAddMult_14033fae0(UtlVec_UP<16, 2>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x14029aa10 symbol=UtlVecAdd_14029aa10 status=matched name=sub_14029aa10 subsys=engine_core
s32 UtlVecAdd_14029aa10(UtlVec_UP<16, 2>* self) { return self->AddToTailRetIdx(); }

// @decomp va=0x1402224e0 symbol=UtlVecAddU16_1402224e0 status=matched name=sub_1402224e0 subsys=engine_core
s32 UtlVecAddU16_1402224e0(UtlVec_UP<2, 16>* self, const u16* src) { return self->AddToTailU16(src); }

// @decomp va=0x1401d1aa0 symbol=UtlVecAddMult_1401d1aa0 status=matched name=sub_1401d1aa0 subsys=engine_core
void UtlVecAddMult_1401d1aa0(UtlVec_UP<144, 1>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x1401e2d20 symbol=UtlVecAddMult_1401e2d20 status=matched name=sub_1401e2d20 subsys=engine_core
void UtlVecAddMult_1401e2d20(UtlVec_UP<40, 1>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x1401ee550 symbol=UtlVecAddMult_1401ee550 status=matched name=sub_1401ee550 subsys=engine_core
void UtlVecAddMult_1401ee550(UtlVec_UP<24, 2>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x1401ee690 symbol=UtlVecAddMult_1401ee690 status=matched name=sub_1401ee690 subsys=engine_core
void UtlVecAddMult_1401ee690(UtlVec_UP<8, 4>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x140223740 symbol=UtlVecAddMult_140223740 status=matched name=sub_140223740 subsys=engine_core
void UtlVecAddMult_140223740(UtlVec_UP<12, 3>* self, s32 num) { self->AddMultipleToTail(num); }

// @decomp va=0x140225f70 symbol=UtlVecAddMult_140225f70 status=matched name=sub_140225f70 subsys=engine_core
void UtlVecAddMult_140225f70(UtlVec_UP<4, 8>* self, s32 num) { self->AddMultipleToTail(num); }

} // extern "C"
