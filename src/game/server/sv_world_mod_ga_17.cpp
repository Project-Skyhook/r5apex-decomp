// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "game/shared/datamap_names.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace CPointCameraDataMap
{
using DataMapStorage::Names;

struct Map;
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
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
extern "C" Map g_Map_14172AD80;
extern "C" void Input_140DE98F0();
extern "C" void Input_140DE99D0();
extern "C" void Input_140DE9A90();
extern "C" void Input_140DE9B20();
extern "C" void Input_140DE9B30();
extern "C" void InputForceInactive_140DE9B30();
extern "C" void Input_140DE9B80();

// @decomp va=0x140de9c40 symbol=GetPointCameraDataMap status=cleaned name=CPointCamera::GetDataMap subsys=server_and_world
extern "C" Map* GetPointCameraDataMap(char* storage)
{
    static Names names = { "CPointCamera", 12, { { nullptr, 0, 0 }, 0, 0 } };
    g_Map_14172AD80.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_TargetFOV", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_DegreesPerSecond", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_FOV", 0xb18, 1, 6, "FOV", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bFogEnable", 0xb1c, 1, 6, "fogEnable", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bActive", 0xb1d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bIsOn", 0xb1e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pNext", 0xb20, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get<true>(storage, "ChangeFOVThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DE99D0 },
        { 2, "InputChangeFOV", 0x0, 1, 8, "ChangeFOV", nullptr, Input_140DE98F0 },
        { 0, "InputSetOnAndTurnOthersOff", 0x0, 1, 8, "SetOnAndTurnOthersOff", nullptr, Input_140DE9A90 },
        { 0, "InputSetOn", 0x0, 1, 8, "SetOn", nullptr, Input_140DE9B20 },
        { 0, "InputSetOff", 0x0, 1, 8, "SetOff", nullptr, Input_140DE9B30 },
        { 0, "InputForceActive", 0x0, 1, 8, "Activate", nullptr, Input_140DE9B80 },
        { 0, "InputForceInactive", 0x0, 1, 8, "Deactivate", nullptr, InputForceInactive_140DE9B30 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172AD80.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172AD80.fields = &fields[1];
    }
    else
    {
        g_Map_14172AD80.count = 1;
        g_Map_14172AD80.fields = fields;
    }
    return &g_Map_14172AD80;
}
}
