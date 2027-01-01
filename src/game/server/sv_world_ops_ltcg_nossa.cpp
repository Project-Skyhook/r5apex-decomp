// @decomp-flags /d2SSAOptimizer-
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace LagCompensation
{
struct TargetEntity
{
    struct Methods
    {
        void* pad0[0x230 / 8];
        bool (*UseAlternateTime)(TargetEntity*);
        void* pad1[(0x2e8 - 0x238) / 8];
        bool (*IsPlayer)(TargetEntity*);
        void* pad2[(0x540 - 0x2f0) / 8];
        void (*GetPosition)(TargetEntity*, Vector*);
    }* methods;
    u32 handle;
};
struct Entry { TargetEntity* entity; u32 serial; byte pad[36]; };
extern "C" Entry g_List_14241F1A8[];
extern "C" void Begin_140DD6E00(TargetEntity*);
extern "C" void End_140DD7210(TargetEntity*);
extern "C" const Vector* EyePosition_140BF4C00(TargetEntity*, Vector*);
extern "C" u32 g_LagCompTarget_1427BCBAC;
extern "C" Vector g_Zero_167215060;
struct Command { byte pad[8]; float time; };
struct Player : TargetEntity
{
    byte pad0[0x70 - sizeof(TargetEntity)];
    int id;
    byte pad74[0x234 - 0x74];
    u32 flags;
    byte pad1[0x5e3c - 0x238];
    bool paused;
    byte pad2[0x6104 - 0x5e3d];
    bool active;
    byte pad3[0x6280 - 0x6105];
    int state;
    byte pad4[0x6578 - 0x6284];
    Command* command;
};
struct Setting { byte pad[0x6c]; int value; };
struct Globals { byte pad[0x44]; float interval; };
extern "C" Setting *g_Enabled_1427B9698, *g_Ticks_1427B6DB8;
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Player* g_Compensating_1427BCB58;
extern "C" bool Skip_140BF5890(Player*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void ApplyCompensation_140DE50C0(Command*, Player*, int, const Vector*, const Vector*, float, float, float);

// Use the current player command to set both ends of the compensation window.
static DECOMP_NOINLINE void StartLagCompensation_140DE4FE0(void*, Player* player, int flags, const Vector* pos, const Vector* ang, float time, float, float)
{
    g_Compensating_1427BCB58 = nullptr;
    if (!player->active || !g_Enabled_1427B9698->value || (u8(player->flags >> 7) & 1) ||
        player->state || player->paused || Skip_140BF5890(player))
        return;
    Command* cmd = player->command;
    if (!cmd)
    {
        Warning_1408DDB70("CLagCompensationManager::StartLagCompensation with NULL CUserCmd!!!\n");
        return;
    }
    float stamp = g_Ticks_1427B6DB8->value * g_Globals_14D4EC368->interval + cmd->time;
    ApplyCompensation_140DE50C0(cmd, player, flags, pos, ang, time, stamp, stamp);
}

extern "C" __declspec(dllexport) DECOMP_NOINLINE void StartLagCompensationWithWindow(void* manager, Player* player, int flags, const Vector* pos, const Vector* ang, float time, float start, float end)
{
    StartLagCompensation_140DE4FE0(manager, player, flags, pos, ang, time, start, end);
}

// @decomp va=0x140de4fa0 symbol=StartLagCompWrapper_140DE4FA0 status=cleaned name=sub_140de4fa0 subsys=server_and_world
// Records the optional lag-compensation target handle and forwards with zero vectors and floats.
extern "C" DECOMP_NOINLINE void StartLagCompWrapper_140DE4FA0(void* self, Player* player, s32 flags, TargetEntity* target)
{
    g_LagCompTarget_1427BCBAC = target ? target->handle : 0xffffffffu;
    StartLagCompensation_140DE4FE0(self, player, flags, &g_Zero_167215060, &g_Zero_167215060, 0.0f, 0.0f, 0.0f);
}

// @decomp va=0x140fa4890 size=177 symbol=StartLagCompensationForTarget_140FA4890 status=cleaned name=StartLagCompensationForTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StartLagCompensationForTarget_140FA4890(Player* player, TargetEntity* target)
{
    if (!player || !player->methods->IsPlayer(player))
    {
        Warning_1408DDB70("Passed in player is not actually a player\n");
        return;
    }
    if (!player->command)
    {
        Warning_1408DDB70("Player %d is not actually running a command right now", player->id);
        return;
    }
    if (!target)
    {
        Warning_1408DDB70("Passed in target is not an entity\n");
        return;
    }
    g_LagCompTarget_1427BCBAC = target->handle;
    StartLagCompensation_140DE4FE0(nullptr, player, 8, &g_Zero_167215060, &g_Zero_167215060, 0.f, 0.f, 0.f);
}

extern "C" void FlushDelayedEntities_140DE7370();

struct WeaponTargeting
{
    byte pad_0000[0x11f0];
    u32 m_hOwner;
    byte pad_11f4[0x1150];
    float range;
    byte pad_2348[0x28];
    float nearTime;
    float farTime;
    float altNearTime;
    float altFarTime;
};

static_assert(sizeof(Entry) == 48, "Entity list stride");
static_assert(offsetof(WeaponTargeting, nearTime) == 0x2370, "Targeting time offset");
static_assert(offsetof(Player, command) == 0x6578, "Player command offset");

static FORCEINLINE TargetEntity* ServerLookup(u32 handle)
{
    if (handle != ~0u)
    {
        const auto& entry = g_List_14241F1A8[u16(handle)];
        if (entry.serial == (handle >> 16))
            return PointerOps::ThroughCarry(entry.entity);
    }
    return nullptr;
}

// @decomp va=0x140fb8a20 symbol=TargetingTime_140FB8A20 status=cleaned name=TargetingTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float TargetingTime_140FB8A20(void* state, void* targetEntity)
{
    const auto* weapon = static_cast<const WeaponTargeting*>(state);
    auto* target = static_cast<TargetEntity*>(targetEntity);
    // Distance-based targeting requires an equipped weapon with a live owner.
    auto* resolved = ServerLookup(weapon->m_hOwner);
    auto* owner = PointerOps::ThroughCarry(resolved);
    float minVal = weapon->nearTime;
    float maxVal = weapon->farTime;
    if (target->methods->UseAlternateTime(target))
    {
        float nearAlt = weapon->altNearTime;
        float farAlt = weapon->altFarTime;
        if (nearAlt >= 0.0f)
            minVal = nearAlt;
        if (farAlt >= 0.0f)
            maxVal = farAlt;
    }
    float low = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(minVal), _mm_set_ss(maxVal)));
    if (low == maxVal)
        return low;
    alignas(16) Vector a, b;
    owner->methods->GetPosition(owner, &a);

    // Sample the player eye position before compensating the target.
    if (owner->methods->IsPlayer(owner))
    {
        Begin_140DD6E00(owner);
        Vector eye;
        const Vector* pos = EyePosition_140BF4C00(owner, &eye);
        a.x = pos->x;
        a.y = pos->y;
        a.z = pos->z;
        End_140DD7210(owner);
        g_LagCompTarget_1427BCBAC = target->handle;
        StartLagCompensation_140DE4FE0(nullptr, static_cast<Player*>(owner), 9, &g_Zero_167215060, &g_Zero_167215060, 0.0f, 0.0f, 0.0f);
    }
    else
        owner = nullptr;
    target->methods->GetPosition(target, &b);
    if (owner)
        FlushDelayedEntities_140DE7370();
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dx * dx + dy * dy + dz * dz)));
    float zero = 0.0f;
    float range = weapon->range;
    if (zero == range)
        return (dist - range >= 0.0f) ? maxVal : low;
    float t = (dist - zero) / (range - zero);
    float ct = _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()), _mm_set_ss(1.0f)));
    return low + (maxVal - low) * ct;
}
}
