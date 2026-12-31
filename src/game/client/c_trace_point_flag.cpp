#include "tier0/platform.h"
#include <intrin.h>

extern "C" void TraceInit_140258CD0(void*, const void*, const void*, u32);
extern "C" void TraceSetup_1402DC940(void*, void*, u32);
extern "C" void TraceExec_140220070(void*, void*);

// @decomp va=0x1409dfd80 size=97 symbol=Client_TraceFlagCheck_1409DFD80 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Client_TraceFlagCheck_1409DFD80(const void* point, void* target)
{
    u8 ray[0x110];
    u8 trace[0x1a40];
    TraceInit_140258CD0(ray, point, point, 0xBFFFFFFFu);
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(ray), 0, &address);
    TraceSetup_1402DC940(trace, reinterpret_cast<void*>(address), 0);
    TraceExec_140220070(trace, target);
    return ray[0xd9] != 0;
}

namespace
{
struct TraceFilter
{
    void** methods;
    const void* point;
    bool result;
};

struct TraceEntity
{
    void** methods;
    byte reserved[0x4d0];
    int type;

    template<typename T>
    FORCEINLINE T Call(int offset)
    {
        return reinterpret_cast<T (*)(TraceEntity*)>(methods[offset / 8])(this);
    }
};

struct HandleRef
{
    byte reserved[8];
    u32 handle;
};

struct EntityHandle
{
    struct Methods
    {
        void* reserved[6];
        TraceEntity* (*GetEntity)(EntityHandle*);
    }* methods;
};

struct EntityList
{
    struct Methods
    {
        void* reserved[5];
        EntityHandle* (*Lookup)(EntityList*, u32*);
    }* methods;
};

extern "C" EntityList g_EntListMgr_1421B3FA8;
}

// @decomp va=0x1409eaf80 symbol=TraceFilter_VisitEntity_1409EAF80 status=cleaned name=TraceFilter_VisitEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int TraceFilter_VisitEntity_1409EAF80(TraceFilter* self, const HandleRef* ref)
{
    u32 handle = ref->handle;
    auto* list = &g_EntListMgr_1421B3FA8;
    EntityHandle* object = list->methods->Lookup(list, &handle);
    TraceEntity* entity;
    void* hit;
    if (!object)
        goto skip;
    entity = object->methods->GetEntity(object);
    if (!entity || !entity->Call<bool>(0x5c0))
        goto skip;
    if (entity->type != 0x15 && !entity->Call<bool>(0x5b8) && !(entity->Call<u32>(0x290) & 0x80000u))
        goto skip;

    hit = entity->Call<void*>(0x10);
    if (Client_TraceFlagCheck_1409DFD80(self->point, hit))
    {
        self->result = false;
        return 1;
    }
skip:
    return 0;
}
