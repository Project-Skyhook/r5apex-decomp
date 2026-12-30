#include "tier0/platform.h"

namespace
{
struct ConVarFloat { byte reserved[0x68]; float value; };
struct SurfaceEntry
{
    byte reserved[0x3c];
    u16 firstName;
    int firstIndex;
    u16 secondName;
    int secondIndex;
};

struct PhysicsService
{
    struct Methods
    {
        void* reserved[8];
        void* (*GetInterface)(PhysicsService*);
    }* methods;
};

struct Table
{
    struct Methods
    {
        void* reserved[2];
        int (*Count)(Table*);
        void* gap[2];
        bool (*Active)(Table*, int);
        SurfaceEntry* (*Get)(Table*, int);
        const char* (*Resolve)(Table*, u16);
    }* methods;
};

extern "C"
{
    extern PhysicsService* g_Physics_14D4D96E8;
    extern void* g_PhysicsInterface_14D4D96F0;
    void InitPhysics_140A84040();
    extern u8 g_Config_1423476C0[];
    void InitializeSlotStorage_140AA2CD0(void*);
    extern u8 g_First_1693F37F0[];
    void Reset_140F69CD0(void*);
    extern u8 g_Second_1657875A0[];
    void Reset_140F6A590(void*);
    extern Table* g_Surfaces_14171F278;
    extern float g_Step_165710408;
    extern float g_Times_165710400[2];
    extern s32 g_Frame_16571040C;
    extern u8 g_InUpdate_14D4DD016;
    extern u8 g_Paused_14D4DD017;
    int DecalIndex_1405B9410(const char*);
    extern ConVarFloat* g_Gravity_14231ED78;
    extern u8** g_Environment_1417242E8;
    extern u8 g_DefaultConfig_1422DBFA0[];
    extern void* g_ActiveConfig_165710418;
}
}

// @decomp va=0x140737630 symbol=InitClientPhysics_140737630 status=cleaned name=InitClientPhysics subsys=client_entities
extern "C" DECOMP_NOINLINE void InitClientPhysics_140737630(u8* self)
{
    *reinterpret_cast<s32*>(self + 0x30) = 0;
    g_PhysicsInterface_14D4D96F0 = g_Physics_14D4D96E8->methods->GetInterface(g_Physics_14D4D96E8);
    InitPhysics_140A84040();
    InitializeSlotStorage_140AA2CD0(g_Config_1423476C0);
    Reset_140F69CD0(g_First_1693F37F0);
    Reset_140F6A590(g_Second_1657875A0);

    g_Times_165710400[0] = g_Times_165710400[1] = 0;
    g_Step_165710408 = 1.0f / 60.0f;
    g_Frame_16571040C = 0;
    Table* table = g_Surfaces_14171F278;
    auto* methods = table->methods;
    g_InUpdate_14D4DD016 = 0;
    g_Paused_14D4DD017 = 0;
    s32 n = methods->Count(table);
    for (s32 i = 0; i < n; ++i)
    {
        if (!g_Surfaces_14171F278->methods->Active(g_Surfaces_14171F278, i))
            continue;
        SurfaceEntry* entry = g_Surfaces_14171F278->methods->Get(g_Surfaces_14171F278, i);
        if (entry->firstName)
        {
            const char* name = g_Surfaces_14171F278->methods->Resolve(g_Surfaces_14171F278, entry->firstName);
            entry->firstIndex = DecalIndex_1405B9410(name);
        }
        else
        {
            entry->firstIndex = 0;
        }
        if (entry->secondName)
        {
            const char* name = g_Surfaces_14171F278->methods->Resolve(g_Surfaces_14171F278, entry->secondName);
            entry->secondIndex = DecalIndex_1405B9410(name);
        }
        else
        {
            entry->secondIndex = 0;
        }
    }

    float neg = -g_Gravity_14231ED78->value;
    u8* ctx = *g_Environment_1417242E8;
    *reinterpret_cast<u64*>(ctx + 0x20) = 0;
    *reinterpret_cast<float*>(ctx + 0x28) = neg;
    g_ActiveConfig_165710418 = g_DefaultConfig_1422DBFA0;
}
