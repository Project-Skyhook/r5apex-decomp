// Server get data desc map.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140DEEA80
{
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
extern "C" Map g_Map_14172A190;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_1401B3280();
extern "C" void Input_140DEED50();
extern "C" void CleanupMap_141286CF0();

struct Registration
{
    Registration() { atexit(CleanupMap_141286CF0); }
};
}
using namespace EntityFields_140DEEA80;

// @decomp va=0x140deea80 symbol=GetDataDescMap_140DEEA80 status=cleaned name=GetDataDescMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetDataDescMap_140DEEA80(void* entity)
{
    static Registration registration;
    g_Map_14172A190.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Radius", 0xb10, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Width", 0xb14, 1, 6, "width", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszDropPoints", 0xb18, 1, 6, "droppoints", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputTurnOn", 0x0, 1, 8, "TurnOn", nullptr, Input_1401B3280, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputTurnOn", 0x0, 1, 8, "TurnOff", nullptr, Input_1401B3280, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 9, "InputSetColor", 0x0, 1, 8, "SetColor", nullptr, Input_1401B3280, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "InputSetWidth", 0x0, 1, 8, "SetWidth", nullptr, Input_1401B3280, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "InputFireOutput", 0x0, 1, 8, "FireOutput", nullptr, Input_140DEED50, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pOutputOnDropPodIncoming", 0xb20, 1, 22, "OnDropPodIncoming", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pOutputOnDropPodImpact", 0xb48, 1, 22, "OnDropPodImpact", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pOutputOnDropPointIncoming", 0xb70, 1, 22, "OnDropPointIncoming", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pOutputOnDropPointImpact", 0xb98, 1, 22, "OnDropPointImpact", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172A190.count = 12;
    g_Map_14172A190.fields = fields + 1;
    return &g_Map_14172A190;
}
