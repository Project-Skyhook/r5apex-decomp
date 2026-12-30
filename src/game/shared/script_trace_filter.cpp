// @decomp-flags /fp:precise
#include "vscript/script_variant.h"
#include "game/shared/entity_handle.h"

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

extern "C" void* g_Check_141722EB8;

static FORCEINLINE bool CallPair(void* vm, void* callback, void* owner, void* other, Variant& result)
{
    Variant args[2];
    args[0].object = owner;
    args[0].flags = 0;
    args[0].kind = 35;
    args[1].flags = 0;
    args[1].kind = 35;
    args[1].object = other;
    ScriptCall_141055BF0(vm, callback, args, 2, &result, nullptr);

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

template<void* (*GetInstance)(void*), void*& vm>
static FORCEINLINE bool CheckHit(Filter* filter, void* entity)
{
    Variant result;
    result.object = nullptr;
    result.flags = 0;
    result.kind = 35;
    void* other = GetInstance(entity);
    void* owner = filter->owner ? GetInstance(filter->owner) : nullptr;
    return CallPair(vm, filter->callback, owner, other, result);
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

static FORCEINLINE bool CheckClientPair(void* self, void* entity, void* callback)
{
    Variant result;
    result.flags = 0;
    result.kind = 35;
    result.object = nullptr;
    void* other = ClientInstance_1407D9330(entity);
    void* owner = ClientInstance_1407D9330(self);
    return CallPair(g_ClientVM_14D4D9700, callback, owner, other, result);
}

// @decomp va=0x140867810 symbol=CheckEntityPair_140867810 status=cleaned name=CheckEntityPair subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckEntityPair_140867810(void* self, void* entity)
{
    void* callback = g_Check_141722EB8;
    if (callback && !CheckClientPair(self, entity, callback))
        return false;
    return true;
}
}

namespace PlayerScriptCondition
{
struct Entity { byte data[0xd79]; bool disabled; };
struct Slot { Entity* entity; u32 serial; byte pad[20]; };
extern "C" Slot g_Entities_141F33F58[];

struct Handle
{
    u32 value;
    FORCEINLINE u32 Index() const { return value & 0xffff; }
    FORCEINLINE Entity* Get() const
    {
        if (!EntityHandles::IsAssigned(value))
            return nullptr;
        Slot& slot = g_Entities_141F33F58[Index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};
struct Player
{
    byte data[0x118];
    Handle parent;
    byte pad1[0x730 - 0x11c];
    bool disabled;
    byte pad2[0x1788 - 0x731];
    Handle target;
    byte pad3[0x1c25 - 0x178c];
    bool enabled;
    byte pad4[0x2240 - 0x1c26];
    byte* settings;
    byte pad5[0x30cc - 0x2248];
    float lastTime;
};
struct Globals { byte pad[16]; float time; };
extern "C" unsigned g_Mode_1423880E0;
extern "C" Globals* g_Globals_14171F448;

// @decomp va=0x14085e6d0 symbol=GetEligiblePlayer_14085E6D0 status=cleaned name=GetEligiblePlayer subsys=client_entities
extern "C" DECOMP_NOINLINE Player* GetEligiblePlayer_14085E6D0(Player* player)
{
    int mode = *reinterpret_cast<int*>(player->settings + g_Mode_1423880E0);
    if (mode != 1 && mode != 3)
        return nullptr;
    if (player->disabled || !player->enabled)
        return nullptr;
    Entity* target = player->target.Get();
    if (!target || target->disabled || player->parent.Get())
        return nullptr;
    void* callback = ScriptTrace::g_Check_141722EB8;
    if (callback && !ScriptTrace::CheckClientPair(player, player, callback))
        return nullptr;
    if (g_Globals_14171F448->time - player->lastTime < .2f)
        return nullptr;
    return player;
}
}
