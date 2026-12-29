#include "tier0/platform.h"
#include <intrin.h>
#include <stddef.h>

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
        void* pad[0x6f8 / sizeof(void*)];
        void (*OnFlagsChanged)(TestHull*, unsigned*);
        void* reserved[(0x7b8 - 0x700) / sizeof(void*)];
        void (*OnHealthChanged)(TestHull*, int*);
    }* methods;
    byte pad[0x234 - 8];
    unsigned flags;
    byte padFlags[0x328 - 0x238];
    Collision collision;
    byte tail[0x48c - 0x354];
    int health;
    byte reserved[0x15f4 - 0x490];
    int hull;
    byte pad2[0x5bf8 - 0x15f8];
    unsigned aiFlags;
    byte pad3[0x6650 - 0x5bfc];
    bool active;
};
struct Cvar
{
    byte pad[0x58];
    const char* value;
};
struct FactoryEntry
{
    void* factory;
    void* data;
};
struct FactoryDictionary
{
    virtual void Unknown() = 0;
    virtual FactoryEntry* Find(const char*) = 0;
};
extern "C" FactoryDictionary* GetFactoryDictionary_140E36520();
extern "C" void PrepareFactoryEntry_140D37B30(unsigned, void*);
extern "C" TestHull* CastFactoryEntity_14119FA5C(void*, int, void*, void*, int);
extern "C" byte g_fromType_142895798;
extern "C" byte g_toType_14289DE30;
extern "C" s16 g_testHullIndex_141725748;
extern "C" TestHull* g_testHull_14D4ECF88;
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

// @decomp va=0x140efede0 symbol=ActivateTestHull_140EFEDE0 status=cleaned name=ActivateTestHull subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ActivateTestHull_140EFEDE0()
{
    TestHull* hull = g_testHull_14D4ECF88;
    if (!hull)
    {
        FactoryEntry* entry = GetFactoryDictionary_140E36520()->Find("aitesthull");
        const unsigned invalidIndex = _mm_cvtsi128_si32(_mm_cvtsi32_si128(~0u));
        g_testHullIndex_141725748 = static_cast<s16>(invalidIndex);
        void* data;
        if (!entry)
            data = nullptr;
        else
        {
            data = entry->data;
            PrepareFactoryEntry_140D37B30(invalidIndex, data);
        }
        hull = CastFactoryEntity_14119FA5C(data, 0, &g_fromType_142895798, &g_toType_14289DE30, 0);
        g_testHull_14D4ECF88 = hull;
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
        hull = g_testHull_14D4ECF88;
        unsigned* field = &hull->flags;
        const unsigned flags = *field | 0x2000;
        if (*field != flags)
        {
            TestHull* changed = reinterpret_cast<TestHull*>(reinterpret_cast<byte*>(field) - offsetof(TestHull, flags));
            changed->methods->OnFlagsChanged(changed, field);
            hull = g_testHull_14D4ECF88;
            *field = flags;
        }
        hull->aiFlags |= 0x60;
    }
    Collision* collision = &hull->collision;
    SetCollisionFlags_140B72A90(collision, collision->flags & ~4u);
    g_testHull_14D4ECF88->active = true;
}
