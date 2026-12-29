// Physics freelist release, hash table clear, and small pointer vector growth helpers

#include "tier0/platform.h"

namespace PhysFreelistHashImpl
{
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

    static FORCEINLINE IMemAlloc* MemAlloc()
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        return g_pMemAlloc;
    }

    extern "C" s32 g_qhullMaxSize_572b40;
    extern "C" s32* g_qhullSizeToIdx_572b40;
    extern "C" void** g_qhullFreeLists_572b40;
    extern "C" s32 g_qhullShortFreeCnt_572b40;
    extern "C" s32 g_qhullLongFreeCnt_572b40;
    extern "C" s32 g_qhullLongAllocBytes_572b40;
    extern "C" s32 g_qhullTraceLevel_572b40;
    extern "C" const char g_szQHullFree_572b40[];
    extern "C" void QHullPrint_14058a1c0(const char* fmt, s32 size, s32 extra);

    struct HashNode
    {
        HashNode* next;
    };
    struct HashTable
    {
        s32 keySize;       // +0x00
        s32 bucketCount;   // +0x04
        u64 pad08;
        HashNode** buckets; // +0x10
    };

    struct SmallPtrVec
    {
        s32 capacity;   // +0x00
        s32 count;      // +0x04
        void** pData;   // +0x08
        u8 inlineBuf[8];
    };
}

using namespace PhysFreelistHashImpl;

// @decomp va=0x140572b40 symbol=qh_memfree status=cleaned name=qh_memfree subsys=physics
extern "C" DECOMP_NOINLINE void qh_memfree(void* ptr, s32 insize)
{
    if (!ptr)
        return;

    s64 size = insize;
    if (static_cast<s32>(size) <= g_qhullMaxSize_572b40)
    {
        ++g_qhullShortFreeCnt_572b40;
        s32 idx = g_qhullSizeToIdx_572b40[size];
        void** slot = &g_qhullFreeLists_572b40[idx];
        *reinterpret_cast<void**>(ptr) = *slot;
        *slot = ptr;
    }
    else
    {
        ++g_qhullLongFreeCnt_572b40;
        g_qhullLongAllocBytes_572b40 -= static_cast<s32>(size);
        MemAlloc()->Free(ptr);
        if (g_qhullTraceLevel_572b40 >= 5)
            QHullPrint_14058a1c0(g_szQHullFree_572b40, static_cast<s32>(size), 0);
    }
}

// @decomp va=0x140589950 symbol=IVP_HashTable_Clear status=cleaned name=IVP_HashTable::Clear subsys=physics
extern "C" DECOMP_NOINLINE void IVP_HashTable_Clear(HashTable* self)
{
    for (s32 i = 0; i < self->bucketCount; ++i)
    {
        HashNode* node = self->buckets[i];
        while (node)
        {
            HashNode* next = node->next;
            MemAlloc()->Free(node);
            node = next;
        }
    }
    HashNode** buckets = self->buckets;
    if (buckets)
    {
        MemAlloc()->Free(buckets);
        self->buckets = nullptr;
    }
}

// @decomp va=0x1405897a0 symbol=SmallPtrVec_Grow status=cleaned name=SmallPtrVec::Grow subsys=physics
extern "C" DECOMP_NOINLINE void SmallPtrVec_Grow(SmallPtrVec* self)
{
    u32 allocSize = static_cast<u32>((self->capacity + 1) * 16);
    void** newData = static_cast<void**>(MemAlloc()->Alloc(allocSize));
    self->capacity = self->capacity * 2 + 1;
    for (s32 i = 0; i < self->count; ++i)
        newData[i] = self->pData[i];
    void** old = self->pData;
    if (reinterpret_cast<u8*>(old) != self->inlineBuf && old)
    {
        MemAlloc()->Free(old);
        self->pData = nullptr;
    }
    self->pData = newData;
}
