// Server CWindowPane datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140D4D6D0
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
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_141728350;
extern "C" void Input_140D4DB80();
extern "C" void Input_140D4DB60();
}
using namespace EntityFields_140D4D6D0;

// @decomp va=0x140d4d6d0 symbol=GetWindowPaneDataMap status=cleaned name=GetWindowPaneDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetWindowPaneDataMap(char* storage)
{
    static Names names = { "CWindowPane", 11, nullptr, 0, 0, 0 };
    g_Map_141728350.parent = &g_Map_141727E50;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "Die"), 0, 1, 32, nullptr, nullptr, Input_140D4DB80 },
        { 0, names.Get(storage, "PaneTouch"), 0, 1, 32, nullptr, nullptr, Input_140D4DB60 },
    };
    g_Map_141728350.count = 2;
    g_Map_141728350.fields = fields + 1;
    return &g_Map_141728350;
}
