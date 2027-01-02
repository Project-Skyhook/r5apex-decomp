#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct ScriptValue
{
    u32 type, flags;
    u64 value;
};

struct RefObjMgrSub { u8 pad00[0x60]; u8* base; };
struct RefObjMgr { u8 pad00[0x08]; RefObjMgrSub* sub; };

struct HandleArray
{
    ScriptValue* owner;
    u32 flags;
    ScriptValue*** items;
    s32 count;
};

extern "C" RefObjMgr* g_pRefObjMgr_14D4D9700;
extern "C" void RefObj_Unlink_140B34440(void* list, void* obj);
extern "C" void RefObj_Free_14117FCF0(void* obj, size_t size);
}

// @decomp va=0x1405a91c0 symbol=HandleArray_Destroy status=cleaned name=HandleArray_Destroy subsys=physics
extern "C" DECOMP_NOINLINE void HandleArray_Destroy(HandleArray* self)
{
    if (self->owner != reinterpret_cast<ScriptValue*>(-1))
    {
        RefObjMgr* mgr = g_pRefObjMgr_14D4D9700;
        if (mgr)
        {
            for (s32 i = 0; i < self->count; ++i)
            {
                ScriptValue* obj = *self->items[i];
                if (obj)
                {
                    if (obj->type & 0x08000000u)
                        RefObj_Unlink_140B34440(mgr->sub->base + 0x4050, obj);
                    RefObj_Free_14117FCF0(obj, sizeof(ScriptValue));
                }
            }
        }
        IMemAlloc* ma = g_pMemAlloc_14D40B538;
        self->count = 0;
        if (!ma)
        {
            ma = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538 = ma;
        }
        ma->FreeImpl(self->items);
        self->items = nullptr;
        _ReadBarrier();
        ScriptValue* owner = self->owner;
        if (owner && mgr && !(self->flags & 1))
        {
            if (owner->type & 0x08000000u)
                RefObj_Unlink_140B34440(mgr->sub->base + 0x4050, owner);
            RefObj_Free_14117FCF0(owner, sizeof(ScriptValue));
        }

        self->owner = reinterpret_cast<ScriptValue*>(-1);
    }

    self->flags = 0;
}
