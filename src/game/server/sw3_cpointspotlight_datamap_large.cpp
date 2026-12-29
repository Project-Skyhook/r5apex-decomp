// Server CPointSpotlight datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CPointSpotlightDataMap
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
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172AC40;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140DEC1A0();
extern "C" void Input_140DED970();
extern "C" void Input_140DED990();
extern "C" void Input_140DED9B0();
extern "C" void Input_140DEDA10();

// @decomp va=0x140deaf60 symbol=GetPointSpotlightDataMap status=cleaned name=GetPointSpotlightDataMap subsys=server_and_world
extern "C" Map* GetPointSpotlightDataMap(char* storage)
{
    static Names names = { "CPointSpotlight", 15, nullptr, 0, 0, 0 };
    g_Map_14172AC40.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSpotlightOn", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bEfficientSpotlight", 0xb11, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vSpotlightTargetPos", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vSpotlightCurrentPos", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vSpotlightDir", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nHaloSprite", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSpotlight", 0xb3c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSpotlightTarget", 0xb40, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpotlightMaxLength", 0xb44, 1, 6, "SpotlightLength", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpotlightCurLength", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpotlightGoalWidth", 0xb4c, 1, 6, "SpotlightWidth", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flHDRColorScale", 0xb50, 1, 6, "HDRColorScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputLightOn", 0x0, 1, 8, "LightOn", nullptr, Input_140DED970, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputLightOff", 0x0, 1, 8, "LightOff", nullptr, Input_140DED990, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 9, "InputSetColor", 0x0, 1, 8, "SetColor", nullptr, Input_140DED9B0, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputForceUpdate", 0x0, 1, 8, "ForceUpdate", nullptr, Input_140DEDA10, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnOn", 0xb58, 1, 22, "OnLightOn", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnOff", 0xb80, 1, 22, "OnLightOff", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "SpotlightThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DEC1A0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172AC40.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172AC40.fields = &fields[1];
    }
    else
    {
        g_Map_14172AC40.count = 1;
        g_Map_14172AC40.fields = fields;
    }
    return &g_Map_14172AC40;
}
}
