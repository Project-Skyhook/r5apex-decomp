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

struct Entity
{
    byte pad[0x58];
    short edict;
    byte gap[0x598 - 0x5a];
    int m_teamMemberIndex;
    int m_squadID;
    int m_grade;

    FORCEINLINE void MarkChanged()
    {
        short index = edict;
        if (index != -1)
            _InterlockedOr16(g_server_14D4EC368->flags + index + 32, 0x200);
    }
};

struct FloatInputEntity : Entity
{
    byte gap[0xb10 - 0x5a4];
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
