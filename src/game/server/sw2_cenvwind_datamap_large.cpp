// Server CEnvWind datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140D34490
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
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141728160;
extern "C" Map g_Map_141725A00;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D35130();
}
using namespace EntityFields_140D34490;

// @decomp va=0x140d34490 symbol=GetEnvWindDataMap status=cleaned name=GetEnvWindDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvWindDataMap(char* storage)
{
    static Names names = { "CEnvWind", 8, nullptr, 0, 0, 0 };
    g_Map_141728160.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_EnvWindShared", 0xb10, 1, 2, nullptr, nullptr, nullptr, &g_Map_141725A00, 456, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iMinWind", 0xb20, 1, 4, "minwind", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iMaxWind", 0xb24, 1, 4, "maxwind", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iMinGust", 0xb2c, 1, 4, "mingust", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iMaxGust", 0xb30, 1, 4, "maxgust", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_EnvWindShared.m_flMinGustDelay", 0xb34, 1, 4, "mingustdelay", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_EnvWindShared.m_flMaxGustDelay", 0xb38, 1, 4, "maxgustdelay", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnvWindShared.m_iGustDirChange", 0xb40, 1, 4, "gustdirchange", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_EnvWindShared.m_flGustDuration", 0xb3c, 1, 4, "gustduration", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_EnvWindShared.m_OnGustStart", 0xb88, 1, 20, "OnGustStart", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_EnvWindShared.m_OnGustEnd", 0xbb0, 1, 20, "OnGustEnd", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "WindThink"), 0, 1, 32, nullptr, nullptr, Input_140D35130 },
    };
    g_Map_141728160.count = 12;
    g_Map_141728160.fields = fields + 1;
    return &g_Map_141728160;
}
