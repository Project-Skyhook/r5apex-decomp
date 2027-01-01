// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "vscript/script_variant.h"
#include "tier0/platform.h"
#include "tier0/index_bits.h"

namespace
{
using ScriptCallback::Variant;
using ScriptCallback::g_ServerVM_14D4EA680;
using ScriptCallback::ScriptCall_141055BF0;

struct Player
{
    u8 pad0[0x60dc];
    u32 buttons;
    u32 pressed;
    u32 released;
    u32 lastButtons;
    u8 pad60ec[8];
    float forwardMove;
    float sideMove;
    float previousForwardMove;
    float previousSideMove;
    u8 pad6104[0x6234 - 0x6104];
    float usePressedTime;
    float lastUseTime;
};

static_assert(offsetof(Player, buttons) == 0x60dc, "Player buttons");
static_assert(offsetof(Player, forwardMove) == 0x60f4, "Forward input");
static_assert(offsetof(Player, usePressedTime) == 0x6234, "Use press time");

struct Globals
{
    u8 pad0[0x10];
    float time;
};

struct Toggle
{
    u8 pad0[0x6c];
    int enabled;
};

extern "C" Globals* g_Globals_14D4EC368;
extern "C" const Toggle* g_UseRepeat_142325B88;
extern "C" void* g_ActionPressed_141726218;
extern "C" void* g_UsePressed_141726198;
extern "C" void* g_UseReleased_1417261B8;
extern "C" void* g_UseRepeated_141725C38;
extern "C" void* ScriptInstance_140B5EB70(void*);

static FORCEINLINE void Notify(Player* player, void* callback)
{
    if (!callback)
        return;

    void* instance = ScriptInstance_140B5EB70(player);
    Variant argument;
    argument.flags = 0;
    // An entity argument carries the object without an element count.
    argument.kind = 35;
    argument.object = instance;
    ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, &argument, 1, nullptr, nullptr);
}
}

// @decomp va=0x140be31b0 symbol=UpdatePlayerButtons_140BE31B0 status=cleaned name=UpdatePlayerButtons subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePlayerButtons_140BE31B0(
    Player* player, float forward, float side, u32 buttons)
{
    const u32 previous = player->buttons;
    const u32 changed = IndexOps::ThroughSimd(buttons ^ previous);
    const u32 pressed = changed & buttons;
    const u32 inverse = ~buttons;
    const u32 released = inverse & changed;
    const float current = g_Globals_14D4EC368->time;
    u32 synthesize = 0;
    constexpr u32 action = 0x1000;
    constexpr u32 use = 0x20;
    constexpr u32 extendedUse = 0x8000000;
    constexpr u32 eitherUse = use | extendedUse;
    constexpr float useDelay = 0.2f;

    if ((pressed & action) && !(previous & action))
        Notify(player, g_ActionPressed_141726218);

    if (pressed & eitherUse)
    {
        player->usePressedTime = current;
        if (!(previous & eitherUse))
            Notify(player, g_UsePressed_141726198);
    }
    else if ((buttons & extendedUse) && (current - player->usePressedTime >= useDelay))
    {
        synthesize = use;
    }

    if ((released & eitherUse) && !(buttons & eitherUse))
        Notify(player, g_UseReleased_1417261B8);

    if (released & extendedUse)
    {
        const float pressedTime = player->usePressedTime;
        const float remaining = useDelay - (current - pressedTime);
        if (remaining > 0.0f)
            synthesize |= action;
        else
        {
            if (remaining > -0.25f && (!g_UseRepeat_142325B88->enabled || pressedTime > player->lastUseTime))
                synthesize |= action;
            Notify(player, g_UseRepeated_141725C38);
        }
    }

    // Script callbacks may have changed the stored buttons.
    const u32 old = player->buttons;
    const u32 effective = buttons | synthesize;
    const u32 delta = effective ^ old;
    player->lastButtons = old;
    player->buttons = effective;
    player->pressed = IndexOps::ThroughCarry(effective) & delta;
    player->previousForwardMove = player->forwardMove;
    player->previousSideMove = player->sideMove;
    player->sideMove = side;
    player->forwardMove = forward;
    player->released = ~effective & delta;
}
