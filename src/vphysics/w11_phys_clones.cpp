// @decomp-flags /fp:precise
// Side A vphysics: container growth, insertion, pool allocation, and script push helpers.

#include "tier0/platform.h"
#include <string.h>

struct VectorAllocatorW11P
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocatorW11P* g_pMemAlloc;
extern "C" VectorAllocatorW11P* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);
extern "C" const char g_OomMsg_59ad90[];

static FORCEINLINE VectorAllocatorW11P* MemAllocW11P()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlStorageW11P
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
            m_pMemory = (u8*)MemAllocW11P()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)MemAllocW11P()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct UtlVectorW11P
{
    UtlStorageW11P<ElemSize> m_Memory; // +0x00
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

// @decomp va=0x1405a6ea0 symbol=Vector_InsertBlock4_5a6ea0 status=cleaned name=sub_1405a6ea0 subsys=physics
extern "C" DECOMP_NOINLINE int Vector_InsertBlock4_5a6ea0(UtlVectorW11P<4>* __restrict self, int index, int n)
{
    if (!n)
        return index;
    self->Shift(index, n);
    return index;
}

// @decomp va=0x1405984c0 symbol=CCvar_AddPtr_5984c0 status=cleaned name=CCvar::vfunc_21 subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_AddPtr_5984c0(u8* __restrict self, void* value)
{
    auto* vector = reinterpret_cast<UtlVectorW11P<8>*>(self + 0x08);
    int index = vector->m_Size;
    vector->AddMultipleToTail(1);
    reinterpret_cast<void**>(vector->m_Memory.m_pMemory)[index] = value;
}

// @decomp va=0x140591540 symbol=Vector_AddTail120_591540 status=cleaned name=sub_140591540 subsys=physics
extern "C" DECOMP_NOINLINE void Vector_AddTail120_591540(UtlVectorW11P<120>* __restrict self, s32 num)
{
    self->AddMultipleToTail(num);
}

struct PoolBlobW11P
{
    PoolBlobW11P* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool32W11P
{
    PoolBlobW11P* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

// @decomp va=0x14059ad90 symbol=MemPool32_AddBlob_59ad90 status=cleaned name=sub_14059ad90 subsys=physics
extern "C" DECOMP_NOINLINE void MemPool32_AddBlob_59ad90(MemPool32W11P* self, s64 numBlocks)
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
    PoolBlobW11P* pBlob = (PoolBlobW11P*)MemAllocW11P()->Alloc(sizeof(PoolBlobW11P) + (size_t)b * 32);
    if (!pBlob)
        OutOfMem_140464c60(g_OomMsg_59ad90);
    PoolBlobW11P* head = self->m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        self->m_pHead = pBlob;
        return;
    }
    PoolBlobW11P* cur = head;
    PoolBlobW11P* next = cur->m_pPrev;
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

// Squirrel VM push entity helpers
struct SQRefObjW11P
{
    void** vtable;
    u32 m_nRefCount;
    u32 _pad0c;
};

struct SQObjW11P
{
    u32 m_nType;
    u32 m_nPad04;
    union {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        SQRefObjW11P* m_pRef;
    };
};

struct SQObjPtrW11P
{
    SQObjW11P obj;
    FORCEINLINE SQObjPtrW11P() {}
    FORCEINLINE SQObjPtrW11P(const SQObjW11P& o)
    {
        obj = o;
        if (obj.m_nType & 0x08000000u)
            ++obj.m_pRef->m_nRefCount;
    }
    FORCEINLINE SQObjPtrW11P(const SQObjPtrW11P& o)
    {
        obj = o.obj;
        if (obj.m_nType & 0x08000000u)
            ++obj.m_pRef->m_nRefCount;
    }
    FORCEINLINE ~SQObjPtrW11P()
    {
        if (obj.m_nType & 0x08000000u)
        {
            if (--obj.m_pRef->m_nRefCount == 0)
                reinterpret_cast<void(*)(SQRefObjW11P*)>(obj.m_pRef->vtable[1])(obj.m_pRef);
        }
    }
};

struct SQVMW11P
{
    u8 _pad00[0x58];
    SQObjW11P* m_pStackBase;
    u8 _pad60[0x18];
    s32 m_nTop;
    s32 _pad7c;
    u8 _pad80[0x08];
    SQObjW11P* m_pStack;
    void GrowStack(s32 n);
};

extern "C" SQObjW11P* EntGetObj_1407d9330(void* pEnt);
extern "C" SQObjW11P g_SQNullObj_W11P;

static FORCEINLINE void AssignObjW11P(SQObjW11P& dst, const SQObjW11P& src)
{
    if (src.m_nType & 0x8000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x8000000u)
    {
        SQRefObjW11P* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQRefObjW11P*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE void PushObjW11P(SQVMW11P* v, const SQObjW11P& src)
{
    u32 nTop = v->m_nTop;
    v->m_nTop = nTop + 1;
    AssignObjW11P(v->m_pStack[nTop], src);
}

static FORCEINLINE void PushObjValW11P(SQVMW11P* v, SQObjPtrW11P src)
{
    PushObjW11P(v, src.obj);
}

// @decomp va=0x1405a90b0 symbol=SQVM_PushEntObjNull_5a90b0 status=cleaned name=sub_1405a90b0 subsys=physics
extern "C" DECOMP_NOINLINE void SQVM_PushEntObjNull_5a90b0(SQVMW11P* v, void* pEnt)
{
    SQObjW11P* pObj;
    if (pEnt && (pObj = EntGetObj_1407d9330(pEnt)) != nullptr)
    {
        PushObjValW11P(v, SQObjPtrW11P(*pObj));
        return;
    }
    PushObjW11P(v, g_SQNullObj_W11P);
}

// @decomp va=0x1405a8eb0 symbol=SQVM_PushEntObj_5a8eb0 status=cleaned name=sub_1405a8eb0 subsys=physics
extern "C" DECOMP_NOINLINE void SQVM_PushEntObj_5a8eb0(SQVMW11P* v, void* pEnt)
{
    if (pEnt)
    {
        PushObjValW11P(v, SQObjPtrW11P(*EntGetObj_1407d9330(pEnt)));
        return;
    }
    PushObjW11P(v, g_SQNullObj_W11P);
}
