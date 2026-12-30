// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/client/c_status_effects.h"
#include <float.h>
#include <intrin.h>

namespace ClientStatusEffects
{
struct Globals { byte pad[0x28]; float now; };
extern "C" Globals* g_Globals_14171F448;

static DECOMP_NOINLINE bool FindSlot_14089C8E0(Entity*, int type, Timed* effects, size_t count, size_t* slot)
{
    float now = g_Globals_14171F448->now;
    for (size_t i = 0; i < count; ++i)
    {
        if (now > effects[i].end && !(effects[i].remaining > 0.0f))
        {
            *slot = i;
            return true;
        }
    }

    size_t match = size_t(-1);
    size_t other = size_t(-1);
    float matchTime = FLT_MAX;
    float otherTime = FLT_MAX;
    for (size_t i = 0; i < count; ++i)
    {
        int effectType = (int(effects[i].id) >> 25) & 127;
        float end = effects[i].remaining > 0.0f ? FLT_MAX : effects[i].end;
        if (effectType == type)
        {
            if (end <= matchTime)
            {
                matchTime = end;
                match = i;
            }
        }
        else if (end <= otherTime)
        {
            otherTime = end;
            other = i;
        }
    }
    *slot = match != size_t(-1) ? match : other;
    return true;
}

// @decomp va=0x14089cbc0 symbol=StatusEffect_AddTimedInternal_14089CBC0 status=cleaned name=StatusEffect_AddTimedInternal subsys=client_entities
extern "C" DECOMP_NOINLINE int StatusEffect_AddTimedInternal_14089CBC0(Entity* entity, int type, float severity, float duration, float easeOut)
{
    // The script wrapper checks for storage before calling. Direct player calls
    // use the timed effects embedded in the player.
    Effects list;
    if (!list.Get(entity))
        ReportError_1408DDB70("Could not get or set up status effects for entity '%s' (this can only be done on the server)", entity->methods->ClassName(entity));
    size_t index;
    if (!FindSlot_14089C8E0(entity, type, list.timed, list.timedCount, &index))
        return -1;
    if (entity->plugin)
    {
        auto* plugin = reinterpret_cast<byte*>(entity->plugin);
        Notify_1405BE1D0(plugin + 0x18, 2, plugin + 0x8b4);
    }
    unsigned serial = g_Manager_168160A78->serial;
    auto amount = _mm_min_ss(_mm_max_ss(_mm_set_ss(severity), _mm_setzero_ps()), _mm_set_ss(1.0f));
    Timed& effect = list.timed[index];
    g_Manager_168160A78->serial = (serial + 1) & 1023;
    unsigned id = ((((unsigned(type) << 10) | serial) << 8) | int(_mm_cvtss_f32(amount) * 255.0f)) << 7;
    effect.id = id;
    effect.end = duration + g_Globals_14171F448->now;
    effect.easeOut = easeOut;
    return id;
}
}
