// @decomp-flags /fp:precise
#include "vscript/script_variant.h"

namespace ScriptTrace
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;
using ScriptCallback::g_ClientVM_14D4D9700;

struct Filter
{
    byte pad[0xd0];
    void* owner;
    void* callback;
};
struct ClientHandle
{
    struct Methods { void* pad[6]; void* (*GetEntity)(ClientHandle*); }* methods;
};
extern "C" bool ServerFilter_140C41580(Filter*, void*, int);
extern "C" bool ClientFilter_1408AE210(Filter*, ClientHandle*, int);
extern "C" void* ServerInstance_140B5EB70(void*);
extern "C" void* ClientInstance_1407D9330(void*);

template<void* (*GetInstance)(void*), void*& vm>
static FORCEINLINE bool CheckHit(Filter* filter, void* entity)
{
    Variant result;
    result.object = nullptr;
    result.flags = 0;
    result.kind = 35;
    void* other = GetInstance(entity);
    void* owner = filter->owner ? GetInstance(filter->owner) : nullptr;
    Variant args[2];
    args[0].object = owner;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].flags = 0;
    args[1].kind = 35;
    args[1].object = other;
    ScriptCall_141055BF0(vm, filter->callback, args, 2, &result, nullptr);

    int kind = result.kind;
    bool hit = false;
    switch (kind)
    {
    case 0: hit = false; break;
    case 1: hit = result.number != 0.f; break;
    case 5: hit = result.integer != 0; break;
    case 6: hit = result.value; break;
    }
    return hit;
}

// @decomp va=0x140fa4700 size=321 symbol=ServerShouldHitEntity_140FA4700 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerShouldHitEntity_140FA4700(Filter* filter, void* entity, int mask)
{
    if (!ServerFilter_140C41580(filter, entity, mask))
        return false;
    if (!entity)
        return false;
    if (entity == filter->owner)
        return false;
    return CheckHit<ServerInstance_140B5EB70, g_ServerVM_14D4EA680>(filter, entity);
}

// @decomp va=0x1409dc350 size=335 symbol=ClientShouldHitEntity_1409DC350 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientShouldHitEntity_1409DC350(Filter* filter, ClientHandle* handle, int mask)
{
    if (!ClientFilter_1408AE210(filter, handle, mask))
        return false;
    if (!handle)
        return false;
    void* entity = handle->methods->GetEntity(handle);
    if (!entity)
        return false;
    if (entity == filter->owner)
        return false;
    return CheckHit<ClientInstance_1407D9330, g_ClientVM_14D4D9700>(filter, entity);
}
}
