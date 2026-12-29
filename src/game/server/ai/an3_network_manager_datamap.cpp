// Server AI CAI_NetworkManager datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <string.h>

namespace EntityFields_140F1D5F0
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

extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172BC20;
extern "C" void DelayedInit_140F20F80();
extern "C" void RebuildThink_140F1DA50();
}
using namespace EntityFields_140F1D5F0;

// @decomp va=0x140f1d5f0 symbol=GetNetworkManagerDataMap_140F1D5F0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Map* GetNetworkManagerDataMap_140F1D5F0(char* storage)
{
    static Names names = { "CAI_NetworkManager", 18, nullptr, 0, 0, 0 };
    g_Map_14172BC20.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pEditOps", 0xb10, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8 },
        { 31, "m_pNetwork", 0xb18, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8 },
        { 6, "m_fInitalized", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 6, "m_bDontSaveGraph", 0xb21, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 5, "m_ainVersion", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 5, "m_ainMapFilesCRC", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 5, "m_runtimeCreatedAINMapFilesCRC", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4 },
        { 6, "m_calculatedRuntimeAINMapFilesCRC", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1 },
        { 0, "m_ThreadedBuild", 0xb38, 1, 0, nullptr, nullptr, nullptr, nullptr, 72, 0, 8 },
        { 0, names.Get(storage, "DelayedInit"), 0, 1, 32, nullptr, nullptr, DelayedInit_140F20F80 },
        { 0, names.Get(storage, "RebuildThink"), 0, 1, 32, nullptr, nullptr, RebuildThink_140F1DA50 },
    };
    g_Map_14172BC20.count = 11;
    g_Map_14172BC20.fields = fields + 1;
    return &g_Map_14172BC20;
}

