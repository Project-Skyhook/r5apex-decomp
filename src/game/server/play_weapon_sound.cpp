// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
static FORCEINLINE const char* FallbackName(const char* name)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(name), 0, &address);
    return reinterpret_cast<const char*>(address);
}

struct Weapon
{
    byte pad[0x11f0];
    unsigned owner;
};
struct Owner
{
    struct Methods
    {
        void* reserved[70];
        bool (*IsNPC)(Owner*);
        void* pad[22];
        bool (*IsPlayer)(Owner*);
    }* methods;
    byte pad[0x499 - 8];
    bool active;
    byte extra[0x15b4 - 0x49a];
    float start, end;
};
struct EntityInfo
{
    Owner* entity;
    unsigned serial;
    byte reserved[36];
};
struct Globals
{
    byte pad[0x28];
    float time;
};
extern "C" EntityInfo g_Entities_14241F1A8[];
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void EmitSound_1410101C0(Weapon*, const char*);
extern "C" void EmitSoundPair_141010570(Weapon*, const char*, const char*);
}

// @decomp va=0x141010cf0 size=314 symbol=PlayWeaponSound_141010CF0 status=cleaned name=PlayWeaponSound subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayWeaponSound_141010CF0(Weapon* w, const char* fallback,
    const char* npc, const char* firstPerson, const char* thirdPerson)
{
    Owner* owner = nullptr;
    unsigned handle = w->owner;
    if (handle != ~0u)
    {
        const auto& info = g_Entities_14241F1A8[u16(handle)];
        if (info.serial == (handle >> 16))
            owner = info.entity;
    }
    if (!owner)
        return;
    if (!owner->active && g_Globals_14D4EC368->time >= owner->start && owner->end >= g_Globals_14D4EC368->time)
        return;
    const char* a = "";
    const char* b = "";
    if (owner->methods->IsNPC(owner))
    {
        if (*npc)
            b = a = npc;
        else
        {
            a = firstPerson;
            b = thirdPerson;
        }
    }
    else if (owner->methods->IsPlayer(owner))
    {
        a = firstPerson;
        b = thirdPerson;
    }
    if (*FallbackName(fallback))
    {
        if (!*a)
            a = fallback;
        if (!*b)
            b = fallback;
    }
    if (a == b)
    {
        if (*a)
            EmitSound_1410101C0(w, a);
    }
    else
        EmitSoundPair_141010570(w, a, b);
}
