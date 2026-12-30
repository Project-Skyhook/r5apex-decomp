// @decomp-ltcg
// @decomp-flags /GA
#include "tier0/platform.h"

namespace EntityPosition
{
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void* Unused4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct UtlMemory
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
                nAllocationCount = (31 + (s64)ElemSize) / (s64)ElemSize;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num);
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
};

template <size_t ElemSize>
struct UtlVector
{
    UtlMemory<ElemSize> m_Memory; // +0x00
    s32 m_Size;                   // +0x18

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

struct PosRecord1B0
{
    u8* ent;
    float x;
    float y;
    float z;
    u8 pad_14[0x1B0 - 0x14];
};
static_assert(sizeof(PosRecord1B0) == 0x1B0, "PosRecord1B0 size");

struct PosOwner
{
    u8 pad_00[0x28];
    UtlVector<0x1B0> vec;
};

extern "C" void UpdateEntPos_140D00790(u8* ent);
}

using namespace EntityPosition;

// @decomp va=0x140d7dd30 symbol=EntPosVec1B0_AddToTail_140D7DD30 status=cleaned name=EntPosVec1B0_AddToTail_140D7DD30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void EntPosVec1B0_AddToTail_140D7DD30(PosOwner* self, u8* ent)
{
    s32 index = self->vec.AddToTailNoInit();
    PosRecord1B0* rec = reinterpret_cast<PosRecord1B0*>(self->vec.m_Memory.m_pMemory) + index;
    rec->ent = ent;
    if (static_cast<u8>(*reinterpret_cast<u32*>(ent + 0x230) >> 11) & 1)
        UpdateEntPos_140D00790(ent);
    rec = reinterpret_cast<PosRecord1B0*>(self->vec.m_Memory.m_pMemory) + index;
    rec->x = *reinterpret_cast<float*>(ent + 0x450);
    rec->y = *reinterpret_cast<float*>(ent + 0x454);
    rec->z = *reinterpret_cast<float*>(ent + 0x458);
}
