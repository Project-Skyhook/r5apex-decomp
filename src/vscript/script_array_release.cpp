// @decomp-ltcg
#include "tier0/memalloc.h"
#include "vscript/script_numeric.h"

namespace
{
struct TableSlot
{
    ScriptNumeric::Value key;
    ScriptNumeric::Value value;
    s32 next;
    u32 pad;
};

template<class T>
struct ScriptArray
{
    s32 allocId;
    u32 pad;
    T* vals;
    u32 size;
    u32 cap;
};

extern "C" u64 g_memTotal_14d4f38f8;
extern "C" u64 g_memBuckets_14d4f3900[];
extern "C" void DestroyElement_140B2F540(void*);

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
}

// @decomp va=0x140b35ac0 symbol=FreeScriptEntries_140B35AC0 status=cleaned name=FreeScriptEntries_140B35AC0 subsys=particles
extern "C" DECOMP_NOINLINE void FreeScriptEntries_140B35AC0(ScriptArray<u8>* self)
{
    if (self->cap != 0)
    {
        for (u32 i = 0; i < self->size; ++i)
            DestroyElement_140B2F540(self->vals + static_cast<size_t>(i) * 0x70);
        TrackFree(self->allocId, self->vals, self->cap * 0x70u);
        self->vals = nullptr;
        self->size = 0;
        self->cap = 0;
    }
}

// @decomp va=0x140b332f0 symbol=FreeScriptValues_140B332F0 status=cleaned name=FreeScriptValues_140B332F0 subsys=particles
extern "C" DECOMP_NOINLINE ScriptArray<ScriptNumeric::Value>* FreeScriptValues_140B332F0(ScriptArray<ScriptNumeric::Value>* self)
{
    if (self->cap != 0)
    {
        for (u32 i = 0; i < self->size; ++i)
            ReleaseObj(&self->vals[i]);
        TrackFree(self->allocId, self->vals, self->cap << 4);
        self->vals = nullptr;
        self->size = 0;
        self->cap = 0;
    }
    return self;
}

// @decomp va=0x140b358e0 symbol=FreeScriptSlots_140B358E0 status=cleaned name=FreeScriptSlots_140B358E0 subsys=particles
extern "C" DECOMP_NOINLINE void FreeScriptSlots_140B358E0(ScriptArray<TableSlot>* self)
{
    if (self->cap != 0)
    {
        for (u32 i = 0; i < self->size; ++i)
            ReleaseObj(&self->vals[i].key);
        TrackFree(self->allocId, self->vals, static_cast<u32>(self->cap * 5) << 3);
        self->vals = nullptr;
        self->size = 0;
        self->cap = 0;
    }
}
