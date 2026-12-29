// Server AI set NPC state.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct NPC
{
    struct Methods
    {
        void* slots[418];
        void (*OnStateChange)(NPC*, int, int);
    }* methods;
    byte pad[0xdc0 - 8];
    bool scripted;
    byte pad2[0x5a6c - 0xdc1];
    int state, previous;
    byte pad3[8];
    float lastChangeTime;
    byte pad4[4];
    int ideal;
    byte pad5[0x5a97 - 0x5a88];
    bool alwaysAlert;
    byte pad6[0x5c38 - 0x5a98];
    void* pathfinder;
    byte pad7[0x6238 - 0x5c40];
    Output onStateChange;
};
struct Globals
{
    byte pad[0x10];
    float curtime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void SetEnemy_140EA3E40(NPC*, NPC*, bool);
extern "C" void SetAlert_140F2F960(void*, bool);

__forceinline void SetIdealState(NPC* npc, int state)
{
    if (npc->scripted && npc->ideal == 6 && state != 6)
    {
        _ReadWriteBarrier();
        if (state >= 1 && state <= 3)
            return;
    }
    if (state != npc->ideal && npc->ideal != 7)
    {
        if (npc->alwaysAlert && state == 1)
            state = 2;
        npc->ideal = state;
    }
}
}

// @decomp va=0x140e8f860 symbol=SetNPCState_140E8F860 status=cleaned name=SetNPCState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNPCState_140E8F860(NPC* npc, int state)
{
    if (npc->alwaysAlert && state == 1)
        state = 2;

    npc->previous = npc->state;
    bool changed = false;
    if (state != npc->state)
    {
        npc->lastChangeTime = gpGlobals_14D4EC368->curtime;
        changed = true;
    }
    if (state == 1)
        SetEnemy_140EA3E40(npc, nullptr, true);

    npc->state = state;
    SetIdealState(npc, state);
    SetAlert_140F2F960(npc->pathfinder, state > 1);
    if (changed)
    {
        npc->methods->OnStateChange(npc, npc->previous, npc->state);
        if (npc->previous > 0)
        {
            Variant value;
            Fire_140D0D140(&npc->onStateChange, value, npc, npc, 0.0f);
        }
    }
}
