// Server CTriggerWind datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140E30100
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

extern "C" bool g_Initialized_16A31D900;
extern "C" int g_First_142392EB8;
extern "C" int g_Second_142392EC8;
extern "C" int g_Third_142392ED8;

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    if (!g_Initialized_16A31D900)
    {
        g_Initialized_16A31D900 = true;
        g_First_142392EB8 = 0;
        g_Second_142392EC8 = 1;
        g_Third_142392ED8 = 2;
    }
    return ops;
}
extern "C" Map g_Map_141728EB0;
extern "C" Map g_Map_141729BB0;
extern "C" Map g_Map_14172A210;
extern "C" byte g_SaveOps_142392ED0[];
extern "C" void Input_140E30920();
extern "C" void Input_140E30C60();
}
using namespace EntityFields_140E30100;

// @decomp va=0x140e30100 symbol=GetCTriggerWindDataMap status=cleaned name=GetCTriggerWindDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerWindDataMap(char* storage)
{
    static Names names = { "CTriggerWind", 12, nullptr, 0, 0, 0 };
    g_Map_141728EB0.parent = &g_Map_14172A210;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSpeedBase", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSpeedNoise", 0xb24, 1, 6, "SpeedNoise", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSpeedCurrent", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSpeedTarget", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDirBase", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDirNoise", 0xb34, 1, 6, "DirectionNoise", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDirCurrent", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDirTarget", 0xb3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nHoldBase", 0xb40, 1, 6, "HoldTime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nHoldNoise", 0xb44, 1, 6, "HoldNoise", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSwitch", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pWindController", 0xb50, 1, 2, nullptr, SaveOps(g_SaveOps_142392ED0), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_WindCallback", 0xb58, 1, 2, nullptr, nullptr, nullptr, &g_Map_141729BB0, 16, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "WindThink"), 0x0, 1, 32, nullptr, nullptr, Input_140E30920 },
        { 5, "InputSetSpeed", 0x0, 1, 8, "SetSpeed", nullptr, Input_140E30C60 },
    };
    g_Map_141728EB0.count = 15;
    g_Map_141728EB0.fields = fields + 1;
    return &g_Map_141728EB0;
}
