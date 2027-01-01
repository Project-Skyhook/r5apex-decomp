// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "vscript/script_variant.h"
#include "tier0/platform.h"
#include "tier0/index_bits.h"

namespace
{
using ScriptCallback::Variant;
using ScriptCallback::g_ClientVM_14D4D9700;
using ScriptCallback::ScriptCall_141055BF0;

struct Player
{
    u8 pad0[9688];
    u32 lastButtons, pressed, released, buttons;
    u8 pad25e8[10300 - 9704];
    float forwardMove;
    float sideMove;
    u8 padding[12492 - 10308];
    float usePressedTime;
    float lastUseTime;
};

static_assert(offsetof(Player, buttons) == 9700, "Player buttons");
static_assert(offsetof(Player, forwardMove) == 10300, "Forward input");
static_assert(offsetof(Player, usePressedTime) == 12492, "Use press time");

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

extern "C" Globals* g_Globals_14171F448;
extern "C" const Toggle* g_UseRepeat_142325B88;
extern "C" void* g_ActionPressed_1417234F8;
extern "C" void* g_UsePressed_141723478;
extern "C" void* g_UseReleased_141723498;
extern "C" void* g_UseRepeated_141722F18;
extern "C" void* ScriptInstance_1407D9330(void*);

static FORCEINLINE void Notify(Player* player, void* callback)
{
    if (!callback)
        return;

    void* instance = ScriptInstance_1407D9330(player);
    Variant argument;
    argument.flags = 0;
    // An entity argument carries the object without an element count.
    argument.kind = 35;
    argument.object = instance;
    ScriptCall_141055BF0(g_ClientVM_14D4D9700, callback, &argument, 1, nullptr, nullptr);
}
}

// @decomp va=0x140859d30 symbol=UpdatePlayerButtons_140859D30 status=cleaned name=UpdatePlayerButtons subsys=client_entities
extern "C" DECOMP_NOINLINE u32 UpdatePlayerButtons_140859D30(
    Player* player, float forward, float side, u32 buttons)
{
    const u32 previous = player->buttons;
    const u32 changed = IndexOps::ThroughSimd(buttons ^ previous);
    const u32 pressed = changed & buttons;
    const u32 inverse = ~buttons;
    const u32 released = inverse & changed;
    const float current = g_Globals_14171F448->time;
    u32 synthesize = 0;
    constexpr u32 action = 0x1000;
    constexpr u32 use = 0x20;
    constexpr u32 extendedUse = 0x8000000;
    constexpr u32 eitherUse = use | extendedUse;
    constexpr float useDelay = 0.2f;

    if ((pressed & action) && !(previous & action))
        Notify(player, g_ActionPressed_1417234F8);

    if (pressed & eitherUse)
    {
        player->usePressedTime = current;
        if (!(previous & eitherUse))
            Notify(player, g_UsePressed_141723478);
    }
    else if ((buttons & extendedUse) && (current - player->usePressedTime >= useDelay))
    {
        synthesize = use;
    }

    if ((released & eitherUse) && !(buttons & eitherUse))
        Notify(player, g_UseReleased_141723498);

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
            Notify(player, g_UseRepeated_141722F18);
        }
    }

    // Script callbacks may have changed the stored buttons.
    const u32 old = player->buttons;
    const u32 effective = buttons | synthesize;
    const u32 delta = effective ^ old;
    player->buttons = effective;
    player->lastButtons = old;
    const u32 pressedNow = IndexOps::ThroughCarry(effective) & delta;
    player->forwardMove = forward;
    player->sideMove = side;
    player->released = ~effective & delta;
    player->pressed = pressedNow;
    return pressedNow;
}
