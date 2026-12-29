// @decomp-flags /fp:precise /d2SSAOptimizer-
// Server networked property setters for camo, usable bounds, rope parameters, and team counts.
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerNetworkProperties
{
struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368
static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

}
using namespace ServerNetworkProperties;
extern "C" void ReportRange_1408DDB70(const char*, ...);
struct CamoTable { u8 pad[16]; int count; };
extern "C" CamoTable* g_camos; // 0x14d4ee8a8

// @decomp va=0x140ccb730 symbol=SetCamo_140CCB730 status=cleaned name=SetCamo subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetCamo_140CCB730(u8* entity, int value)
{
    if (value >= -1 && value < g_camos->count)
    {
        int& field = *reinterpret_cast<int*>(entity + 0xb38);
        const int updated = value;
        if (field != updated)
        {
            NetworkStateChanged(entity);
            field = updated;
        }
    }
    else
        return ReportRange_1408DDB70("Tried to set camo out of valid range\n");
}

// @decomp va=0x140d085c0 symbol=SetUsableDistance_140D085C0 status=cleaned name=SetUsableDistance subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetUsableDistance_140D085C0(u8* entity, float value)
{
    if (value < 0.0f)
        return ReportRange_1408DDB70("Can't have a negative usable distance of %f\n", value);

    float& field = *reinterpret_cast<float*>(entity + 0x62c);
    const float updated = value;
    if (field != updated)
    {
        NetworkStateChanged(entity);
        field = updated;
    }
}

// @decomp va=0x140d08620 symbol=SetUsableFOV_140D08620 status=cleaned name=SetUsableFOV subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetUsableFOV_140D08620(u8* entity, float value)
{
    if (value < -1.0f || value > 1.0f)
        return ReportRange_1408DDB70("Fov not in the range -1 to 1. Has value %f\n", value);

    float& field = *reinterpret_cast<float*>(entity + 0x630);
    const float updated = value;
    if (field != updated)
    {
        NetworkStateChanged(entity);
        field = updated;
    }
}

// @decomp va=0x140e03a00 symbol=SetRopeStackCount_140E03A00 status=cleaned name=SetRopeStackCount subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRopeStackCount_140E03A00(u8* entity, int value)
{
    if (static_cast<unsigned>(value) >= 24)
        return ReportRange_1408DDB70("Rope_SetSubdivisionStackCount: invalid value %d. Stack count must be in range of [%d, %d].", value, 0, 12);

    int& field = *reinterpret_cast<int*>(entity + 0xb44);
    const int updated = value;
    if (field != updated)
    {
        NetworkStateChanged(entity);
        field = updated;
    }
}

// @decomp va=0x140e03ac0 symbol=SetRopeDirectionStrength_140E03AC0 status=cleaned name=SetRopeDirectionStrength subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRopeDirectionStrength_140E03AC0(u8* entity, float value)
{
    if (value < 0.0f || value > 1.0f)
        return ReportRange_1408DDB70("Rope_SetDirectionConstraintStrength: invalid value %f. Strength must be in range of [0, 1].", value);

    float& field = *reinterpret_cast<float*>(entity + 0xb64);
    const float updated = value;
    if (field != updated)
    {
        NetworkStateChanged(entity);
        field = updated;
    }
}

// @decomp va=0x140e04910 symbol=SetRopeTension_140E04910 status=cleaned name=SetRopeTension subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRopeTension_140E04910(u8* entity, float value)
{
    if (value < 0.0f || value > 1.0f)
        return ReportRange_1408DDB70("Rope_SetTension: invalid value %f. Tension must be in range of [0, 1].", value);

    u32& field = *reinterpret_cast<u32*>(entity + 0xb54);
    const u32 updated = static_cast<u32>(value * 6.0f);
    if (field != updated)
    {
        NetworkStateChanged(entity);
        field = updated;
    }
}

// @decomp va=0x140e04980 symbol=SetRopePhysicsDampening_140E04980 status=cleaned name=SetRopePhysicsDampening subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRopePhysicsDampening_140E04980(u8* entity, float value)
{
    if (value < 0.0f || value > 1.0f)
        return ReportRange_1408DDB70("Rope_SetPhysicsDampening: invalid value %f. Dampening must be in range of [0, 1].", value);

    float& field = *reinterpret_cast<float*>(entity + 0xb58);
    const float updated = value;
    if (field != updated)
    {
        NetworkStateChanged(entity);
        field = updated;
    }
}

// @decomp va=0x140e05c80 symbol=SetRopeInputFloat_140E05C80 status=cleaned name=SetRopeInputFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetRopeInputFloat_140E05C80(u8* entity, const u8* input)
{
    float value = *reinterpret_cast<const int*>(input + 0x24) == 1
        ? *reinterpret_cast<const float*>(input + 0x10) : 0.0f;
    float& field = *reinterpret_cast<float*>(entity + 0xb6c);
    if (field != value)
    {
        NetworkStateChanged(entity);
        field = value;
    }
}

// @decomp va=0x140e0de30 symbol=SetTeamCount_140E0DE30 status=cleaned name=SetTeamCount_140E0DE30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTeamCount_140E0DE30(u8* entity, int team, int value)
{
    if (team == 2)
    {
        int& field = *reinterpret_cast<int*>(entity + 0xb20);
        if (field != value)
        {
            NetworkStateChanged(entity);
            field = value;
        }
    }
    else if (team == 3)
    {
        int& field = *reinterpret_cast<int*>(entity + 0xb1c);
        if (field != value)
        {
            NetworkStateChanged(entity);
            field = value;
        }
    }
    else
        ReportRange_1408DDB70("Cannot set count for team %d.", team);
}

// @decomp va=0x140e0dec0 symbol=SetTeamCount_140E0DEC0 status=cleaned name=SetTeamCount_140E0DEC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTeamCount_140E0DEC0(u8* entity, int team, int value)
{
    if (team == 2)
    {
        int& field = *reinterpret_cast<int*>(entity + 0xb28);
        if (field != value)
        {
            NetworkStateChanged(entity);
            field = value;
        }
    }
    else if (team == 3)
    {
        int& field = *reinterpret_cast<int*>(entity + 0xb24);
        if (field != value)
        {
            NetworkStateChanged(entity);
            field = value;
        }
    }
    else
        ReportRange_1408DDB70("Cannot set count for team %d.", team);
}

// @decomp va=0x140e0df50 symbol=SetTeamCount_140E0DF50 status=cleaned name=SetTeamCount_140E0DF50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetTeamCount_140E0DF50(u8* entity, int team, int value)
{
    if (team == 2)
    {
        int& field = *reinterpret_cast<int*>(entity + 0xb30);
        if (field != value)
        {
            NetworkStateChanged(entity);
            field = value;
        }
    }
    else if (team == 3)
    {
        int& field = *reinterpret_cast<int*>(entity + 0xb2c);
        if (field != value)
        {
            NetworkStateChanged(entity);
            field = value;
        }
    }
    else
        ReportRange_1408DDB70("Cannot set count for team %d.", team);
}
