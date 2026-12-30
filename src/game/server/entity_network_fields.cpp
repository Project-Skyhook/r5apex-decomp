// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    byte pad[0x78];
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
    byte pad[0x58];
    short edict;
    byte gap[0x230 - 0x5a];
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
