// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientEndlessEffects
{
struct Entity;
struct Methods
{
    void* reserved[118];
    Entity* (*Next)(Entity*);
    void* gap[19];
    const char* (*ClassName)(Entity*);
    void* gap1[12];
    bool (*IsPlayer)(Entity*);
    void* gap2;
    bool (*HasInlineEffects)(Entity*);
    void* gap3[25];
    bool (*IsNPC)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte reserved[0x9d0 - 8];
    Entity* plugin;
};
struct Effect
{
    void* methods;
    u32 id;
};

struct Timed
{
    void* methods;
    u32 id;
    float end, easeOut, remaining;
};

extern "C" void ReportError_1408DDB70(const char*, ...);
struct Effects
{
    Timed* timed;
    Effect* endless;
    size_t timedCount, endlessCount;

    FORCEINLINE bool Get(Entity* entity)
    {
        if (entity->methods->IsPlayer(entity))
        {
            timedCount = 10;
            endlessCount = 10;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x1d20);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x1e10);
        }
        else if (entity->methods->IsNPC(entity))
        {
            timedCount = 3;
            endlessCount = 6;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0x1940);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0x1988);
        }
        else if (entity->methods->HasInlineEffects(entity))
        {
            timedCount = 10;
            endlessCount = 10;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(entity) + 0xa10);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(entity) + 0xb00);
        }
        else
        {
            timedCount = 1;
            endlessCount = 1;
            Entity* plugin = entity->plugin;
            if (!plugin)
                return false;
            timed = reinterpret_cast<Timed*>(reinterpret_cast<u8*>(plugin) + 0xa00);
            endless = reinterpret_cast<Effect*>(reinterpret_cast<u8*>(plugin) + 0xa18);
        }
        return true;
    }
};

extern "C" void Notify_1405BE1D0(byte*, int, byte*);


struct EffectTime { byte pad[0x28]; float current; };
struct EffectInfo { const char* name; byte pad[32]; };
extern "C" EffectTime* g_Globals_14171F448;
extern "C" EffectInfo g_Effects_1685ACBE0[];

static FORCEINLINE void Notify(Entity* entity)
{
    auto* plugin = reinterpret_cast<byte*>(entity->plugin);
    if (plugin)
        Notify_1405BE1D0(plugin + 0x18, 2, plugin + 0x8b4);
}

// @decomp va=0x14089d3a0 symbol=StatusEffect_Pause_14089D3A0 status=cleaned name=StatusEffect_Pause subsys=client_entities
extern "C" DECOMP_NOINLINE int StatusEffect_Pause_14089D3A0(Entity* __restrict entity, u32 id, u32 mask, bool pause)
{
    id = static_cast<u32>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(id))));

    Effects list;
    if (!list.Get(entity))
        return 0;
    if (id & 1)
    {
        ReportError_1408DDB70("Cannot set pause state on endless status effect: %s ", g_Effects_1685ACBE0[id >> 25].name);
        return 0;
    }
    float now = g_Globals_14171F448->current;
    int changed = 0;
    for (size_t i = 0; i < list.timedCount; ++i)
    {
        Timed& effect = list.timed[i];
        if (now > effect.end && 0.f >= effect.remaining)
            continue;
        if ((id & mask) != (effect.id & mask))
            continue;
        if (u8(effect.remaining > 0.f) == pause)
            continue;
        if (pause)
            effect.remaining = effect.end - now;
        else
        {
            effect.end = effect.remaining + now;
            effect.remaining = 0.f;
        }
        Notify(entity);
        ++changed;
    }
    return changed;
}
// @decomp va=0x14089d220 symbol=StatusEffect_Remove_14089D220 status=cleaned name=StatusEffect_Remove subsys=client_entities
extern "C" DECOMP_NOINLINE bool StatusEffect_Remove_14089D220(Entity* entity, u32 id)
{
    Effects list;
    if (!list.Get(entity))
        return false;
    if (id & 1)
    {
        for (size_t i = 0; i < list.endlessCount; ++i)
        {
            if (id == list.endless[i].id)
            {
                list.endless[static_cast<int>(i)].id = 0;
                Notify(entity);
                return true;
            }
        }
    }
    else
    {
        const float now = g_Globals_14171F448->current;
        for (size_t i = 0; i < list.timedCount; ++i)
        {
            const Timed& effect = list.timed[i];
            if (now > effect.end && !(effect.remaining > 0.f))
                continue;
            if (id == effect.id)
            {
                Timed& match = list.timed[static_cast<int>(i)];
                match.end = 0.f;
                match.remaining = 0.f;
                Notify(entity);
                return true;
            }
        }
    }
    return false;
}
}
