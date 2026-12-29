// Server CPointPlayerMoveConstraint datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CPointPlayerMoveConstraintDataMap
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

extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A760;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140DEA8B0();
extern "C" void Input_140DEAAE0();
extern "C" void Input_140DEABF0();
extern "C" void* GetSaveOps_140D10520();

// @decomp va=0x140dea4d0 symbol=GetPointPlayerMoveConstraintDataMap status=cleaned name=GetPointPlayerMoveConstraintDataMap subsys=server_and_world
extern "C" Map* GetPointPlayerMoveConstraintDataMap(char* storage)
{
    static Names names = { "CPointPlayerMoveConstraint", 26, nullptr, 0, 0, 0 };
    g_Map_14172A760.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flRadius", 0xb10, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flConstraintWidth", 0xb14, 1, 6, "width", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpeedFactor", 0xb18, 1, 6, "speedfactor", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_hConstrainedPlayers", 0xb20, 1, 2, nullptr, GetSaveOps_140D10520(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "ConstraintThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DEABF0 },
        { 0, "InputTurnOn", 0x0, 1, 8, "TurnOn", nullptr, Input_140DEA8B0 },
        { 0, "InputTurnOff", 0x0, 1, 8, "TurnOff", nullptr, Input_140DEAAE0 },
        { 11, "m_OnConstraintBroken", 0xb40, 1, 22, "OnConstraintBroken", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172A760.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172A760.fields = &fields[1];
    }
    else
    {
        g_Map_14172A760.count = 1;
        g_Map_14172A760.fields = fields;
    }
    return &g_Map_14172A760;
}
}
