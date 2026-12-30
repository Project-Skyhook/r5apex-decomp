// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct PatrolState
{
    byte pad[0x66a9];
    bool m_bPatrolling;
    bool m_bPatrolBreakable;
    byte gap[0x66d1 - 0x66ab];
    bool m_bChooseFarthestPoint;
};

struct CombatCharacter
{
    void** methods;
    byte pad[0xcf7 - 8];
    bool m_continueAnimatingAfterRagdoll;
    byte gap[0x1680 - 0xcf8];
    int m_healthPerSegment;
    byte gap2[4];
    byte m_inventory[80];
    byte gap3[0x171c - 0x16d8];
    float m_cloakReactEndTime;
};

struct Entity
{
    void** methods;
    byte pad[0xc0 - 8];
    bool m_wantsDamageCallbacks;
    bool m_wantsDeathCallbacks;
    byte gap[0x230 - 0xc2];
    u32 flags;
    byte gap3[0x3b8 - 0x234];
    void*** component;
    byte gap4[0x5e0 - 0x3c0];
    u32 overlays;
    byte gap5[0xb1e - 0x5e4];
    byte pending;
    byte gap6[3];
    byte active;
};

struct Soundscape
{
    byte pad[0xb95];
    bool m_bDisabled;
};

struct TeamSpawnPoint
{
    byte pad[0xb40];
    int m_iDisabled;
};

struct ReferenceOwner
{
    byte pad[0xc8];
    void* reference;
};
}

// @decomp va=0x140cb0480 size=8 symbol=AllowPatrolBreak_140CB0480 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void AllowPatrolBreak_140CB0480(PatrolState* npc)
{
    npc->m_bPatrolBreakable = true;
}

// @decomp va=0x140cb0490 size=8 symbol=PreventPatrolBreak_140CB0490 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void PreventPatrolBreak_140CB0490(PatrolState* npc)
{
    npc->m_bPatrolBreakable = false;
}

// @decomp va=0x140cb04a0 size=8 symbol=StartPatrol_140CB04A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void StartPatrol_140CB04A0(PatrolState* npc)
{
    npc->m_bPatrolling = true;
}

// @decomp va=0x140cb04b0 size=8 symbol=StopPatrol_140CB04B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void StopPatrol_140CB04B0(PatrolState* npc)
{
    npc->m_bPatrolling = false;
}

// @decomp va=0x140cb2280 size=8 symbol=ChooseFarthestPoint_140CB2280 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ChooseFarthestPoint_140CB2280(PatrolState* npc)
{
    npc->m_bChooseFarthestPoint = true;
}

// @decomp va=0x140cb2290 size=8 symbol=ClearFarthestPoint_140CB2290 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearFarthestPoint_140CB2290(PatrolState* npc)
{
    npc->m_bChooseFarthestPoint = false;
}

// @decomp va=0x140cb04c0 size=10 symbol=StartBreakablePatrol_140CB04C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void StartBreakablePatrol_140CB04C0(PatrolState* npc)
{
    npc->m_bPatrolling = true;
    npc->m_bPatrolBreakable = true;
}

// @decomp va=0x140cc5930 size=7 symbol=SetContinueAnimatingAfterRagdoll_140CC5930 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetContinueAnimatingAfterRagdoll_140CC5930(CombatCharacter* actor, bool value)
{
    actor->m_continueAnimatingAfterRagdoll = value;
}

// @decomp va=0x140cd7c70 size=7 symbol=SetHealthPerSegment_140CD7C70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetHealthPerSegment_140CD7C70(CombatCharacter* actor, int value)
{
    actor->m_healthPerSegment = value;
}

// @decomp va=0x140c964f0 size=9 symbol=SetCloakReactEndTime_140C964F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetCloakReactEndTime_140C964F0(CombatCharacter* actor, float value)
{
    actor->m_cloakReactEndTime = value;
}

// @decomp va=0x140c964d0 size=20 symbol=ApplyInventory_140C964D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyInventory_140C964D0(CombatCharacter* actor, void* data)
{
    using ApplyFn = void (*)(CombatCharacter*, void*, void*);
    reinterpret_cast<ApplyFn>(actor->methods[0x9f8 / 8])(actor, actor->m_inventory, data);
}

// @decomp va=0x140cfbb50 size=11 symbol=ClearEntityFlag29_140CFBB50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearEntityFlag29_140CFBB50(Entity* entity)
{
    entity->flags &= ~0x20000000u;
}

// @decomp va=0x140cfbb60 size=11 symbol=SetEntityFlag29_140CFBB60 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityFlag29_140CFBB60(Entity* entity)
{
    entity->flags |= 0x20000000u;
}

// @decomp va=0x140d69de0 size=8 symbol=Activate_140D69DE0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Activate_140D69DE0(Entity* entity)
{
    entity->active = 1;
}

// @decomp va=0x140d69df0 size=8 symbol=Deactivate_140D69DF0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void Deactivate_140D69DF0(Entity* entity)
{
    entity->active = 0;
}

// @decomp va=0x140d78220 size=8 symbol=ShowDebugOverlays_140D78220 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ShowDebugOverlays_140D78220(Entity* entity)
{
    entity->overlays |= 0x28u;
}

// @decomp va=0x140de9b20 size=8 symbol=SetPending_140DE9B20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPending_140DE9B20(Entity* entity)
{
    entity->pending = 1;
}

// @decomp va=0x140e161e0 size=11 symbol=EnableSpawnPoint_140E161E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnableSpawnPoint_140E161E0(TeamSpawnPoint* entity)
{
    entity->m_iDisabled = 0;
}

// @decomp va=0x140e161f0 size=11 symbol=DisableSpawnPoint_140E161F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisableSpawnPoint_140E161F0(TeamSpawnPoint* entity)
{
    entity->m_iDisabled = 1;
}

// @decomp va=0x140e216e0 size=12 symbol=ClearReference_140E216E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearReference_140E216E0(ReferenceOwner* entity)
{
    entity->reference = nullptr;
}

// @decomp va=0x140e07f20 size=17 symbol=ToggleSoundscape_140E07F20 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ToggleSoundscape_140E07F20(Soundscape* entity)
{
    entity->m_bDisabled = !entity->m_bDisabled;
}

// @decomp va=0x140c96170 size=7 symbol=SetWantsDamageCallbacks_140C96170 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetWantsDamageCallbacks_140C96170(Entity* entity, bool value)
{
    entity->m_wantsDamageCallbacks = value;
}

// @decomp va=0x140c96180 size=7 symbol=SetWantsDeathCallbacks_140C96180 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetWantsDeathCallbacks_140C96180(Entity* entity, bool value)
{
    entity->m_wantsDeathCallbacks = value;
}

// @decomp va=0x140e07ee0 size=17 symbol=EnableSoundscape_140E07EE0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnableSoundscape_140E07EE0(Soundscape* entity)
{
    if (entity->m_bDisabled)
        entity->m_bDisabled = false;
}

// @decomp va=0x140e07f00 size=17 symbol=DisableSoundscape_140E07F00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisableSoundscape_140E07F00(Soundscape* entity)
{
    if (!entity->m_bDisabled)
        entity->m_bDisabled = true;
}

// @decomp va=0x140d8b9b0 size=17 symbol=DispatchComponent_140D8B9B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchComponent_140D8B9B0(Entity* entity)
{
    void*** component = entity->component;
    using DispatchFn = void (*)(void*);
    reinterpret_cast<DispatchFn>((*component)[0xb8 / 8])(component);
}

// @decomp va=0x140d8b9d0 size=17 symbol=DispatchComponent_140D8B9D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchComponent_140D8B9D0(Entity* entity)
{
    void*** component = entity->component;
    using DispatchFn = void (*)(void*);
    reinterpret_cast<DispatchFn>((*component)[0xc0 / 8])(component);
}

// @decomp va=0x140c961c0 size=17 symbol=DispatchOwner_140C961C0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchOwner_140C961C0(byte* component)
{
    auto* entity = reinterpret_cast<Entity*>(component - 0x430);
    using DispatchFn = void (*)(Entity*);
    reinterpret_cast<DispatchFn>(entity->methods[0x758 / 8])(entity);
}

// @decomp va=0x140c965e0 size=11 symbol=ComparePriority_140C965E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ComparePriority_140C965E0(const float* left, const float* right)
{
    return *left > *right;
}
