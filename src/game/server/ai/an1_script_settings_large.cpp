// Server AI get squad centroid, set script attack sequence, set script death activity, and related helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Squad;
struct NPC
{
    byte pad[0x5b24];
    int attackSequence, deathActivity;
    byte pad2[0x5b40 - 0x5b2c];
    int settings;
    byte pad3[0x5dd0 - 0x5b44];
    Squad* squad;
};
struct Settings
{
    byte pad[0x1950];
    float radius;
    byte pad2[0x1e10 - 0x1954];
};
struct Assault
{
    byte pad[0x60];
    Vector direction;
    byte pad2[0xa4 - 0x6c];
    float radius, tolerance;
    byte pad3[4];
    bool useDirection;
};
struct Activity { int id, flags; };

extern "C" Settings* g_Settings_165E4B850;
extern "C" Activity* g_Activities_1657892E8;
extern "C" byte g_ActivityMap_1657895E0[];
extern "C" Vector g_Zero_167215060;
extern "C" Vector* Centroid_140CA4600(Squad*);
extern "C" int LookupSequence_140B48740(NPC*, const char*);
extern "C" int LookupActivity_140C95E10(void*, const char*);
extern "C" __declspec(noalias) bool GetAssault_140D10580(NPC*, Assault**);
extern "C" const char* DebugName_140B61E30(NPC*);
extern "C" __declspec(noalias) void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140ebf2e0 symbol=GetSquadCentroid_140EBF2E0 status=cleaned name=GetSquadCentroid subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetSquadCentroid_140EBF2E0(NPC* npc, Vector* __restrict out)
{
    if (npc->squad)
    {
        *out = *Centroid_140CA4600(npc->squad);
        return out;
    }
    Error_1408DDB70("GetSquadCentroid: npc %s is not in a squad", DebugName_140B61E30(npc));
    *out = g_Zero_167215060;
    return out;
}

// @decomp va=0x140ec00a0 symbol=SetScriptAttackSequence_140EC00A0 status=cleaned name=SetScriptAttackSequence subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetScriptAttackSequence_140EC00A0(NPC* npc, const char* name)
{
    if (!name)
    {
        Error_1408DDB70("Bad sequence name");
        return;
    }
    int id = LookupSequence_140B48740(npc, name);
    if (id == -1)
        Error_1408DDB70("invalid sequence %s", name);
    else
        npc->attackSequence = id;
}

// @decomp va=0x140ec0110 symbol=SetScriptDeathActivity_140EC0110 status=cleaned name=SetScriptDeathActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetScriptDeathActivity_140EC0110(NPC* npc, const char* name)
{
    int index = LookupActivity_140C95E10(g_ActivityMap_1657895E0, name);
    Activity* act = index < 0 ? nullptr : &g_Activities_1657892E8[index];
    if (!act || act->id == -1)
        Error_1408DDB70("Activity '%s' does not exist", name);
    else
        npc->deathActivity = act->id;
}

// @decomp va=0x140ebe1a0 symbol=SetAssaultRadius_140EBE1A0 status=cleaned name=SetAssaultRadius subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetAssaultRadius_140EBE1A0(NPC* npc, float radius)
{
    __declspec(align(16)) Assault* assault;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        return;
    }
    float minimum = g_Settings_165E4B850[npc->settings].radius;
    assault->radius = minimum > radius ? minimum : radius;
    if (assault->tolerance > assault->radius)
        assault->tolerance = assault->radius;
}

// @decomp va=0x140ebe230 symbol=SetAssaultTolerance_140EBE230 status=cleaned name=SetAssaultTolerance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetAssaultTolerance_140EBE230(NPC* npc, float tolerance)
{
    __declspec(align(16)) Assault* assault;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        return;
    }
    assault->tolerance = 16.0f > tolerance ? 16.0f : tolerance;
}

// @decomp va=0x140ebe3c0 symbol=SetAssaultDirection_140EBE3C0 status=cleaned name=SetAssaultDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetAssaultDirection_140EBE3C0(NPC* npc, const Vector& dir, bool enabled)
{
    Assault* assault;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        return;
    }
    assault->direction.x = dir.x;
    assault->direction.y = dir.y;
    assault->direction.z = dir.z;
    assault->useDirection = enabled;
}
