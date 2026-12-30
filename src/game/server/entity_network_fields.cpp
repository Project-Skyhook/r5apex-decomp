// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct ServerGlobals
{
    byte pad[0x10];
    float curtime;
    byte gap[0x78 - 0x14];
    short* flags;
};

extern "C" ServerGlobals* g_server_14D4EC368;

struct Entity;

struct Collision
{
    void* methods;
    Entity* outer;
    byte pad[0x20];
    byte dirty;
};

extern "C" void MarkDirty_140B75390(Collision*);

struct Entity
{
    void** methods;
    u32 handle;
    byte pad[0x58 - 12];
    short edict;
    byte gap[0xc8 - 0x5a];
    u32 m_fEffects;
    byte gapEffects[0xd8 - 0xcc];
    u32 m_networkedFlags;
    byte gapFlags[0x230 - 0xdc];
    u32 flags;
    byte gap2[0x328 - 0x234];
    Collision collision;
    byte gap3[0x598 - 0x328 - sizeof(Collision)];
    int m_teamMemberIndex;
    int m_squadID;
    int m_grade;
    int padEnd;

    FORCEINLINE void MarkChanged()
    {
        short index = edict;
        if (index != -1)
            _InterlockedOr16(g_server_14D4EC368->flags + index + 32, 0x200);
    }
};

struct FloatInputEntity : Entity
{
    byte gap[0xb10 - 0x5a8];
    float inputs[6];
};

struct InputData
{
    byte pad[0x10];
    float value;
    byte gap[0x10];
    int type;
};

static FORCEINLINE void SetValue(Entity* entity, int& field, int value)
{
    if (field != value)
    {
        entity->MarkChanged();
        field = value;
    }
}

static FORCEINLINE void SetFloat(FloatInputEntity* entity, int slot, const InputData& input)
{
    float value = input.type == 1 ? input.value : 0.0f;
    // Compare bit patterns so signed zero changes are replicated.
    u32 prior = *reinterpret_cast<volatile u32*>(&entity->inputs[slot]);
    if (prior != *reinterpret_cast<u32*>(&value))
    {
        entity->MarkChanged();
        entity->inputs[slot] = value;
    }
}
}

// @decomp va=0x140cfc9c0 size=53 symbol=SetTeamMemberIndex_140CFC9C0 status=cleaned subsys=server_and_world
extern "C" void SetTeamMemberIndex_140CFC9C0(Entity* entity, int value)
{
    SetValue(entity, entity->m_teamMemberIndex, value);
}

// @decomp va=0x140cfca00 size=53 symbol=SetSquadID_140CFCA00 status=cleaned subsys=server_and_world
extern "C" void SetSquadID_140CFCA00(Entity* entity, int value)
{
    SetValue(entity, entity->m_squadID, value);
}

// @decomp va=0x140cfca40 size=53 symbol=SetGrade_140CFCA40 status=cleaned subsys=server_and_world
extern "C" void SetGrade_140CFCA40(Entity* entity, int value)
{
    SetValue(entity, entity->m_grade, value);
}

// @decomp va=0x140def650 size=85 symbol=SetEntityFloatInput_140DEF650 status=cleaned subsys=server_and_world
extern "C" void SetEntityFloatInput_140DEF650(FloatInputEntity* entity, const InputData& value)
{
    SetFloat(entity, 0, value);
}

// @decomp va=0x140def6b0 size=85 symbol=SetEntityFloatInput_140DEF6B0 status=cleaned subsys=server_and_world
extern "C" void SetEntityFloatInput_140DEF6B0(FloatInputEntity* entity, const InputData& value)
{
    SetFloat(entity, 1, value);
}

// @decomp va=0x140def710 size=85 symbol=SetEntityFloatInput_140DEF710 status=cleaned subsys=server_and_world
extern "C" void SetEntityFloatInput_140DEF710(FloatInputEntity* entity, const InputData& value)
{
    SetFloat(entity, 2, value);
}

// @decomp va=0x140def770 size=85 symbol=SetEntityFloatInput_140DEF770 status=cleaned subsys=server_and_world
extern "C" void SetEntityFloatInput_140DEF770(FloatInputEntity* entity, const InputData& value)
{
    SetFloat(entity, 3, value);
}

// @decomp va=0x140def7d0 size=85 symbol=SetEntityFloatInput_140DEF7D0 status=cleaned subsys=server_and_world
extern "C" void SetEntityFloatInput_140DEF7D0(FloatInputEntity* entity, const InputData& value)
{
    SetFloat(entity, 4, value);
}

// @decomp va=0x140def830 size=85 symbol=SetEntityFloatInput_140DEF830 status=cleaned subsys=server_and_world
extern "C" void SetEntityFloatInput_140DEF830(FloatInputEntity* entity, const InputData& value)
{
    SetFloat(entity, 5, value);
}

namespace
{
struct World : Entity
{
    byte gap[0xb34 - 0x5a8];
    int index;
    u32 flags;
};

extern "C" World* g_world_14D4ECEF8;

struct ModeEntity : Entity
{
    byte gap[0xb10 - 0x5a8];
    byte defaultMode;
    byte mode;
    byte reserved;
    byte active;

    FORCEINLINE void Enable()
    {
        if (mode != defaultMode)
        {
            MarkChanged();
            mode = defaultMode;
        }
        active = 1;
    }

    FORCEINLINE void Disable()
    {
        if (mode != 3)
        {
            MarkChanged();
            mode = 3;
        }
        active = 0;
    }
};

struct ToggleEntity : Entity
{
    byte gap[0xb1d - 0x5a8];
    byte enabled;
    byte pending;
};

struct WeaponEntity : Entity
{
    byte gap[0x11f8 - 0x5a8];
    float m_nextReadyTime;
};

struct SizedEntity : Entity
{
    byte gap[0xb28 - 0x5a8];
    int mode;
    float value;
    float size;
};

static FORCEINLINE void SetNumericInput(FloatInputEntity* entity, int slot, const InputData& input)
{
    float value = input.type == 1 ? input.value : 0.0f;
    if (entity->inputs[slot] != value)
    {
        entity->MarkChanged();
        entity->inputs[slot] = value;
    }
}
}

// @decomp va=0x140d33100 size=82 symbol=SetNumericInputX_140D33100 status=cleaned subsys=server_and_world
extern "C" void SetNumericInputX_140D33100(FloatInputEntity* entity, const InputData& input)
{
    SetNumericInput(entity, 0, input);
}

// @decomp va=0x140d33160 size=82 symbol=SetNumericInputY_140D33160 status=cleaned subsys=server_and_world
extern "C" void SetNumericInputY_140D33160(FloatInputEntity* entity, const InputData& input)
{
    SetNumericInput(entity, 1, input);
}

// @decomp va=0x140d33db0 size=88 symbol=EnableMode_140D33DB0 status=cleaned subsys=server_and_world
extern "C" void EnableMode_140D33DB0(ModeEntity* entity)
{
    entity->Enable();
}

// @decomp va=0x140d33e10 size=62 symbol=DisableMode_140D33E10 status=cleaned subsys=server_and_world
extern "C" void DisableMode_140D33E10(ModeEntity* entity)
{
    entity->Disable();
}

// @decomp va=0x140d33e50 size=153 symbol=ToggleMode_140D33E50 status=cleaned subsys=server_and_world
extern "C" void ToggleMode_140D33E50(ModeEntity* entity)
{
    if (entity->active)
    {
        _ReadWriteBarrier();
        entity->Disable();
    }
    else
        entity->Enable();
}

// @decomp va=0x140c61a10 size=73 symbol=SetWorldFlag_140C61A10 status=cleaned subsys=server_and_world
extern "C" void SetWorldFlag_140C61A10(u32 bit)
{
    World* world = g_world_14D4ECEF8;
    u32 flags = world->flags | (1u << bit);
    if (world->flags != flags)
    {
        world->MarkChanged();
        world->flags = flags;
    }
}

// @decomp va=0x140c61a60 size=63 symbol=SetWorldFlags_140C61A60 status=cleaned subsys=server_and_world
extern "C" void SetWorldFlags_140C61A60(u32 flags)
{
    World* world = g_world_14D4ECEF8;
    if (world->flags != flags)
    {
        world->MarkChanged();
        world->flags = flags;
    }
}

// @decomp va=0x140e488c0 size=67 symbol=SetWorldIndex_140E488C0 status=cleaned subsys=server_and_world
extern "C" void SetWorldIndex_140E488C0(int index)
{
    World* world = g_world_14D4ECEF8;
    SetValue(world, world->index, index + 1);
}

// @decomp va=0x140d894f0 size=42 symbol=NotifyComponentChanged_140D894F0 status=cleaned subsys=server_and_world
extern "C" void NotifyComponentChanged_140D894F0(byte* component)
{
    reinterpret_cast<Entity*>(component - 0x78f0)->MarkChanged();
}

// @decomp va=0x140de9b30 size=66 symbol=ClearEnabled_140DE9B30 status=cleaned subsys=server_and_world
extern "C" void ClearEnabled_140DE9B30(ToggleEntity* entity)
{
    byte enabled = entity->enabled;
    entity->pending = 0;
    auto* updated = reinterpret_cast<ToggleEntity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)entity)));
    if (enabled)
    {
        entity->MarkChanged();
        updated->enabled = 0;
    }
}

// @decomp va=0x14101bd50 size=66 symbol=SetNextReadyTime_14101BD50 status=cleaned subsys=weapons_and_combat
extern "C" void SetNextReadyTime_14101BD50(WeaponEntity* weapon, float time)
{
    if (weapon->m_nextReadyTime != time)
    {
        weapon->MarkChanged();
        weapon->m_nextReadyTime = time;
    }
}

// @decomp va=0x140c324a0 size=116 symbol=SetEntityModeValue_140C324A0 status=cleaned subsys=server_and_world
extern "C" void SetEntityModeValue_140C324A0(SizedEntity* entity, int mode, float value)
{
    SetValue(entity, entity->mode, mode);
    if (entity->value != value)
    {
        entity->MarkChanged();
        entity->value = value;
    }
}

// @decomp va=0x140c32520 size=110 symbol=SetEntitySize_140C32520 status=cleaned subsys=server_and_world
extern "C" void SetEntitySize_140C32520(SizedEntity* entity, float size)
{
    if (size != entity->size)
    {
        entity->MarkChanged();
        entity->size = size;
        Collision* col = &entity->collision;
        Entity* outer = col->outer;
        short index = outer->edict;
        if ((index != -1 && (_ReadWriteBarrier(), index != 0)) || (u8(outer->flags >> 9) & 1))
        {
            col->dirty = 1;
            MarkDirty_140B75390(col);
        }
    }
}

namespace
{
struct Animating : Entity
{
    byte pad[0xb48 - 0x5a8];
    u32 m_nRagdollImpactFXTableId;
    byte gap[0xdbc - 0xb4c];
    u32 m_animNetworkFlags;
};

struct Player : Entity
{
    byte pad[0x62a4 - 0x5a8];
    float m_observerModeStaticFOVOverride;
    byte gapFOV[0x62ec - 0x62a8];
    Vector m_vecSmoothedVelocity;
    byte gapVelocity[0x6368 - 0x62f8];
    float m_nextTitanRespawnAvailable;
    byte gap[0x6674 - 0x636c];
    float m_wallrunFrictionScale;
    float m_groundFrictionScale;
    byte gapFriction[0x6910 - 0x667c];
    bool m_highSpeedViewmodelAnims;
    byte gapAnims[0x78ec - 0x6911];
    float m_minimapTargetZoomScale;
    float m_minimapTargetLerpTime;
};

extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void RefreshEntity_140D649B0(Entity*);

template<class T>
static FORCEINLINE void UpdateField(Entity* entity, T& field, T value)
{
    if (field != value)
    {
        entity->MarkChanged();
        field = value;
    }
}
}

// @decomp va=0x140cc5890 size=148 symbol=SetRagdollImpactFXTable_140CC5890 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRagdollImpactFXTable_140CC5890(Animating* entity, u32 tableIndex)
{
    if (tableIndex <= 255)
    {
        UpdateField(entity, entity->m_nRagdollImpactFXTableId, tableIndex);
        UpdateField(entity, entity->m_animNetworkFlags, entity->m_animNetworkFlags | 0x40u);
    }
    else
    {
        DevWarning_8ddb70("tableIndex must be in the interval [%d, %d)", 0, 256);
    }
}

// @decomp va=0x140d03440 size=107 symbol=ClearNoDraw_140D03440 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearNoDraw_140D03440(Entity* entity)
{
    if (entity->m_fEffects & 0x20u)
        UpdateField(entity, entity->m_fEffects, entity->m_fEffects & ~0x20u);
    _InterlockedAnd16(g_server_14D4EC368->flags + entity->edict + 32, ~0x40);
    RefreshEntity_140D649B0(entity);
}

// @decomp va=0x140dc5ad0 size=100 symbol=SetNextTitanRespawnAvailable_140DC5AD0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNextTitanRespawnAvailable_140DC5AD0(Player* player, float time)
{
    float value = time;
    if ((*reinterpret_cast<u32*>(&value) & 0x7f800000) == 0x7f800000)
    {
        DevWarning_8ddb70("SetNextTitanRespawnAvailable called with an infinite value.\n");
        return;
    }
    UpdateField(player, player->m_nextTitanRespawnAvailable, time);
}

// @decomp va=0x140ddd0f0 size=129 symbol=SetMinimapTargetZoom_140DDD0F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMinimapTargetZoom_140DDD0F0(Player* player, float scale, float duration)
{
    UpdateField(player, player->m_minimapTargetZoomScale, scale);
    UpdateField(player, player->m_minimapTargetLerpTime, duration + g_server_14D4EC368->curtime);
}

// @decomp va=0x140d74570 size=55 symbol=ClearEntityModeFlag_140D74570 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearEntityModeFlag_140D74570(Entity* entity)
{
    auto& flag = *(reinterpret_cast<byte*>(entity) + 0xb21);
    UpdateField(entity, flag, byte(0));
}

// @decomp va=0x140d88f30 size=25 symbol=GetSmoothedVelocity_140D88F30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* GetSmoothedVelocity_140D88F30(Player* player, Vector* result)
{
    Vector velocity = player->m_vecSmoothedVelocity;
    *result = velocity;
    return result;
}

// @decomp va=0x140d88f50 size=53 symbol=SetHighSpeedViewmodelAnims_140D88F50 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetHighSpeedViewmodelAnims_140D88F50(Player* player, bool value)
{
    UpdateField(player, player->m_highSpeedViewmodelAnims, value);
}

// @decomp va=0x140d891d0 size=66 symbol=SetGroundFrictionScale_140D891D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetGroundFrictionScale_140D891D0(Player* player, float value)
{
    UpdateField(player, player->m_groundFrictionScale, value);
}

// @decomp va=0x140d89220 size=66 symbol=SetWallrunFrictionScale_140D89220 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetWallrunFrictionScale_140D89220(Player* player, float value)
{
    UpdateField(player, player->m_wallrunFrictionScale, value);
}

// @decomp va=0x140d89190 size=49 symbol=AccessPlayAnimationNext_140D89190 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int* AccessPlayAnimationNext_140D89190(int* entries, int slot)
{
    auto* player = reinterpret_cast<Player*>(reinterpret_cast<byte*>(entries) - 0x691c);
    player->MarkChanged();
    return &entries[slot];
}

namespace
{
struct EntitySlot
{
    Entity* entity;
    u32 serial;
    byte pad[0x24];
};
extern "C" EntitySlot g_entries_14241F1A8[];

static FORCEINLINE Entity* Lookup(u32 handle)
{
    u32 copy;
    _addcarry_u32(0, handle, 0, &copy);
    if (handle == ~0u)
        return nullptr;
    EntitySlot& entry = g_entries_14241F1A8[u16(copy)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x140dcfb30 size=71 symbol=SendMoveParent_140DCFB30 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* SendMoveParent_140DCFB30(void*, byte* entity, void*, int* out)
{
    Entity* parent = Lookup(*reinterpret_cast<u32*>(entity + 0x310));
    *out = parent != nullptr;
    return parent;
}

// @decomp va=0x140e05e90 size=75 symbol=SendEntityHandle_140E05E90 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendEntityHandle_140E05E90(void*, void*, const u32* handle, u32* out)
{
    if (handle)
    {
        u32 value = *handle;
        if (value != ~0u)
        {
            u32 serial;
            _addcarry_u32(0, value >> 16, 0, &serial);
            EntitySlot& entry = g_entries_14241F1A8[u16(value)];
            if (entry.serial == serial && entry.entity)
            {
                *out = u16(*handle) | ((serial & 0x3ff) << 14);
                return;
            }
        }
    }
    *out = 0xffffff;
}

// @decomp va=0x140e06000 size=21 symbol=SendOptionalString_140E06000 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendOptionalString_140E06000(void*, void*, const char* const* value, const char** out)
{
    *out = *value ? *value : "";
}

// @decomp va=0x140f85490 size=51 symbol=IsHandleNull_140F85490 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsHandleNull_140F85490(void*, const u32** handle)
{
    if (Lookup(**handle))
        return false;
    return true;
}

namespace
{
struct UsableEntity : Entity
{
    byte gapPrompt[0x634 - sizeof(Entity)];
    float m_usePromptSize;
};
}

// @decomp va=0x140d087b0 size=66 symbol=SetUsePromptSize_140D087B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetUsePromptSize_140D087B0(UsableEntity* self, float size)
{
    if (self->m_usePromptSize != size)
    {
        self->MarkChanged();
        self->m_usePromptSize = size;
    }
}

// @decomp va=0x140ce0690 size=21 symbol=SendProxy_NetworkFlag15_140CE0690 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void* SendProxy_NetworkFlag15_140CE0690(void*, const Entity* self, void* data)
{
    return byte(self->m_networkedFlags >> 15) & 1 ? data : nullptr;
}

extern "C" void AddCollisionBits_140D07730(Entity*, int);
extern "C" void ClearCollisionBits_140D07950(Entity*, unsigned);

// @decomp va=0x140d07d80 size=24 symbol=AddUsableValue_140D07D80 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddUsableValue_140D07D80(Entity* self, unsigned bits)
{
    if (bits <= 0x200000)
        AddCollisionBits_140D07730(self, bits);
    else
        DevWarning_8ddb70("SetUsableValue argument %d invalid\n", bits);
}

// @decomp va=0x140d07da0 size=24 symbol=ClearUsableValue_140D07DA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearUsableValue_140D07DA0(Entity* self, unsigned bits)
{
    if (bits <= 0x200000)
        ClearCollisionBits_140D07950(self, bits);
    else
        DevWarning_8ddb70("SetUsableValue argument %d invalid\n", bits);
}

// @decomp va=0x140e460d0 size=144 symbol=SetEntityNetworkFlag_140E460D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityNetworkFlag_140E460D0(Entity* self, bool enable, u32 mask)
{
    if (!self)
    {
        DevWarning_8ddb70("Bad entity parameter");
        return;
    }
    if (enable)
    {
        u32 flags = self->m_networkedFlags | mask;
        if (self->m_networkedFlags != flags)
        {
            self->MarkChanged();
            self->m_networkedFlags = flags;
        }
    }
    else
    {
        u32 flags = self->m_networkedFlags & ~mask;
        if (self->m_networkedFlags != flags)
        {
            self->MarkChanged();
            self->m_networkedFlags = flags;
        }
    }
}

// @decomp va=0x140e46160 size=11 symbol=SetEntityNetworkFlag1_140E46160 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityNetworkFlag1_140E46160(Entity* self, bool enable)
{
    SetEntityNetworkFlag_140E460D0(self, enable, 1);
}

// @decomp va=0x140e46170 size=11 symbol=SetEntityNetworkFlag2_140E46170 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityNetworkFlag2_140E46170(Entity* self, bool enable)
{
    SetEntityNetworkFlag_140E460D0(self, enable, 2);
}

// @decomp va=0x140e46180 size=11 symbol=SetEntityNetworkFlag8_140E46180 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityNetworkFlag8_140E46180(Entity* self, bool enable)
{
    SetEntityNetworkFlag_140E460D0(self, enable, 8);
}

// @decomp va=0x140e46190 size=11 symbol=SetEntityNetworkFlag32_140E46190 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityNetworkFlag32_140E46190(Entity* self, bool enable)
{
    SetEntityNetworkFlag_140E460D0(self, enable, 32);
}
