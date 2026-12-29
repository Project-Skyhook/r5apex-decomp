// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: GetCrossbowBoltDataMap implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140FC3290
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
extern "C" Map g_Map_14172C330;
extern "C" Map g_Map_14172C730;
extern "C" void Input_140FC3FF0();
extern "C" void Input_140FC4210();
extern "C" byte g_SaveOps_14238CE08[];
}
using namespace EntityFields_140FC3290;

// @decomp va=0x140fc3290 symbol=GetCrossbowBoltDataMap status=cleaned name=GetCrossbowBoltDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetCrossbowBoltDataMap(char* storage)
{
    static Names names = { "CCrossbowBolt", 13, nullptr, 0, 0, 0 };
    g_Map_14172C730.parent = &g_Map_14172C330;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_bounceCount", 0x24a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_maxBounceCount", 0x24a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_doesGrow", 0x24a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_growStartSize", 0x24ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_growStage1Tick", 0x24b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_growStage1Size", 0x24b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_growStage2Tick", 0x24b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_growStage2Size", 0x24bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_growStageFinalTick", 0x24c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_growStageFinalSize", 0x24c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamage", 0x24c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "BoltThink"), 0, 1, 32, nullptr, nullptr, Input_140FC3FF0 },
        { 0, names.Get(storage, "BoltTouch"), 0, 1, 32, nullptr, nullptr, Input_140FC4210 },
        { 11, "m_OnWeaponBoltHit", 0x24d0, 1, 22, "OnWeaponBoltHit", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_oldMins", 0x24f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_oldMaxs", 0x2504, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172C730.count = 16;
    g_Map_14172C730.fields = fields + 1;
    return &g_Map_14172C730;
}
