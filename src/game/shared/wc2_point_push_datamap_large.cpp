// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: GetPortal_PointPushDataMap implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140F81760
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
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172C270;
extern "C" void Input_140F802D0();
extern "C" void Input_140F82670();
extern "C" void Input_140F826D0();
}
using namespace EntityFields_140F81760;

// @decomp va=0x140f81760 symbol=GetPortal_PointPushDataMap status=cleaned name=GetPortal_PointPushDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetPortal_PointPushDataMap(char* storage)
{
    static Names names = { "CPortal_PointPush", 17, nullptr, 0, 0, 0 };
    g_Map_14172C270.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "PushThink"), 0, 1, 32, nullptr, nullptr, Input_140F802D0 },
        { 6, "m_bEnabled", 0xb10, 1, 6, "enabled", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMagnitude", 0xb14, 1, 6, "magnitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flRadius", 0xb18, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flInnerRadius", 0xb1c, 1, 6, "inner_radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flConeOfInfluence", 0xb20, 1, 6, "influence_cone", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0, 1, 8, "Enable", nullptr, Input_140F82670 },
        { 0, "InputDisable", 0, 1, 8, "Disable", nullptr, Input_140F826D0 },
    };
    g_Map_14172C270.count = 8;
    g_Map_14172C270.fields = fields + 1;
    return &g_Map_14172C270;
}
