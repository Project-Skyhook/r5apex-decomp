#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace EntityAccessors
{
struct Entity
{
    struct Methods
    {
        void* reserved[0xd8 / 8];
        void (*SetKey)(Entity*, const char*, const char*);
    }* methods;
    byte base[0x58 - 8];
    short index;
    byte state[0x344 - 0x5a];
    Vector position;
    byte transform[0x430 - 0x350];
    float value430;
    byte data[0xb18 - 0x434];
    float valueB18;
    byte params[0xcf4 - 0xb1c];
    bool flagCF4;
};

struct Globals
{
    byte base[0x78];
    struct DirtyTable
    {
        byte base[0x40];
        short flags[0x8000];
    }* dirty;
};

struct Service
{
    struct Methods
    {
        void* reserved[0x80 / 8];
        void (*SetEnabled)(Service*, int);
    }* methods;
};

extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Service* g_Service_14234A768;
extern "C" byte g_State_14236CEE8;
extern "C" const int g_InvalidHandle_141725118;
extern "C" const byte g_CollisionData_141725900[];
extern "C" Vector* CBaseAnimating_GetAttachmentAxis(void*, int, int);
extern "C" bool Hostile_140BB6920(u32, u32);
extern "C" bool IsFriendlyTeam_Impl(u32, u32);

// @decomp va=0x140b388d0 symbol=GetEntityValue430_140B388D0 status=cleaned name=GetEntityValue430 subsys=particles
extern "C" DECOMP_NOINLINE float GetEntityValue430_140B388D0(const Entity* self)
{
    return self->value430;
}

// @decomp va=0x140b388e0 symbol=InvalidHandle_140B388E0 status=cleaned name=InvalidHandle subsys=particles
extern "C" DECOMP_NOINLINE int InvalidHandle_140B388E0()
{
    return g_InvalidHandle_141725118;
}

// @decomp va=0x140b389b0 symbol=GetEntityFlagCF4_140B389B0 status=cleaned name=GetEntityFlagCF4 subsys=particles
extern "C" DECOMP_NOINLINE bool GetEntityFlagCF4_140B389B0(const Entity* self)
{
    return self->flagCF4;
}

// @decomp va=0x140b48710 symbol=Method_140B48710 status=cleaned name=GetAttachmentForward subsys=particles
extern "C" DECOMP_NOINLINE Vector* Method_140B48710(Entity* self, int attachment)
{
    return CBaseAnimating_GetAttachmentAxis(self, attachment, 0);
}

// @decomp va=0x140b5bf50 symbol=Method_140B5BF50 status=cleaned name=SetValueForModelKey subsys=particles
extern "C" DECOMP_NOINLINE void Method_140B5BF50(Entity* self, const char* model)
{
    if (self->index != -1)
        _InterlockedOr16(&gpGlobals_14D4EC368->dirty->flags[self->index], 0x200);
    self->methods->SetKey(self, "model", model);
}

// @decomp va=0x140b5f480 symbol=CopyPosition_140B5F480 status=cleaned name=CopyPosition subsys=particles
extern "C" DECOMP_NOINLINE Vector* CopyPosition_140B5F480(const Entity* __restrict self, Vector* out)
{
    *out = self->position;
    return out;
}

// @decomp va=0x140b71e80 symbol=CollisionPropertyData_140B71E80 status=cleaned name=CollisionPropertyData subsys=particles
extern "C" DECOMP_NOINLINE const byte* CollisionPropertyData_140B71E80()
{
    return g_CollisionData_141725900;
}

// @decomp va=0x140bb5660 symbol=SetState_140BB5660 status=cleaned name=SetState subsys=particles
extern "C" DECOMP_NOINLINE void SetState_140BB5660(byte value)
{
    g_State_14236CEE8 = value;
}

// @decomp va=0x140bb5670 symbol=SetEnabled_140BB5670 status=cleaned name=SetEnabled subsys=particles
extern "C" DECOMP_NOINLINE void SetEnabled_140BB5670(byte enabled)
{
    g_Service_14234A768->methods->SetEnabled(g_Service_14234A768, enabled);
}

// @decomp va=0x140bba520 symbol=AreTeamsHostile_140BBA520 status=cleaned name=AreTeamsHostile subsys=particles
extern "C" DECOMP_NOINLINE bool AreTeamsHostile_140BBA520(u32 a, u32 b)
{
    return Hostile_140BB6920(a, b);
}

// @decomp va=0x140bba530 symbol=AreTeamsFriendly_140BBA530 status=cleaned name=AreTeamsFriendly subsys=particles
extern "C" DECOMP_NOINLINE bool AreTeamsFriendly_140BBA530(u32 a, u32 b)
{
    return IsFriendlyTeam_Impl(a, b);
}

// @decomp va=0x140bcbb20 symbol=GetEntityValueB18_140BCBB20 status=cleaned name=GetEntityValueB18 subsys=particles
extern "C" DECOMP_NOINLINE float GetEntityValueB18_140BCBB20(const Entity* self)
{
    return self->valueB18;
}

extern "C" u64 g_CivilTeams_14236CEC8[2];
extern "C" u64 g_RabidTeams_14236CED8[2];

// @decomp va=0x140bb68c0 symbol=IsTeamCivil_140BB68C0 status=cleaned name=IsTeamCivil subsys=particles
extern "C" DECOMP_NOINLINE bool IsTeamCivil_140BB68C0(int team)
{
    if (team < 0)
        return false;
    if (team >= 128)
        return false;
    return (g_CivilTeams_14236CEC8[static_cast<u64>(static_cast<u32>(team)) >> 6] >> (team & 63)) & 1;
}

// @decomp va=0x140bb68f0 symbol=IsTeamRabid_140BB68F0 status=cleaned name=IsTeamRabid subsys=particles
extern "C" DECOMP_NOINLINE bool IsTeamRabid_140BB68F0(int team)
{
    if (team < 0)
        return false;
    if (team >= 128)
        return false;
    return (g_RabidTeams_14236CED8[static_cast<u64>(static_cast<u32>(team)) >> 6] >> (team & 63)) & 1;
}
} // namespace EntityAccessors
