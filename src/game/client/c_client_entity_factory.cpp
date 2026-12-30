#include "tier0/memalloc.h"
#include <cstring>

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[93];
        bool (*Init)(Entity*, int, int);
    }* methods;
    byte gap[0x452 - 8];
    bool hidden;
    bool dormant;
    byte gap2[0x1440 - 0x454];
    bool active;
    byte gap3[0x1534 - 0x1441];
    bool pending;
    byte tail[0x1580 - 0x1535];
};
static_assert(sizeof(Entity) == 0x1580, "Client entity allocation size");

extern "C"
{
    extern s32 g_Creating_14D4138EC;
    Entity* ConstructEntity_14088E6E0(void* p);
    void UpdateState_14088E9C0(void* p);
    void AttachEntity_1407D57A0(void* p, void* ctx);
}
}

// @decomp va=0x1408969d0 name=CreateEntity subsys=client_entities status=cleaned symbol=CreateEntity_1408969D0
extern "C" DECOMP_NOINLINE void* CreateEntity_1408969D0(u8* ctx)
{
    ++g_Creating_14D4138EC;
    void* mem = MemAlloc_Get()->AllocImpl(sizeof(Entity));
    memset(mem, 0, sizeof(Entity));
    Entity* obj = mem ? ConstructEntity_14088E6E0(mem) : nullptr;
    auto* methods = obj->methods;
    --g_Creating_14D4138EC;
    methods->Init(obj, 0, 0);
    obj->active = true;
    obj->pending = false;
    obj->hidden = false;
    obj->dormant = false;
    UpdateState_14088E9C0(obj);
    AttachEntity_1407D57A0(obj, ctx);
    return *reinterpret_cast<void**>(ctx + 0x10);
}
