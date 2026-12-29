// Server AI CAI_TestHull helper: spawn test hull.
#include "tier0/platform.h"

namespace
{
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct TestHull
{
    struct Methods
    {
        void* reserved[0x7b8 / sizeof(void*)];
        void (*OnHealthChanged)(TestHull*, int*);
    }* methods;
    byte pad[0x328 - 8];
    Collision collision;
    byte tail[0x48c - 0x354];
    int health;
    byte reserved[0x15f4 - 0x490];
    int hull;
    byte pad2[0x6650 - 0x15f8];
    bool active;
};
struct Cvar
{
    byte pad[0x58];
    const char* value;
};
extern "C" unsigned g_testHullFlags_1427BD388;
extern "C" Cvar* g_testHullCvar_1427BD398;
extern "C" void PrecacheHull_140EB6500(TestHull*);
extern "C" void PrecacheHullModel_140CFDCC0(const char*);
extern "C" void SetHullModel_140B61AB0(TestHull*, const char*);
extern "C" void SetHullSize_140E97B00(TestHull*, int);
extern "C" void SetSolidType_140B72690(Collision*, int);
extern "C" void SetCollisionFlags_140B72A90(Collision*, unsigned);
extern "C" void SetMoveType_140CFA4A0(TestHull*, int, int);
extern "C" void SetHullEffects_140B59DB0(TestHull*, int);
}

// @decomp va=0x140efecd0 symbol=SpawnTestHull_140EFECD0 status=cleaned name=CAI_TestHull::vfunc_23 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SpawnTestHull_140EFECD0(TestHull* hull)
{
    PrecacheHull_140EB6500(hull);
    const char* model = "FCVAR_NEVER_AS_STRING";
    if (g_testHullFlags_1427BD388 & 0x1000)
        PrecacheHullModel_140CFDCC0(model);
    else
    {
        const char* value = g_testHullCvar_1427BD398->value;
        PrecacheHullModel_140CFDCC0(value ? value : "");
    }

    if (!(g_testHullFlags_1427BD388 & 0x1000))
    {
        const char* value = g_testHullCvar_1427BD398->value;
        model = value ? value : "";
    }
    SetHullModel_140B61AB0(hull, model);
    hull->hull = 0;
    SetHullSize_140E97B00(hull, 0);
    SetSolidType_140B72690(&hull->collision, 11);
    SetCollisionFlags_140B72A90(&hull->collision, hull->collision.flags | 4);
    SetMoveType_140CFA4A0(hull, 3, 0);
    if (hull->health != 50)
    {
        hull->methods->OnHealthChanged(hull, &hull->health);
        hull->health = 50;
    }
    hull->active = false;
    SetHullEffects_140B59DB0(hull, 32);
}
