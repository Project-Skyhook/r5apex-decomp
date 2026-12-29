// Client status effect registration.
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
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

struct Manager { byte pad[0xa30]; unsigned serial; };
extern "C" Manager* g_Manager_168160A78;
extern "C" int g_Count_14D4D96B4;
extern "C" bool Validate_14089CB30(const char*, Entity*);
extern "C" void Notify_1405BE1D0(byte*, int, byte*);

// @decomp va=0x14089ce50 symbol=StatusEffect_AddEndless_14089CE50 status=cleaned name=StatusEffect_AddEndless subsys=client_entities
extern "C" DECOMP_NOINLINE int StatusEffect_AddEndless_14089CE50(Entity* entity, int type, float severity)
{
    if (!Validate_14089CB30("StatusEffect_AddEndless", entity))
        return -1;
    if (type < 0 || type >= g_Count_14D4D96B4)
    {
        ReportError_1408DDB70("Effect type #%d is not a valid index. Only values from script enum '%s' are valid.\n",
                              type, "eStatusEffect");
        return -1;
    }
    Effects list;
    if (!list.Get(entity))
    {
        ReportError_1408DDB70("Could not get or set up status effects for entity '%s' (this can only be done on the server)",
                              entity->methods->ClassName(entity));
        return -1;
    }
    for (size_t i = 0; i < list.endlessCount; ++i)
    {
        if (!list.endless[i].id)
        {
            if (entity->plugin)
            {
                auto* plugin = reinterpret_cast<byte*>(entity->plugin);
                Notify_1405BE1D0(plugin + 0x18, 2, plugin + 0x8b4);
            }
            unsigned serial = g_Manager_168160A78->serial;
            g_Manager_168160A78->serial = (serial + 1) & 1023;
            auto amount = _mm_min_ss(_mm_max_ss(_mm_set_ss(severity), _mm_setzero_ps()), _mm_set_ss(1.0f));
            u64 offset;
            _addcarry_u64(0, i, i, &offset);
            unsigned id = (((((unsigned(type) << 10) | serial) << 8) | int(_mm_cvtss_f32(amount) * 255.0f)) << 7) | 1;
            auto* entries = reinterpret_cast<byte*>(list.endless);
            reinterpret_cast<Effect*>(entries + offset * sizeof(u64))->id = id;
            return id;
        }
    }
    return -1;
}

}
