#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Entity
{
    byte pad[0x58];
    short edict;
    byte gap[0x328 - 0x5a];
    byte collision[0xaa8 - 0x328];
    u32 netFlags;
    byte gap2[0xb20 - 0xaac];
    bool active;
    byte gap3[3];
    int mode;
};

struct ServerGlobals
{
    byte pad[0x78];
    short* flags;
};

struct World
{
    byte pad[0xb38];
    u32 flags;
};

struct Object
{
    byte pad[0xd8];
    u32 flags;
};

struct Player
{
    byte pad[0x67b8];
    bool enabled;
};

extern "C" ServerGlobals* g_server_14D4EC368;
extern "C" World* g_world_14D4ECEF8;
extern "C" bool g_debug_14D4EBF19;
extern "C" bool g_debug_14D4EA6AF;

extern "C" void ApplyValue_140C7D420(Entity*, void*, float);
extern "C" void UpdateCollision_140B73330(void*, const Vector*, const Vector*);
extern "C" void UpdateLink_140D650C0(Entity*, Entity*, int);
extern "C" bool CheckLink_140D64EA0(Entity*, Entity*);
extern "C" void SetFlag_140B59DB0(Entity*, int);
extern "C" void NetVar_SetFlagBit48_140D12080(u32*, bool, int);
extern "C" void ApplyMode_140D44BC0(Entity*, int);
extern "C" void ApplyRange_140BE7E40(Player*, Entity*, int, int);
extern "C" void SetObjectFlag_140E460D0(Object*, bool, u32);
extern "C" void RecordCounter_140234980(const char*, ...);
extern "C" int ParseInt_1411ADD80(const char*);

static FORCEINLINE void Notify(Entity* entity)
{
    if (entity->edict != -1)
        _InterlockedOr16(g_server_14D4EC368->flags + entity->edict + 32, 0x200);
}
}

// @decomp va=0x140d74490 size=109 symbol=SetEntityMode_140D74490 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityMode_140D74490(Entity* entity, int mode)
{
    if (entity->active)
    {
        Notify(entity);
        entity->active = false;
    }
    if (entity->mode != mode)
    {
        Notify(entity);
        entity->mode = mode;
    }
}

// @decomp va=0x140d745b0 size=7 symbol=SelectMode0_140D745B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SelectMode0_140D745B0(Entity* entity)
{
    SetEntityMode_140D74490(entity, 0);
}

// @decomp va=0x140d091a0 size=15 symbol=SetNetworkFlag0_140D091A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkFlag0_140D091A0(Entity* entity, bool enabled)
{
    NetVar_SetFlagBit48_140D12080(&entity->netFlags, enabled, 0);
}

// @decomp va=0x140d745c0 size=10 symbol=SelectMode1_140D745C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SelectMode1_140D745C0(Entity* entity)
{
    SetEntityMode_140D74490(entity, 1);
}

// @decomp va=0x140d091b0 size=18 symbol=SetNetworkFlag1_140D091B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkFlag1_140D091B0(Entity* entity, bool enabled)
{
    NetVar_SetFlagBit48_140D12080(&entity->netFlags, enabled, 1);
}

// @decomp va=0x140d745d0 size=10 symbol=SelectMode2_140D745D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SelectMode2_140D745D0(Entity* entity)
{
    SetEntityMode_140D74490(entity, 2);
}

// @decomp va=0x140d091d0 size=18 symbol=SetNetworkFlag2_140D091D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkFlag2_140D091D0(Entity* entity, bool enabled)
{
    NetVar_SetFlagBit48_140D12080(&entity->netFlags, enabled, 2);
}

// @decomp va=0x140c475b0 size=8 symbol=ResetEntityValue_140C475B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ResetEntityValue_140C475B0(Entity* entity, void* data)
{
    ApplyValue_140C7D420(entity, data, 0.0f);
}

// @decomp va=0x140c61d00 size=20 symbol=HasWorldFlag_140C61D00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasWorldFlag_140C61D00(u32 bit)
{
    return (g_world_14D4ECEF8->flags & (1u << bit)) != 0;
}

// @decomp va=0x140c961e0 size=12 symbol=SetCollisionBounds_140C961E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetCollisionBounds_140C961E0(Entity* entity, const Vector* mins, const Vector* maxs)
{
    UpdateCollision_140B73330(entity->collision, mins, maxs);
}

// @decomp va=0x140ce7270 size=14 symbol=UpdateEntityLink_140CE7270 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateEntityLink_140CE7270(Entity* entity, Entity* other)
{
    if (other)
        UpdateLink_140D650C0(entity, other, 0);
}

// @decomp va=0x140ce7280 size=13 symbol=CheckEntityLink_140CE7280 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CheckEntityLink_140CE7280(Entity* entity, Entity* other)
{
    if (!other)
        return false;
    return CheckLink_140D64EA0(entity, other);
}

// @decomp va=0x140cfea90 size=19 symbol=ParseCommandIndex_140CFEA90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ParseCommandIndex_140CFEA90(const byte* args)
{
    if (*reinterpret_cast<const int*>(args + 4) >= 2)
        ParseInt_1411ADD80(*reinterpret_cast<const char* const*>(args + 0x418));
}

// @decomp va=0x140d003a0 size=15 symbol=ToggleDebug_140D003A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ToggleDebug_140D003A0()
{
    g_debug_14D4EBF19 = !g_debug_14D4EBF19;
}

// @decomp va=0x140d003b0 size=15 symbol=ToggleDebug_140D003B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ToggleDebug_140D003B0()
{
    g_debug_14D4EA6AF = !g_debug_14D4EA6AF;
}

// @decomp va=0x140d03430 size=10 symbol=SetFlag32_140D03430 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetFlag32_140D03430(Entity* entity)
{
    SetFlag_140B59DB0(entity, 0x20);
}

// @decomp va=0x140d450f0 size=10 symbol=SetModeOne_140D450F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetModeOne_140D450F0(Entity* entity)
{
    ApplyMode_140D44BC0(entity, 1);
}

// @decomp va=0x140dc9050 size=12 symbol=SendLowTenBits_140DC9050 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendLowTenBits_140DC9050(void*, void*, const u32* value, u32* out)
{
    *out = *value & 0x3ff;
}

// @decomp va=0x140dcfb80 size=13 symbol=SelectPlayerData_140DCFB80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void* SelectPlayerData_140DCFB80(void*, const Player* player, void* data)
{
    return player->enabled ? data : nullptr;
}

// @decomp va=0x140dd4ba0 size=14 symbol=ApplyPlayerValue_140DD4BA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyPlayerValue_140DD4BA0(Player* player, Entity* entity, int value)
{
    if (entity)
        ApplyRange_140BE7E40(player, entity, value, value);
}

// @decomp va=0x140e05ee0 size=9 symbol=SendOneBasedIndex_140E05EE0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendOneBasedIndex_140E05EE0(void*, void*, const int* value, int* out)
{
    *out = *value + 1;
}

// @decomp va=0x140e05fe0 size=20 symbol=SendOptionalIndex_140E05FE0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendOptionalIndex_140E05FE0(void*, void*, const int* value, int* out)
{
    *out = value ? *value : 0;
}

// @decomp va=0x140e46320 size=17 symbol=SetObjectFlag8_140E46320 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetObjectFlag8_140E46320(Object* object, bool enabled)
{
    if (object)
        SetObjectFlag_140E460D0(object, enabled, 1u << 8);
}

// @decomp va=0x140e46340 size=17 symbol=SetObjectFlag9_140E46340 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetObjectFlag9_140E46340(Object* object, bool enabled)
{
    if (object)
        SetObjectFlag_140E460D0(object, enabled, 1u << 9);
}

// @decomp va=0x140e46360 size=17 symbol=SetObjectFlag21_140E46360 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetObjectFlag21_140E46360(Object* object, bool enabled)
{
    if (object)
        SetObjectFlag_140E460D0(object, enabled, 1u << 21);
}

// @decomp va=0x140e46380 size=20 symbol=HasObjectFlag21_140E46380 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasObjectFlag21_140E46380(const Object* object)
{
    if (object)
        return (object->flags & (1u << 21)) != 0;
    return false;
}

// @decomp va=0x140e463a0 size=17 symbol=SetObjectFlag23_140E463A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetObjectFlag23_140E463A0(Object* object, bool enabled)
{
    if (object)
        SetObjectFlag_140E460D0(object, enabled, 1u << 23);
}

// @decomp va=0x140e463c0 size=20 symbol=HasObjectFlag23_140E463C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasObjectFlag23_140E463C0(const Object* object)
{
    if (object)
        return (object->flags & (1u << 23)) != 0;
    return false;
}

// @decomp va=0x140e48160 size=18 symbol=RecordScriptCounter_140E48160 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RecordScriptCounter_140E48160(const char* name, int value)
{
    RecordCounter_140234980("script.%s:%i|c", name, value);
}
