// Server CTriggerMultiple datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140E293E0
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
extern "C" Map g_Map_141729BF0;
extern "C" Map g_Map_14172AE80;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_1404EC4A8();
extern "C" void Input_140E298C0();
extern "C" void Input_140E29A60();
}
using namespace EntityFields_140E293E0;

// @decomp va=0x140e293e0 symbol=GetCTriggerMultipleDataMap status=cleaned name=GetCTriggerMultipleDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerMultipleDataMap(char* storage)
{
    static Names names = { "CTriggerMultiple", 16, nullptr, 0, 0, 0 };
    g_Map_141729BF0.parent = &g_Map_14172AE80;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "MultiTouch"), 0x0, 1, 32, nullptr, nullptr, Input_140E298C0 },
        { 0, names.Get(storage, "MultiWaitOver"), 0x0, 1, 32, nullptr, nullptr, Input_140E29A60 },
        { 11, "m_OnTrigger", 0xce0, 1, 22, "OnTrigger", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputTrigger", 0x0, 1, 8, "Trigger", nullptr, Input_1404EC4A8 },
    };
    g_Map_141729BF0.count = 4;
    g_Map_141729BF0.fields = fields + 1;
    return &g_Map_141729BF0;
}
