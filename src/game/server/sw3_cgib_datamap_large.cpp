// Server CGib datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CGibDataMap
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

extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_141728800;
extern "C" void Input_140D631C0();
extern "C" void Input_140D633F0();
extern "C" void Input_140D634C0();

// @decomp va=0x140d62da0 symbol=GetGibDataMap status=cleaned name=GetGibDataMap subsys=server_and_world
extern "C" Map* GetGibDataMap(char* storage)
{
    static Names names = { "CGib", 4, nullptr, 0, 0, 0 };
    g_Map_141728800.parent = &g_Map_141727E50;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_cBloodDecals", 0x11f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_material", 0x11f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lifeTime", 0x11f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bForceRemove", 0x11fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSprite", 0x1200, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "BounceGibTouch"), 0x0, 1, 32, nullptr, nullptr, Input_140D634C0 },
        { 0, names.Get(storage, "WaitTillLand"), 0x0, 1, 32, nullptr, nullptr, Input_140D631C0 },
        { 0, names.Get(storage, "DieThink"), 0x0, 1, 32, nullptr, nullptr, Input_140D633F0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_141728800.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_141728800.fields = &fields[1];
    }
    else
    {
        g_Map_141728800.count = 1;
        g_Map_141728800.fields = fields;
    }
    return &g_Map_141728800;
}
}
