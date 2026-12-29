// Server CPhysBox datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CPhysBoxDataMap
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

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141728250;
extern "C" Map g_Map_14172A310;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_1404AE3C4();
extern "C" void Input_140D8B9B0();
extern "C" void Input_140D8B9D0();
extern "C" void Input_140D8B9F0();
extern "C" void Input_140D8BA80();
extern "C" void Input_140D8BAB0();
extern "C" void Input_140D8BB50();
extern "C" void Input_140D8BB70();
extern "C" void Input_140D8BBC0();

// @decomp va=0x140d8a7e0 symbol=GetPhysBoxDataMap status=cleaned name=GetPhysBoxDataMap subsys=server_and_world
extern "C" Map* GetPhysBoxDataMap(char* storage)
{
    static Names names = { "CPhysBox", 8, nullptr, 0, 0, 0 };
    g_Map_14172A310.parent = &g_Map_141728250;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageType", 0xc10, 1, 6, "Damagetype", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_massScale", 0xc14, 1, 6, "massScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszOverrideScript", 0xc18, 1, 6, "overridescript", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageToEnableMotion", 0xc20, 1, 6, "damagetoenablemotion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flForceToEnableMotion", 0xc24, 1, 6, "forcetoenablemotion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_angPreferredCarryAngles", 0xc28, 1, 6, "preferredcarryangles", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bNotSolidToWorld", 0xc34, 1, 6, "notsolid", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iExploitableByPlayer", 0xc38, 1, 6, "ExploitableByPlayer", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_targetUseInputFlags", 0xc3c, 1, 6, "UseInputFlags", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDamaged", 0xc40, 1, 22, "OnDamaged", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnAwakened", 0xc68, 1, 22, "OnAwakened", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnMotionEnabled", 0xc90, 1, 22, "OnMotionEnabled", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPhysGunPunt", 0xcb8, 1, 22, "OnPhysGunPunt", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPhysGunOnlyPickup", 0xce0, 1, 22, "OnPhysGunOnlyPickup", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputWake", 0x0, 1, 8, "Wake", nullptr, Input_140D8B9B0 },
        { 0, "InputSleep", 0x0, 1, 8, "Sleep", nullptr, Input_140D8B9D0 },
        { 0, "InputEnableMotion", 0x0, 1, 8, "EnableMotion", nullptr, Input_140D8BAB0 },
        { 0, "InputDisableMotion", 0x0, 1, 8, "DisableMotion", nullptr, Input_140D8BB50 },
        { 0, "InputDisableFloating", 0x0, 1, 8, "DisableFloating", nullptr, Input_140D8BB70 },
        { 0, "InputBecomeDebris", 0x0, 1, 8, "BecomeDebris", nullptr, Input_140D8BBC0 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140D8B9F0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140D8BA80 },
        { 0, names.Get(storage, "BreakTouch"), 0x0, 1, 32, nullptr, nullptr, Input_1404AE3C4 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172A310.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172A310.fields = &fields[1];
    }
    else
    {
        g_Map_14172A310.count = 1;
        g_Map_14172A310.fields = fields;
    }
    return &g_Map_14172A310;
}
}
