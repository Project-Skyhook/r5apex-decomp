// Client UI: releases a script handle stored in HUD state.
#include "tier0/platform.h"

namespace
{
struct HudState
{
    byte reserved[0x224];
    unsigned handle;
};
struct ClientEntity
{
    byte reserved[0x58];
    byte flags;
};
struct EntitySlot
{
    ClientEntity* entity;
    unsigned serial;
    byte reserved[20];
};
struct ScriptArgument
{
    void* instance;
    unsigned data;
    u16 flags;
    u16 type;
};
extern "C" EntitySlot g_Entities_141F33F58[];
extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* g_Callback_1417223A8;
extern "C" void* T13_7D9330(ClientEntity*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);
}

// @decomp va=0x14099e310 symbol=ReleaseHandle_14099E310 status=cleaned name=ReleaseHandle subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ReleaseHandle_14099E310(HudState* state)
{
    unsigned handle = state->handle;
    if (handle == ~0u)
        return;

    EntitySlot& slot = g_Entities_141F33F58[u16(handle)];
    void* instance = (slot.serial == handle >> 16 && slot.entity && !(slot.entity->flags & 1))
        ? T13_7D9330(slot.entity) : nullptr;

    if (void* callback = g_Callback_1417223A8)
    {
        ScriptArgument arg;
        arg.flags = 0;
        arg.type = 0x23;
        arg.instance = instance;
        CallScript_141055BF0(g_ClientVM_14D4D9700, callback, &arg, 1, nullptr, nullptr);
    }
    state->handle = ~0u;
}
