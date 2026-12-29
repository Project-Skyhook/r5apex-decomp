// @decomp-ltcg
// Source Engine Squirrel VM / particles: IMemAlloc-backed container and node helpers.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc_w4j
{
    void* (__fastcall** vtbl)(IMemAlloc_w4j*, ...);
};

struct SQRefObj
{
    void** vtbl;
    u32    refCount;
};

struct SQObject
{
    u32 type;
    u32 pad04;
    union
    {
        SQRefObj* ref;
        u64       raw;
    };
};
static_assert(sizeof(SQObject) == 0x10, "SQObject size");

struct SQVecBase
{
    s32   bucket;
    u32   pad04;
    void* data;
    u32   size;
    u32   capacity;
};
} // namespace

extern "C" {
extern IMemAlloc_w4j* g_pMemAlloc_14d40b538;
extern size_t         g_memTotal_14d4f38f8;
extern size_t         g_memBuckets_14d4f3900[];
extern void*          g_vtbl_1414d5fa0[];
extern void*          g_vtbl_1414d5fb8[];
IMemAlloc_w4j* __fastcall CreateGlobalMemAlloc_140462930();
}

static FORCEINLINE IMemAlloc_w4j* GetMemAlloc_w4j()
{
    IMemAlloc_w4j* m = g_pMemAlloc_14d40b538;
    if (!m)
    {
        m = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = m;
    }
    return m;
}

static FORCEINLINE void* MemAlloc_w4j(size_t bytes)
{
    IMemAlloc_w4j* m = GetMemAlloc_w4j();
    typedef void* (__fastcall* AllocFn)(IMemAlloc_w4j*, size_t);
    return reinterpret_cast<AllocFn>(m->vtbl[1])(m, bytes);
}

static FORCEINLINE void MemFree_w4j(void* ptr)
{
    IMemAlloc_w4j* m = GetMemAlloc_w4j();
    typedef void (__fastcall* FreeFn)(IMemAlloc_w4j*, void*);
    reinterpret_cast<FreeFn>(m->vtbl[5])(m, ptr);
}

static FORCEINLINE void* SQVmMalloc_w4j(s32 bucket, size_t bytes)
{
    g_memBuckets_14d4f3900[bucket] += bytes;
    void* p = MemAlloc_w4j(bytes);
    g_memTotal_14d4f38f8 += bytes;
    return p;
}

static FORCEINLINE void SQVmFree_w4j(s32 bucket, void* ptr, u32 bytes)
{
    g_memBuckets_14d4f3900[bucket] -= bytes;
    g_memTotal_14d4f38f8 -= bytes;
    MemFree_w4j(ptr);
}

// @decomp va=0x140b2d610 symbol=SQGetOrAlloc38_140B2D610 status=cleaned name=sub_140b2d610 subsys=particles
extern "C" DECOMP_NOINLINE u8* SQGetOrAlloc38_140B2D610(u8* self, s32 id)
{
    if (*reinterpret_cast<u8**>(self + 0x10) == nullptr)
    {
        u8* p = static_cast<u8*>(SQVmMalloc_w4j(*reinterpret_cast<s32*>(self + 0x18), 0x38));
        *reinterpret_cast<u8**>(self + 0x10) = p;
        *reinterpret_cast<s32*>(p + 0x18) = *reinterpret_cast<s32*>(self + 0x18);
        *reinterpret_cast<u32*>(p + 0x08) = 0;
        *reinterpret_cast<void**>(p) = g_vtbl_1414d5fa0;
        *reinterpret_cast<u64*>(p + 0x10) = 0;
        *reinterpret_cast<s32*>((*reinterpret_cast<u8**>(self + 0x10)) + 0x28) = id;
        *reinterpret_cast<s32*>((*reinterpret_cast<u8**>(self + 0x10)) + 0x2c) = 0;
        *reinterpret_cast<u8**>((*reinterpret_cast<u8**>(self + 0x10)) + 0x30) = self;
    }
    return *reinterpret_cast<u8**>(self + 0x10);
}

// @decomp va=0x140b35bd0 symbol=SQVecFree4_140B35BD0 status=cleaned name=sub_140b35bd0 subsys=particles
extern "C" DECOMP_NOINLINE void SQVecFree4_140B35BD0(SQVecBase* self)
{
    if (self->capacity != 0)
    {
        SQVmFree_w4j(self->bucket, self->data, self->capacity * 4u);
        self->data = nullptr;
        self->size = 0;
        self->capacity = 0;
    }
}

// @decomp va=0x140b35b60 symbol=SQVecFree16_140B35B60 status=cleaned name=sub_140b35b60 subsys=particles
extern "C" DECOMP_NOINLINE void SQVecFree16_140B35B60(SQVecBase* self)
{
    if (self->capacity != 0)
    {
        SQVmFree_w4j(self->bucket, self->data, self->capacity * 16u);
        self->data = nullptr;
        self->size = 0;
        self->capacity = 0;
    }
}

// @decomp va=0x140b2b9f0 symbol=SQAllocNode78_140B2B9F0 status=cleaned name=sub_140b2b9f0 subsys=particles
extern "C" DECOMP_NOINLINE u8* SQAllocNode78_140B2B9F0(u8* owner, SQObject* val)
{
    g_memBuckets_14d4f3900[*reinterpret_cast<s32*>(owner + 0x4430)] += 0x78;
    u8* p = static_cast<u8*>(MemAlloc_w4j(0x78));
    s32 b = *reinterpret_cast<s32*>(owner + 0x4430);
    g_memTotal_14d4f38f8 += 0x78;
    *reinterpret_cast<u32*>(p + 0x08) = 0;
    *reinterpret_cast<u64*>(p + 0x10) = 0;
    *reinterpret_cast<s32*>(p + 0x18) = b;
    *reinterpret_cast<void**>(p) = g_vtbl_1414d5fb8;
    *reinterpret_cast<u64*>(p + 0x40) = 0x1000001ULL;
    *reinterpret_cast<u64*>(p + 0x48) = 0;
    *reinterpret_cast<u64*>(p + 0x50) = 0x1000001ULL;
    *reinterpret_cast<u64*>(p + 0x58) = 0;
    *reinterpret_cast<s32*>(p + 0x60) = b;
    *reinterpret_cast<u64*>(p + 0x68) = 0;
    *reinterpret_cast<u64*>(p + 0x70) = 0;
    if (val->type & 0x08000000u)
        ++val->ref->refCount;
    SQObject* dst = reinterpret_cast<SQObject*>(p + 0x50);
    if (dst->type & 0x08000000u)
    {
        SQRefObj* oldRef = dst->ref;
        *dst = *val;
        if (--oldRef->refCount == 0)
        {
            typedef void (__fastcall* ReleaseFn)(SQRefObj*);
            reinterpret_cast<ReleaseFn>(oldRef->vtbl[1])(oldRef);
        }
    }
    else
    {
        *dst = *val;
    }
    *reinterpret_cast<u64*>(p + 0x28) = 0;
    *reinterpret_cast<u64*>(p + 0x30) = 0;
    *reinterpret_cast<void**>(p + 0x38) = owner;
    u8* head = *reinterpret_cast<u8**>(owner + 0x4288);
    *reinterpret_cast<u8**>(p + 0x28) = head;
    head = *reinterpret_cast<u8**>(owner + 0x4288);
    if (head)
        *reinterpret_cast<u8**>(head + 0x30) = p;
    *reinterpret_cast<u8**>(owner + 0x4288) = p;
    return p;
}
