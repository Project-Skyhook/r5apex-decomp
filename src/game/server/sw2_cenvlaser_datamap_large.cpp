// Server CEnvLaser datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140D43080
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
extern "C" Map g_Map_141725980;
extern "C" Map g_Map_141728580;
extern "C" void Input_140D43CA0();
extern "C" void Input_140D43B20();
extern "C" void Input_140D43B40();
extern "C" void Input_140D43B60();
extern "C" byte g_SaveOps_14238CE08[];
}
using namespace EntityFields_140D43080;

// @decomp va=0x140d43080 symbol=GetEnvLaserDataMap status=cleaned name=GetEnvLaserDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvLaserDataMap(char* storage)
{
    static Names names = { "CEnvLaser", 9, nullptr, 0, 0, 0 };
    g_Map_141728580.parent = &g_Map_141725980;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszLaserTarget", 0xbc0, 1, 6, "LaserTarget", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pSprite", 0xbc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszSpriteName", 0xbd0, 1, 6, "EndSprite", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_firePosition", 0xbd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flStartFrame", 0xbe4, 1, 6, "framestart", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "StrikeThink"), 0, 1, 32, nullptr, nullptr, Input_140D43CA0 },
        { 0, "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, Input_140D43B20 },
        { 0, "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, Input_140D43B40 },
        { 0, "InputToggle", 0, 1, 8, "Toggle", nullptr, Input_140D43B60 },
        { 11, "m_OnTouchedByEntity", 0xbe8, 1, 22, "OnTouchedByEntity", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141728580.count = 10;
    g_Map_141728580.fields = fields + 1;
    return &g_Map_141728580;
}
