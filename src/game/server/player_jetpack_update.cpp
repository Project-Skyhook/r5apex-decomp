// @decomp-ltcg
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

struct Vector { float x, y, z; };
struct Entry { void* entity; u32 serial; byte gap[36]; };
struct Globals { byte pad[16]; float time; byte gap[100]; byte* entities; };
struct MoveData
{
    struct Methods { void (*Changed)(MoveData*, float*); };
    Methods* methods;
    byte gap[44];
    float lastJump;
};
struct Player
{
    byte pad[88];
    short index;
    byte gap[964 - 90];
    u32 ground;
    byte gap2[23184 - 968];
    MoveData movement;
    byte gap3[24328 - 23184 - sizeof(MoveData)];
    const byte* settings;
    byte gap4[24796 - 24336];
    u32 buttons, pressed;
    byte gap5[25104 - 24804];
    float start, lastGround;
    byte gap6[26965 - 25112];
    bool active;
    byte gap7;
    bool used;
    float elapsed;
    bool jumped, pending;
    byte gap8[6];
    float duration;
};
static_assert(offsetof(Player, duration)==26980, "duration");
extern "C"
{
    extern Globals* g_Globals_14D4EC368;
    extern Entry g_entInfoList_14241F1A8[];
    extern u32 g_Consume_142386160;
    extern u32 g_Jumps_142386310;
    extern u32 g_Manual_142385C80;
    extern u32 g_Limit_1423862F8;
    extern u32 g_Stop_142385790;
    extern void* g_Callback_141725F38;
    bool CanUseJetpack_140BEC190(Player*, const Vector*);
    bool CheckJump_140BE99C0(Player*);
    void UpdatePlayerAttachments_140DD8480(Player*, int, int);
    void* ScriptInstance_140B5EB70(void*);
}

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

static FORCEINLINE bool Grounded(u32 handle)
{
    if (handle == 0xffffffffu)
        return false;
    Entry& slot = g_entInfoList_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) && slot.entity;
}

template<typename T> static FORCEINLINE void Set(Player* player, T& field, T value)
{
    if (field != value)
    {
        short n = player->index;
        if (n != -1)
            _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->entities + 64) + n, 0x200);
        field = value;
    }
}
}

// @decomp va=0x140be9e30 symbol=UpdateJetpack_140BE9E30 status=cleaned name=UpdateJetpack subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateJetpack_140BE9E30(Player* player, void*, Vector* velocity)
{
    union { const byte* settings; u64 addressBits; };
    settings = player->settings;
    if (!CanUseJetpack_140BEC190(player, velocity))
        return;

    bool finalJump = (player->active && player->used && settings[g_Consume_142386160]) ||
                     *reinterpret_cast<const int*>(settings + g_Jumps_142386310) <= 1;
    if (!settings[g_Manual_142385C80])
    {
        if (!player->active)
        {
            if ((!Grounded(player->ground) && g_Globals_14D4EC368->time - player->lastGround > 0.1f && *reinterpret_cast<const int*>(settings + g_Jumps_142386310) <= 0) ||
                ((player->buttons & 2) && *reinterpret_cast<const int*>(settings + g_Jumps_142386310) <= 1) ||
                ((player->pressed & 2) && *reinterpret_cast<const int*>(settings + g_Jumps_142386310) > 1) || CheckJump_140BE99C0(player))
                goto jump;
        }
        if (player->active && (player->buttons & 2) &&
            (*reinterpret_cast<const float*>(settings + g_Limit_1423862F8) > player->elapsed || finalJump))
            goto jump;
    }
    if (!settings[g_Manual_142385C80] || player->active || !player->pending)
        return;

jump:
    Notify(player, g_Callback_141725F38);
    UpdatePlayerAttachments_140DD8480(player, 7, 0);
    if (player->active)
    {
        if (settings[g_Consume_142386160])
            Set(player, player->used, true);
        Set(player, player->active, false);
    }
    Set(player, player->jumped, true);
    const float& time = g_Globals_14D4EC368->time;
    if (player->movement.lastJump != time)
    {
        player->movement.methods->Changed(&player->movement, &player->movement.lastJump);
        player->movement.lastJump = time;
    }
    Set(player, player->duration, 0.f);
    Set(player, player->active, false);
    if (settings[g_Stop_142385790])
        velocity->z = 0.f;
    Set(player, player->start, -1.f);
}
