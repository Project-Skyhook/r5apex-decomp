// @decomp-ltcg
#include "tier0/memalloc.h"
#include "vscript/script_numeric.h"

namespace
{
extern "C" u64 g_memTotal_14d4f38f8;
extern "C" u64 g_memBuckets_14d4f3900[];
static FORCEINLINE void ReleaseObj(ScriptNumeric::Value* obj)
{
    if ((obj->type & 0x08000000u) && --obj->object->refs == 0)
        obj->object->Release();
}

static FORCEINLINE void TrackFree(s32 allocId, void* p, u32 bytes)
{
    g_memBuckets_14d4f3900[allocId] -= bytes;
    g_memTotal_14d4f38f8 -= bytes;
    MemAlloc_Get()->FreeImpl(p);
}
using SQObject = ScriptNumeric::Value;

struct SQWeakRef
{
    u8       pad_00[0x28];
    SQObject obj; // +0x28
};

struct SQCollectable
{
    void*          vtbl;     // +0x00
    s32            refCount; // +0x08
    u32            pad_0c;
    SQWeakRef*     weakRef;  // +0x10
    u8             pad_18[0x10];
    SQCollectable* next;     // +0x28
    SQCollectable* prev;     // +0x30
    u8*            shared;   // +0x38
};

struct SQTableNode
{
    u8  pad_00[0x40];
    SQObject obj1;     // +0x40
    SQObject obj2;     // +0x50
    s32      memTag;   // +0x60
    u32      pad_64;
    SQObject* vals;    // +0x68
    u32      size;     // +0x70
    u32      capacity; // +0x74
};

struct SQClosureNode
{
    u8       pad_00[0x48];
    u8       sub[0x18]; // +0x48
    s32      memTag;    // +0x60
    u32      pad_64;
    SQObject* vals;     // +0x68
    u32      size;      // +0x70
    u32      capacity;  // +0x74
    u8       pad_78[0x08];
    SQObject extra;     // +0x80
};

extern "C" void*     g_vt_SQCollectable_1414d5bc0;
extern "C" void*     g_vt_SQClosure_1414d6160;
extern "C" void*     g_vt_SQTable_1414d5fb8;
extern "C" void Sub_Cleanup_140b35bd0(void*);

static FORCEINLINE void UnlinkCollectable(SQCollectable* self)
{
    if (self->refCount >= 0)
    {
        SQCollectable* prev = self->prev;
        u8* shared = self->shared;
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(shared), 0, &address);
        shared = reinterpret_cast<decltype(shared)>(address);
        SQCollectable* next = self->next;
        if (prev)
            prev->next = next;
        else
            *reinterpret_cast<SQCollectable**>(shared + 0x4288) = next;
        if (self->next)
            self->next->prev = self->prev;
        self->next = nullptr;
        self->prev = nullptr;
    }
}

static FORCEINLINE void ClearWeakRef(SQCollectable* self)
{
    self->vtbl = &g_vt_SQCollectable_1414d5bc0;
    SQWeakRef* wr = self->weakRef;
    if (wr)
    {
        self->weakRef->obj.type = 0x01000001u;
        reinterpret_cast<u32*>(&self->weakRef->obj)[1] = 0;
        self->weakRef->obj.object = 0;
    }
}

}

// @decomp va=0x140b2ec20 symbol=SQClosure_Dtor_140B2EC20 status=cleaned name=sub_140b2ec20 subsys=particles
extern "C" DECOMP_NOINLINE void SQClosure_Dtor_140B2EC20(SQCollectable* self)
{
    self->vtbl = &g_vt_SQClosure_1414d6160;
    UnlinkCollectable(self);
    SQClosureNode* c = reinterpret_cast<SQClosureNode*>(self);
    ReleaseObj(&c->extra);
    if (c->capacity)
    {
        for (u32 i = 0; i < c->size; ++i)
            ReleaseObj(&c->vals[i]);
        TrackFree(c->memTag, c->vals, c->capacity << 4);
        c->vals = nullptr;
        c->size = 0;
        c->capacity = 0;
    }
    Sub_Cleanup_140b35bd0(c->sub);
    ClearWeakRef(self);
}

// @decomp va=0x140b2bb70 symbol=SQTable_Dtor_140B2BB70 status=cleaned name=sub_140b2bb70 subsys=particles
extern "C" DECOMP_NOINLINE void SQTable_Dtor_140B2BB70(SQCollectable* self)
{
    self->vtbl = &g_vt_SQTable_1414d5fb8;
    UnlinkCollectable(self);
    SQTableNode* t = reinterpret_cast<SQTableNode*>(self);
    if (t->capacity)
    {
        for (u32 i = 0; i < t->size; ++i)
            ReleaseObj(&t->vals[i]);
        TrackFree(t->memTag, t->vals, t->capacity << 4);
        t->vals = nullptr;
        t->size = 0;
        t->capacity = 0;
    }
    ReleaseObj(&t->obj2);
    ReleaseObj(&t->obj1);
    ClearWeakRef(self);
}
