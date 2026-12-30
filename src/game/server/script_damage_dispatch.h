#pragma once
#include <intrin.h>
#include "game/server/entity_handle_lookup.h"
#include "vscript/script_variant.h"

namespace DamageEvent
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;
extern "C" void* ScriptInstance_140B5EB70(void*);

struct DamageArgument
{
    void* owner;
    void* damageInfo;
};
extern "C" void* g_DamageCallback_141729188;
extern "C" byte g_DamageType_142348D70[];
extern "C" void* RegisterInstance_141056680(void*, void*, DamageArgument*, u32);
extern "C" void ReleaseInstance_1410567B0(void*, void*);

static FORCEINLINE void Dispatch(void*, void* entity, void* info)
{
    if (!g_DamageCallback_141729188)
        return;
    DamageArgument damage = {nullptr, info};
    void* handle = RegisterInstance_141056680(g_ServerVM_14D4EA680, g_DamageType_142348D70, &damage, 0xA008000);
    void* instance = entity ? ScriptInstance_140B5EB70(entity) : nullptr;
    Variant args[2];
    args[0].flags = 0;
    args[1].flags = 0;
    args[0].kind = 35;
    args[1].kind = 35;
    args[0].object = instance;
    args[1].object = handle;
    ScriptCall_141055BF0(g_ServerVM_14D4EA680, g_DamageCallback_141729188, args, 2, nullptr, nullptr);
    ReleaseInstance_1410567B0(g_ServerVM_14D4EA680, handle);
}
}

// Sends a damage event to the script callback and entity output.

namespace DamageOutput
{
struct Damage
{
    byte pad[0x2c];
    unsigned source;
};
struct Entity
{
    struct Methods
    {
        void* pad[0x6f8 / 8];
        void (*ChangeFlags)(Entity*, int*);
        void* gap[0xe8 / 8];
        void (*ChangeLifeState)(Entity*, byte*);
    }* methods;
    byte pad[0x50];
    short index;
    byte gap[0xc1 - 0x5a];
    byte notify;
    byte gap2[0x218 - 0xc2];
    int damageTick;
    byte gapFlags[0x234 - 0x21c];
    int flags;
    byte gap3[0x499 - 0x238];
    byte lifeState;
    byte gap4[10];
    byte active;
    byte gap5[0x4f0 - 0x4a5];
    byte output[0x610 - 0x4f0];
    void* damageOutput;
    byte gapOutput[0x63c - 0x618];
    byte report;
    byte gap6[0x5a6c - 0x63d];
    int state;
};
struct Server
{
    byte pad[0x78];
    struct
    {
        byte pad[0x40];
        short dirty[1];
    }* entities;
};
struct ScriptArg
{
    void* handle;
    unsigned reserved;
    unsigned type;
};
struct ScriptInstance
{
    void* reserved;
    Damage* damage;
};
struct ScriptContext;

extern "C" ScriptContext* g_ScriptContext_14D4EA680;
extern "C" void* g_DamageCallback_1417291A8;
extern "C" byte g_DamageType_142348D70[];
extern "C" Server* g_Server_14D4EC368;
extern "C" void* MakeDamageScriptValue_141056680(ScriptContext*, const void*, ScriptInstance*, int);
extern "C" void* GetScriptEntity_140B5EB70(Entity*);
extern "C" void RunDamageCallback_141055BF0(ScriptContext*, void*, const ScriptArg*, int, void*, void*);
extern "C" void ReleaseDamageScriptValue_1410567B0(ScriptContext*, void*);
extern "C" void RunDamageOutput_141059C00(ScriptContext*, void*, int, void*, const ScriptArg*, void*, int);

static FORCEINLINE void Dispatch(void*, Entity* entity, Damage* damage)
{
    alignas(16) struct
    {
        ScriptArg arg;
        ScriptInstance value;
        ScriptArg args[2];
    } storage;
    if (g_DamageCallback_1417291A8)
    {
        storage.value.damage = damage;
        storage.value.reserved = nullptr;
        void* handle = MakeDamageScriptValue_141056680(g_ScriptContext_14D4EA680, g_DamageType_142348D70, &storage.value, 0xa008000);
        void* scriptEntity = entity ? GetScriptEntity_140B5EB70(entity) : nullptr;
        storage.args[0].type = 0x230000;
        storage.args[1].type = 0x230000;
        storage.args[0].handle = scriptEntity;
        storage.args[1].handle = handle;
        RunDamageCallback_141055BF0(g_ScriptContext_14D4EA680, g_DamageCallback_1417291A8, storage.args, 2, nullptr, nullptr);
        ReleaseDamageScriptValue_1410567B0(g_ScriptContext_14D4EA680, handle);
    }

    storage.arg.type = 0;
    storage.arg.handle = nullptr;
    const unsigned source = damage->source;
    Entity* attacker;
    if (source != ~0u)
    {
        const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(source)];
        if (entry.serial == source >> 16)
            attacker = reinterpret_cast<Entity*>(entry.entity);
        else
            attacker = nullptr;
    }
    else
        attacker = nullptr;
    auto* vm = g_ScriptContext_14D4EA680;
    if (vm && entity->damageOutput)
    {
        void* argument;
        void* output;
        if (attacker)
        {
            argument = GetScriptEntity_140B5EB70(attacker);
            output = entity->damageOutput;
            vm = g_ScriptContext_14D4EA680;
        }
        else
        {
            argument = nullptr;
            output = entity->damageOutput;
        }
        auto* arg = reinterpret_cast<float*>(&storage.arg);
        const __m128 data = _mm_loadu_ps(arg);
        _ReadWriteBarrier();
        *reinterpret_cast<__m128*>(arg) = data;
        RunDamageOutput_141059C00(vm, output, 0x13, argument, &storage.arg, nullptr, 0);
    }
    if (entity->damageTick != -1)
    {
        const short index = entity->index;
        if (index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->entities->dirty[index], 0x200);
        entity->damageTick = -1;
    }
}
}
