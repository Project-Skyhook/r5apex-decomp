// Server CItem datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CItemDataMap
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
extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_141728CF0;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_1404A81A4();
extern "C" void Input_140D666F0();
extern "C" void Input_140D66B00();

// @decomp va=0x140d65d30 symbol=GetItemDataMap status=cleaned name=GetItemDataMap subsys=server_and_world
extern "C" Map* GetItemDataMap(char* storage)
{
    static Names names = { "CItem", 5, nullptr, 0, 0, 0 };
    g_Map_141728CF0.parent = &g_Map_141727E50;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bActivateWhenAtRest", 0x11f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlayerTouch", 0x11f8, 1, 22, "OnPlayerTouch", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnCacheInteraction", 0x1220, 1, 22, "OnCacheInteraction", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vOriginalSpawnOrigin", 0x1248, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vOriginalSpawnAngles", 0x1254, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "ItemTouch"), 0x0, 1, 32, nullptr, nullptr, Input_140D66B00 },
        { 0, names.Get(storage, "Materialize"), 0x0, 1, 32, nullptr, nullptr, Input_1404A81A4 },
        { 0, names.Get(storage, "ComeToRest"), 0x0, 1, 32, nullptr, nullptr, Input_140D666F0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_141728CF0.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_141728CF0.fields = &fields[1];
    }
    else
    {
        g_Map_141728CF0.count = 1;
        g_Map_141728CF0.fields = fields;
    }
    return &g_Map_141728CF0;
}
}
