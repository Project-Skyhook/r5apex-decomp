// @decomp-remove-flags /GT
// @decomp-flags /GA
// CBreakable typedescription datamap registration for save/restore and entity I/O.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace BreakableDataMap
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
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" Map g_Map_141728250;
extern "C" Map g_Map_141727070;

// Keep the save operations in the guarded initialization of the field table.
static __forceinline void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_1404AE3C4();
extern "C" void Input_140D4BAF0();
extern "C" void Input_140D4BB20();
extern "C" void Input_140D4BB60();
extern "C" void Input_140D4BB80();
extern "C" void Input_140D4BBA0();
extern "C" void Input_140D88B64();

// @decomp va=0x140d4a540 symbol=GetBreakableDataMap status=cleaned name=CBreakable::GetDataMap subsys=server_and_world
extern "C" Map* GetBreakableDataMap(char* storage)
{
    static Names names = { "CBreakable", 10, nullptr, 0, 0, 0 };
    g_Map_141728250.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IBreakableWithPropData", 0xb10, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_Material", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hBreaker", 0xb1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_Explosion", 0xb20, 1, 6, "explosion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_GibDir", 0xb24, 1, 6, "gibdir", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_damageDir", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszGibModel", 0xb40, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszSpawnObject", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ExplosionMagnitude", 0xb50, 1, 6, "explodemagnitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPressureDelay", 0xb54, 1, 6, "PressureDelay", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMinHealthDmg", 0xb58, 1, 6, "minhealthdmg", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bTookPhysicsDamage", 0xb5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszPropData", 0xb60, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszModelName", 0xb68, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_impactEnergyScale", 0xb70, 1, 14, "physdamagescale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnBreak", 0xb78, 1, 22, "OnBreak", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnHealthChanged", 0xba0, 1, 22, "OnHealthChanged", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModBullet", 0xbc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModClub", 0xbcc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModExplosive", 0xbd0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModFire", 0xbd4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszPhysicsDamageTableName", 0xbd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszBreakableModel", 0xbe0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iBreakableSkin", 0xbe8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iBreakableCount", 0xbec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMaxBreakableSize", 0xbf0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszBasePropData", 0xbf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iInteractions", 0xc00, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_PerformanceMode", 0xc04, 1, 6, "PerformanceMode", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_explodeRadius", 0xc08, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputBreak", 0x0, 1, 8, "Break", nullptr, Input_140D4BB20 },
        { 5, "InputSetHealth", 0x0, 1, 8, "SetHealth", nullptr, Input_140D4BB80 },
        { 5, "InputAddHealth", 0x0, 1, 8, "AddHealth", nullptr, Input_140D4BAF0 },
        { 5, "InputRemoveHealth", 0x0, 1, 8, "RemoveHealth", nullptr, Input_140D4BB60 },
        { 1, "InputSetMass", 0x0, 1, 8, "SetMass", nullptr, Input_140D4BBA0 },
        { 0, names.Get(storage, "BreakTouch"), 0x0, 1, 32, nullptr, nullptr, Input_1404AE3C4 },
        { 0, names.Get(storage, "Die"), 0x0, 1, 32, nullptr, nullptr, Input_140D88B64 },
    };

    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_141728250.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_141728250.fields = &fields[1];
    }
    else
    {
        g_Map_141728250.count = 1;
        g_Map_141728250.fields = fields;
    }
    return &g_Map_141728250;
}
}
