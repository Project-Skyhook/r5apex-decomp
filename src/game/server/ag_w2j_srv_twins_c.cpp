// Server CUtlVector insertion, entity link append, and multi-vector destructor twins.
#include <string.h>
#include "tier0/platform.h"
#include "tier1/utl_buffer_purge.h"

namespace AgW2jSrvTwinsC
{

struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* p) = 0;
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateMemAlloc_140462930();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMemory
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + static_cast<s64>(ElemSize)) / static_cast<s64>(ElemSize);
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
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVector
{
    UtlMemory<ElemSize> m_Memory;
    s32 m_Size;

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = static_cast<s64>(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(static_cast<s64>(elem + num));
        m_Size += num;
    }

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = static_cast<s64>(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(static_cast<s64>(elem + 1));
        m_Size++;
        return elem;
    }

    FORCEINLINE void Shift(s32 index, s32 n)
    {
        AddMultipleToTail(n);
        s64 remaining = m_Size - index - n;
        if (remaining > 0 && n > 0)
            memmove(m_Memory.m_pMemory + (index + n) * ElemSize, m_Memory.m_pMemory + index * ElemSize, remaining * ElemSize);
    }
};

struct LinkPair
{
    void* key;
    u8* entity;
};

struct LinkOwner
{
    u8 pad_00[0x10];
    UtlVector<16> links;
};

struct VecSlot
{
    BufferCleanup::Buffer storage;
    s32 count;
    u32 pad1C;
    u64 extra20;

    FORCEINLINE ~VecSlot()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
static_assert(sizeof(VecSlot) == 0x28, "VecSlot size");

struct MultiVecObj
{
    u64 pad00[2];
    VecSlot slots[7];
};
static_assert(sizeof(MultiVecObj) == 0x128, "MultiVecObj size");

extern "C" void DeleteMem_14117FCF0(void*, size_t);

} // namespace AgW2jSrvTwinsC

using namespace AgW2jSrvTwinsC;

// @decomp va=0x140c8f810 symbol=Vector_InsertBlock40_140C8F810 status=cleaned name=Vector_InsertBlock40_140C8F810 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 Vector_InsertBlock40_140C8F810(UtlVector<40>* __restrict self, s32 index, s32 n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}

// @decomp va=0x140d37c60 symbol=EntityLinkVec_AddToTail_140D37C60 status=cleaned name=EntityLinkVec_AddToTail_140D37C60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void EntityLinkVec_AddToTail_140D37C60(LinkOwner* self, void* key, u8* ent)
{
    *reinterpret_cast<u32*>(ent + 0x230) |= 0x40u;
    s32 index = self->links.AddToTailNoInit();
    LinkPair* p = reinterpret_cast<LinkPair*>(self->links.m_Memory.m_pMemory) + index;
    p->entity = ent;
    p->key = key;
}

// @decomp va=0x140ca0580 symbol=DeleteMultiVec_140CA0580 status=cleaned name=DeleteMultiVec_140CA0580 subsys=server_and_world
extern "C" DECOMP_NOINLINE MultiVecObj* DeleteMultiVec_140CA0580(MultiVecObj* self)
{
    self->~MultiVecObj();
    DeleteMem_14117FCF0(self, 0x120);
    return self;
}
