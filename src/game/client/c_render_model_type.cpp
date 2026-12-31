#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* methods;
    byte reserved[16];
    u16 handle;
    byte padding[0x94 - 0x1a];
    float scale;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved[12];
        int (*GetType)(ModelInfo*, void*);
    }* methods;
};
struct RenderList
{
    struct Entry
    {
        Renderable* entity;
        u32 group;
        u32 flags;
    };
    byte reserved[0x2c38];
    Entry entries[65536];
    byte padding[0x24090];
    u16 dirty[8192];
};
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" RenderList g_RenderList_16434FF20;
extern "C" volatile long g_DirtyCount_16447ABE8;

static FORCEINLINE RenderList* List()
{
    return &g_RenderList_16434FF20;
}

static FORCEINLINE void MarkDirty(RenderList* list, u16 handle)
{
    auto& flags = list->entries[handle].flags;
    if (!(flags & 0x200000))
    {
        _ReadWriteBarrier();
        flags |= 0x200000;
        const long index = _InterlockedExchangeAdd(&g_DirtyCount_16447ABE8, 1);
        list->dirty[index] = handle;
    }
}
}

// @decomp va=0x1405c8380 symbol=UpdateRenderModelType_1405C8380 status=cleaned name=UpdateRenderModelType subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateRenderModelType_1405C8380(void*, u16 handle)
{
    auto* list = List();
    auto& entry = list->entries[handle];
    const int type = g_ModelInfo_14D413E20->methods->GetType(g_ModelInfo_14D413E20, entry.entity->methods->GetModel(entry.entity));
    unsigned newFlags;
    switch (type)
    {
    case 1: newFlags = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0x20000)); break;
    case 3: newFlags = 0x10000; break;
    default: newFlags = 0; break;
    }
    const unsigned oldFlags = entry.flags & 0x70000;
    if (oldFlags != newFlags)
    {
        entry.flags = (entry.flags ^ oldFlags) | newFlags;
        MarkDirty(list, handle);
    }
}
