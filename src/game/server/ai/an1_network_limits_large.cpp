// Server AI set lower limit and clear fireteam.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[1];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0x620 - 0x5a];
    unsigned leader;
    byte pad3[0x11f8 - 0x624];
    float low, high;
    byte pad4[0x64b0 - 0x1200];
    int fireteamSlot;

    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[index], 0x200);
    }
    template <class T> __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
};

struct Entry
{
    NPC* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];

__forceinline NPC* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(handle);
    unsigned serial = handle >> 16;
    if (g_Entities_14241F1A8[index].serial != serial)
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}
}

// @decomp va=0x140e85e50 symbol=SetLowerLimit_140E85E50 status=cleaned name=SetLowerLimit subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetLowerLimit_140E85E50(NPC* npc, float value)
{
    npc->Set(npc->low, value);
    float upper = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(npc->high), _mm_set_ss(value)));
    if (npc->high != upper)
        npc->Set(npc->high, upper);
}

// @decomp va=0x140ebcd60 symbol=ClearFireteam_140EBCD60 status=cleaned name=ClearFireteam subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ClearFireteam_140EBCD60(NPC* npc)
{
    npc->Set(npc->fireteamSlot, 4);
    if (Resolve(npc->leader))
    {
        npc->Changed();
        npc->leader = ~0u;
    }
}
