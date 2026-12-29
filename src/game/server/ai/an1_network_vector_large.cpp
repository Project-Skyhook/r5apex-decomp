// Server AI set network vector.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Settings
{
    byte pad[0x1a62];
    bool overrideValue;
    Vector value;
    byte pad2[0x1e10 - 0x1a70];
};
extern "C" Settings* g_Settings_165E4B850;
struct NPC
{
    struct Methods
    {
        void* slots[269];
        void (*NetworkStateChanged)(NPC*, float*);
    }* methods;
    byte pad[0x56c - 8];
    Vector value;
    byte pad2[0x5b40 - 0x578];
    int settings;
};
static FORCEINLINE void Set(Vector* value, float& field, float next)
{
    if (field != next)
    {
        NPC* npc = reinterpret_cast<NPC*>(reinterpret_cast<byte*>(value) - 0x56c);
        npc->methods->NetworkStateChanged(npc, &field);
        field = next;
    }
}
static FORCEINLINE void Assign(Vector* value, const Vector& next)
{
    Set(value, value->x, next.x);
    Set(value, value->y, next.y);
    Set(value, value->z, next.z);
}
}

// @decomp va=0x140e9b750 symbol=SetNetworkVector_140E9B750 status=cleaned name=SetNetworkVector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNetworkVector_140E9B750(NPC* npc, const Vector& next, bool force)
{
    const Settings& settings = g_Settings_165E4B850[npc->settings];
    if (!force && settings.overrideValue)
        Assign(&npc->value, settings.value);
    else
        Assign(&npc->value, next);
}
