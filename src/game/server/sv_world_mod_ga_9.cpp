// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "game/shared/datamap_names.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace DynamicLightDataMap
{
using DataMapStorage::Names;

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
extern "C" Map g_Map_1417284D0;
extern "C" void Input_140D33FD0();
extern "C" void Input_140D33DB0();
extern "C" void Input_140D33E10();
extern "C" void Input_140D33E50();
}
using namespace DynamicLightDataMap;

// @decomp va=0x140d33280 symbol=GetDynamicLightDataMap status=cleaned name=CDynamicLight::GetDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetDynamicLightDataMap(char* storage)
{
    static Names names = { "CDynamicLight", 13, { { nullptr, 0, 0 }, 0, 0 } };
    g_Map_1417284D0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_ActualFlags", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_Flags", 0xb11, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_LightStyle", 0xb12, 1, 14, "style", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_On", 0xb13, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Radius", 0xb14, 1, 14, "distance", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_Exponent", 0xb18, 1, 14, "brightness", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_InnerAngle", 0xb1c, 1, 14, "_inner_cone", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_OuterAngle", 0xb20, 1, 14, "_cone", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_SpotRadius", 0xb24, 1, 14, "spotlight_radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get<true, true>(storage, "DynamicLightThink"), 0, 1, 32, nullptr, nullptr, Input_140D33FD0 },
        { 0, "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, Input_140D33DB0 },
        { 0, "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, Input_140D33E10 },
        { 0, "InputToggle", 0, 1, 8, "Toggle", nullptr, Input_140D33E50 },
    };
    g_Map_1417284D0.count = 13;
    g_Map_1417284D0.fields = fields + 1;
    return &g_Map_1417284D0;
}
