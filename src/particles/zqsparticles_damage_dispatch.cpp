// Sends a damage event to the script callback and entity output.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Damage
{
    byte pad[0x2c];
    unsigned source;
};
struct Entity
{
    byte pad[0x58];
    short index;
    byte pad2[0x218 - 0x5a];
    int damageTick;
    byte pad3[0x610 - 0x21c];
    void* damageOutput;
};
struct HandleEntry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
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
extern "C" HandleEntry g_Entities_14241F1A8[];
extern "C" Server* g_Server_14D4EC368;
extern "C" void* MakeDamageScriptValue_141056680(ScriptContext*, const void*, ScriptInstance*, int);
extern "C" void* GetScriptEntity_140B5EB70(Entity*);
extern "C" void RunDamageCallback_141055BF0(ScriptContext*, void*, const ScriptArg*, int, void*, void*);
extern "C" void ReleaseDamageScriptValue_1410567B0(ScriptContext*, void*);
extern "C" void RunDamageOutput_141059C00(ScriptContext*, void*, int, void*, const ScriptArg*, void*, int);
}

// @decomp va=0x140bb4c90 symbol=DispatchScriptDamage_140BB4C90 status=cleaned name=DispatchScriptDamage subsys=particles
extern "C" DECOMP_NOINLINE void DispatchScriptDamage_140BB4C90(void*, Entity* entity, Damage* damage)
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
        const auto& entry = g_Entities_14241F1A8[static_cast<u16>(source)];
        if (entry.serial == source >> 16)
            attacker = entry.entity;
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
