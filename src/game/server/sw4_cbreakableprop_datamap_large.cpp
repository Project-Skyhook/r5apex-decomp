// Server CBreakableProp datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140DF07D0
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_141727ED0;
extern "C" Map g_Map_141728E30;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D8BBC0();
extern "C" void Input_140DF2100();
extern "C" void Input_140DF2A80();
extern "C" void Input_140DF2AE0();
extern "C" void Input_140DF2B10();
extern "C" void Input_140DF2B30();
extern "C" void Input_140DF2C90();
}
using namespace EntityFields_140DF07D0;

// @decomp va=0x140df07d0 symbol=GetCBreakablePropDataMap status=cleaned name=GetCBreakablePropDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCBreakablePropDataMap(char* storage)
{
    static Names names = { "CBreakableProp", 14, nullptr, 0, 0, 0 };
    g_Map_141728E30.parent = &g_Map_141727E50;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IBreakableWithPropData", 0x11f0, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnBreak", 0x11f8, 1, 22, "OnBreak", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnHealthChanged", 0x1220, 1, 22, "OnHealthChanged", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDamaged", 0x1248, 1, 22, "OnDamaged", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_impactEnergyScale", 0x1270, 1, 14, "physdamagescale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMinHealthDmg", 0x1274, 1, 6, "minhealthdmg", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iPhysicsMode", 0x1278, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_createTick", 0x127c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPressureDelay", 0x1280, 1, 6, "PressureDelay", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hBreaker", 0x1284, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_PerformanceMode", 0x1288, 1, 6, "PerformanceMode", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModBullet", 0x128c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModClub", 0x1290, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModExplosive", 0x1294, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModFire", 0x1298, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszPhysicsDamageTableName", 0x12a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszBreakableModel", 0x12a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iBreakableSkin", 0x12b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iBreakableCount", 0x12b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMaxBreakableSize", 0x12b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszBasePropData", 0x12c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iInteractions", 0x12c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_explodeDamage", 0x12cc, 1, 6, "ExplodeDamage", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_explodeRadius", 0x12d0, 1, 6, "ExplodeRadius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_scriptDamageInfo", 0x12d4, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727ED0, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iNumBreakableChunks", 0x12dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bBlockLOSSetByPropData", 0x12e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bOriginalBlockLOS", 0x12e1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_mpBreakMode", 0x12e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hLastAttacker", 0x12e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hFlareEnt", 0x12ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputBreak", 0x0, 1, 8, "Break", nullptr, Input_140DF2A80 },
        { 5, "InputSetHealth", 0x0, 1, 8, "SetHealth", nullptr, Input_140DF2B30 },
        { 5, "InputAddHealth", 0x0, 1, 8, "AddHealth", nullptr, Input_140DF2AE0 },
        { 5, "InputRemoveHealth", 0x0, 1, 8, "RemoveHealth", nullptr, Input_140DF2B10 },
        { 0, "InputBecomeDebris", 0x0, 1, 8, "BecomeDebris", nullptr, Input_140D8BBC0 },
        { 0, names.Get(storage, "BreakThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DF2C90 },
        { 0, names.Get(storage, "BreakablePropTouch"), 0x0, 1, 32, nullptr, nullptr, Input_140DF2100 },
    };
    g_Map_141728E30.count = 38;
    g_Map_141728E30.fields = fields + 1;
    return &g_Map_141728E30;
}
