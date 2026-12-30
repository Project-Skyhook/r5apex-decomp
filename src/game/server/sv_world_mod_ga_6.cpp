// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "game/shared/datamap_names.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ColorCorrectionDataMap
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
extern "C" Map g_Map_141728290;
extern "C" void Input_140D32AB0();
extern "C" void Input_140D32C50();
extern "C" void Input_140D32DD0();
extern "C" void Input_140D32F70();
extern "C" void Input_140D33100();
extern "C" void Input_140D33160();
}
using namespace ColorCorrectionDataMap;

// @decomp va=0x140d31750 symbol=GetColorCorrectionDataMap status=cleaned name=CColorCorrection::GetDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetColorCorrectionDataMap(char* storage)
{
    static Names names = { "CColorCorrection", 16, { { nullptr, 0, 0 }, 0, 0 } };
    g_Map_141728290.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flFadeInDuration", 0xb10, 1, 6, "fadeInDuration", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flFadeOutDuration", 0xb14, 1, 6, "fadeOutDuration", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flStartFadeInWeight", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flStartFadeOutWeight", 0xb1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flTimeStartFadeIn", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flTimeStartFadeOut", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMaxWeight", 0xb28, 1, 6, "maxweight", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bStartDisabled", 0xb2c, 1, 6, "StartDisabled", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bEnabled", 0xb2d, 1, 6, "enabled", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bMaster", 0xb2e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bClientSide", 0xb2f, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bExclusive", 0xb30, 1, 6, "exclusive", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_MinFalloff", 0xb34, 1, 6, "minfalloff", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_MaxFalloff", 0xb38, 1, 6, "maxfalloff", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flCurWeight", 0xb3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_netLookupFilename", 0xb40, 260, 2, nullptr, nullptr, nullptr, nullptr, 260, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_lookupFilename", 0xc48, 1, 6, "filename", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get<true, true>(storage, "FadeInThink"), 0, 1, 32, nullptr, nullptr, Input_140D32AB0 },
        { 0, names.Get<true, true>(storage, "FadeOutThink"), 0, 1, 32, nullptr, nullptr, Input_140D32C50 },
        { 0, "InputEnable", 0, 1, 8, "Enable", nullptr, Input_140D32DD0 },
        { 0, "InputDisable", 0, 1, 8, "Disable", nullptr, Input_140D32F70 },
        { 1, "InputSetFadeInDuration", 0, 1, 8, "SetFadeInDuration", nullptr, Input_140D33100 },
        { 1, "InputSetFadeOutDuration", 0, 1, 8, "SetFadeOutDuration", nullptr, Input_140D33160 },
    };
    g_Map_141728290.count = 23;
    g_Map_141728290.fields = fields + 1;
    return &g_Map_141728290;
}
