#include <cstring>
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "tier0/index_bits.h"

struct kbutton_t
{
    s32 down[2];
    s32 state;
    u8 pressed;
};

namespace GetButtonBits
{
struct Input
{
    struct Methods
    {
        void* pad[19];
        bool (*UsingController)(Input*);
    };
    Methods* methods;
    bool movementEnabled;
    byte gap[240 - 9];
    unsigned disabled;
};
struct Command
{
    byte pad[36];
    float forward, side;
};
struct Player
{
    byte pad[0x1884];
    float zoom;
    byte gap[0x2600 - 0x1888];
    int mode;
    bool sprinting;
    byte gap2[0x262c - 0x2605];
    unsigned action;
    byte gap3[0x2cc0 - 0x2630];
    Command fallback;
    byte gap4[0x2f50 - 0x2cc0 - sizeof(Command)];
    Command* command;
};
struct Weapon
{
    byte pad[0x134c];
    int zoomState;
    byte gap[0x1a2d - 0x1350];
    bool aimOnAttack;
};
struct Slot
{
    Player* player;
    unsigned serial;
    byte pad[20];
};
struct Setting
{
    byte pad[108];
    int value;
};
struct Globals
{
    byte pad[16];
    float time;
};
extern "C"
{
    extern kbutton_t g_kbutton_14D415048;
    extern kbutton_t g_kbutton_14D4150A8;
    extern kbutton_t g_kbutton_14D415120;
    extern kbutton_t g_kbutton_14D415140;
    extern kbutton_t g_kbutton_14D4150F0;
    extern kbutton_t g_kbutton_14D415078;
    extern kbutton_t g_kbutton_14D4151A8;
    extern kbutton_t g_kbutton_14D4151D0;
    extern kbutton_t g_kbutton_1681A1000;
    extern kbutton_t g_kbutton_1681A0F90;
    extern kbutton_t g_kbutton_168590AC0;
    extern kbutton_t g_kbutton_1681A1258;
    extern kbutton_t g_kbutton_1681A1220;
    extern kbutton_t g_kbutton_14D415198;
    extern kbutton_t g_kbutton_14D4151C0;
    extern kbutton_t g_kbutton_14D4150B8;
    extern kbutton_t g_kbutton_1681A0FC0;
    extern kbutton_t g_kbutton_1681A0FE0;
    extern kbutton_t g_kbutton_168590AA0;
    extern kbutton_t g_kbutton_168590AE8;
    extern kbutton_t g_kbutton_1681A1248;
    extern kbutton_t g_kbutton_1681A1010;
    extern kbutton_t g_kbutton_1681A0FF0;
    extern kbutton_t g_kbutton_1681A0FB0;
    extern kbutton_t g_kbutton_1681A11F0;
    extern kbutton_t g_kbutton_1681A0FA0;
    extern kbutton_t g_kbutton_14D415110;
    extern kbutton_t g_kbutton_1681A0FD0;
    extern kbutton_t g_kbutton_168590B08;
    extern kbutton_t g_kbutton_1681A0F20;
    extern kbutton_t g_kbutton_168590AB0;
    extern Input g_Input_1422D0710;
    extern Setting* g_ToggleDuck_1422CE528;
    extern Setting* g_ToggleZoom_1422C1AF8;
    struct PlayerHandle
    {
        u16 index, serial;
    };
    static_assert(sizeof(PlayerHandle) == sizeof(unsigned), "Packed player handle");
    extern PlayerHandle g_LocalPlayer_141732B04;
    extern Slot g_EntitySlots_141F33F58[];
    extern Globals* g_Globals_14171F448;
    extern float g_LastWalkTime_1681A1268;
    Weapon* GetActiveWeapon_1407D0870(Player*);
    bool Player_CheckMode_140703A00(Player*);
    bool CanUseMovementInput_140865160(Player*);
}

__forceinline Player* LocalPlayer()
{
    unsigned handle;
    std::memcpy(&handle, &g_LocalPlayer_141732B04, sizeof(handle));
    if (handle == ~0u)
        return nullptr;
    const unsigned slotIndex = IndexOps::ThroughCarry(unsigned(g_LocalPlayer_141732B04.index));
    Slot& slot = g_EntitySlots_141F33F58[slotIndex];
    return slot.serial == unsigned(g_LocalPlayer_141732B04.serial) ? slot.player : nullptr;
}

__forceinline bool UsingController()
{
    return g_Input_1422D0710.methods->UsingController(&g_Input_1422D0710);
}

// A reset drops the impulse bit and also releases any disabled button.
template <bool Snapshot>
__forceinline void ReadButton(int& bits, unsigned mask, kbutton_t& key, unsigned disabled, bool reset)
{
    const int current = key.state;
    if ((current & 3) || key.pressed)
        bits |= mask;
    if (mask == 0x80000000u)
    {
        if (reset)
            key.state &= (int(disabled) >> 31) - 3;
    }
    else
    {
        unsigned blocked = IndexOps::ThroughCarry(disabled & mask);
        if (reset)
        {
            unsigned keep = mask == 1 ? ((blocked ^ 1u) - 4u) : (blocked ? -4 : -3);
            key.state = (Snapshot ? current : key.state) & keep;
        }
    }
    key.pressed = false;
}

__forceinline bool SprintInput(Player* player)
{
    if (!CanUseMovementInput_140865160(player))
        return false;
    Command* cmd = player->command ? player->command : &player->fallback;
    float limit = player->sprinting ? 0.8f : 0.94f;
    float y = cmd->side, x = cmd->forward;
    float lengthSquared = x * x + y * y;
    if (lengthSquared < limit * limit || lengthSquared == 0.0f)
        return false;
    return !(x / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared))) < 0.707f);
}

// Build the command mask, then apply controller toggles and automatic sprint.
// @decomp va=0x140705500 symbol=GetButtonBits_140705500 status=cleaned name=CInput::GetButtonBits subsys=client_entities
extern "C" DECOMP_NOINLINE unsigned GetButtonBits_140705500(Input* input, bool reset)
{
    int bits = 0;
    const unsigned disabled = input->disabled;
    ReadButton<true>(bits, 0x8000u, g_kbutton_14D415048, disabled, reset);
    ReadButton<true>(bits, 1u, g_kbutton_14D4150A8, disabled, reset);
    ReadButton<true>(bits, 2u, g_kbutton_14D415120, disabled, reset);
    ReadButton<true>(bits, 0x10000000u, g_kbutton_14D415140, disabled, reset);
    ReadButton<true>(bits, 0x20000000u, g_kbutton_14D4150F0, disabled, reset);
    ReadButton<true>(bits, 0x40000000u, g_kbutton_14D415078, disabled, reset);
    if (input->movementEnabled)
    {
        ReadButton<true>(bits, 8u, g_kbutton_14D4151A8, disabled, reset);
        ReadButton<true>(bits, 0x10u, g_kbutton_14D4151D0, disabled, reset);
    }
    ReadButton<false>(bits, 0x20u, g_kbutton_1681A1000, disabled, reset);
    ReadButton<false>(bits, 0x2000u, g_kbutton_1681A0F90, disabled, reset);
    ReadButton<false>(bits, 0x80000000u, g_kbutton_168590AC0, disabled, reset);
    if (input->movementEnabled)
    {
        ReadButton<false>(bits, 0x80u, g_kbutton_1681A1258, disabled, reset);
        ReadButton<false>(bits, 0x100u, g_kbutton_1681A1220, disabled, reset);
        ReadButton<true>(bits, 0x200u, g_kbutton_14D415198, disabled, reset);
        ReadButton<true>(bits, 0x400u, g_kbutton_14D4151C0, disabled, reset);
    }
    ReadButton<true>(bits, 0x1000u, g_kbutton_14D4150B8, disabled, reset);
    ReadButton<false>(bits, 0x4000u, g_kbutton_1681A0FC0, disabled, reset);
    ReadButton<false>(bits, 0x10000u, g_kbutton_1681A0FE0, disabled, reset);
    ReadButton<false>(bits, 0x20000u, g_kbutton_168590AA0, disabled, reset);
    ReadButton<false>(bits, 0x100000u, g_kbutton_168590AE8, disabled, reset);
    ReadButton<false>(bits, 0x200000u, g_kbutton_1681A1248, disabled, reset);
    ReadButton<false>(bits, 0x400000u, g_kbutton_1681A1010, disabled, reset);
    ReadButton<false>(bits, 0x800000u, g_kbutton_1681A0FF0, disabled, reset);
    ReadButton<false>(bits, 0x1000000u, g_kbutton_1681A0FB0, disabled, reset);
    ReadButton<false>(bits, 0x80000u, g_kbutton_1681A11F0, disabled, reset);
    ReadButton<false>(bits, 0x8000000u, g_kbutton_1681A0FA0, disabled, reset);
    ReadButton<true>(bits, 0x40u, g_kbutton_14D415110, disabled, reset);
    ReadButton<false>(bits, 0x800u, g_kbutton_1681A0FD0, disabled, reset);
    ReadButton<false>(bits, 0x40000u, g_kbutton_168590B08, disabled, reset);
    ReadButton<false>(bits, 4u, g_kbutton_1681A0F20, disabled, reset);
    ReadButton<false>(bits, 0x4000000u, g_kbutton_168590AB0, disabled, reset);

    if (UsingController() && g_ToggleDuck_1422CE528->value && (bits & 0x4000000))
        bits = (bits & ~0x4000000u) | 4;
    if (UsingController() && g_ToggleZoom_1422C1AF8->value && (bits & 0x10000))
        bits = (bits & ~0x10000u) | 0x20000;

    if (Player* player = LocalPlayer())
    {
        Weapon* weapon = GetActiveWeapon_1407D0870(player);
        if (weapon && (UsingController() || player->zoom == 0.0f))
        {
            if (weapon->aimOnAttack && (bits & 1))
                bits |= 0x10000;
            if (weapon->zoomState > 0)
                bits |= 0x10000;
        }
    }
    // Recheck the player handle after the weapon and controller queries.
    if (Player* player = LocalPlayer())
    {
        if (!player->mode)
        {
            if (!Player_CheckMode_140703A00(player))
                goto done;
        }
        else if (player->mode == 2)
            goto done;
        if (!SprintInput(player))
            g_LastWalkTime_1681A1268 = g_Globals_14171F448->time;
        else if (g_Globals_14171F448->time - g_LastWalkTime_1681A1268 >= 0.0f && player->action - 1 > 1 &&
                 !(bits & 0x10001))
            bits |= 0x8000;
    }
done:
    bits &= ~disabled;
    if (reset)
        input->disabled = 0;
    return bits;
}

} // namespace GetButtonBits
