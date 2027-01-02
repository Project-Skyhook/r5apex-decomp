#include "tier0/pointer_bits.h"
#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Realloc(void* ptr, size_t size) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* ptr) = 0;
};

struct RefObj
{
    void** vtbl;
    u32    refs;
    void   Release() { reinterpret_cast<void(__fastcall*)(RefObj*)>(vtbl[1])(this); }
};

struct SQVal
{
    u32     type;
    u32     pad_04;
    RefObj* ref;
};

struct SQArray;
struct SQSharedState
{
    u8       pad_00[0x4288];
    SQArray* gcHead;
};

struct SQArray
{
    void*          vtbl;      // +0x00
    s32            refCount;  // +0x08
    u32            pad_0c;
    u8*            backref;   // +0x10
    u8             pad_18[0x0c];
    u8             reserved;    // +0x24
    u8             pad_25[3];
    SQArray*       gcPrev;    // +0x28
    SQArray*       gcNext;    // +0x30
    SQSharedState* shared;    // +0x38
    s32            memCat;
    u32            pad_44;
    SQVal*         data;      // +0x48
    u32            size;      // +0x50
    u32            cap;       // +0x54
};

extern "C" {
extern IMemAlloc* g_pMemAlloc_14D40B538;
extern void*      g_vtbl_1414d5b90;
extern void*      g_vtbl_1414d5bc0;
extern u64        g_memTotal_14d4f38f8;
extern u64        g_memBuckets_14d4f3900[];
IMemAlloc* __cdecl CreateGlobalMemAlloc(void);
void __fastcall CRT_FreeSized_14117fcf0(void* p, size_t sz);
}

static FORCEINLINE IMemAlloc* MemAlloc()
{
    IMemAlloc* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = CreateGlobalMemAlloc();
        g_pMemAlloc_14D40B538 = a;
    }
    return a;
}

// @decomp va=0x140b1da20 symbol=SQArray_ScalarDtor status=cleaned name=SQArray::`scalar deleting destructor' subsys=particles
extern "C" DECOMP_NOINLINE SQArray* SQArray_ScalarDtor(SQArray* self, s32 flags)
{
    self->vtbl = &g_vtbl_1414d5b90;
    if (self->refCount >= 0)
    {
        SQArray* next = self->gcNext;
        SQSharedState* shared = PointerOps::ThroughCarry(self->shared);
        SQArray* prev = self->gcPrev;
        if (next)
            next->gcPrev = prev;
        else
            shared->gcHead = prev;
        if (self->gcPrev)
            self->gcPrev->gcNext = self->gcNext;
        self->gcPrev = nullptr;
        self->gcNext = nullptr;
    }

    if (self->cap != 0)
    {
        for (u32 i = 0; i < self->size; ++i)
        {
            SQVal* v = &self->data[i];
            if ((v->type & 0x08000000u) && --v->ref->refs == 0)
                v->ref->Release();
        }
        u32 bytes = self->cap * static_cast<u32>(sizeof(SQVal));
        void* d = self->data;
        g_memBuckets_14d4f3900[self->memCat] -= bytes;
        g_memTotal_14d4f38f8 -= bytes;
        MemAlloc()->Free(d);
        self->data = nullptr;
        self->size = 0;
        self->cap = 0;
    }

    self->vtbl = &g_vtbl_1414d5bc0;
    if (self->backref)
    {
        *reinterpret_cast<u32*>(self->backref + 0x28) = 0x1000001u;
        *reinterpret_cast<u32*>(self->backref + 0x2c) = 0;
        *reinterpret_cast<u64*>(self->backref + 0x30) = 0;
    }
    if (flags & 1)
        CRT_FreeSized_14117fcf0(self, sizeof(SQArray));
    return self;
}
