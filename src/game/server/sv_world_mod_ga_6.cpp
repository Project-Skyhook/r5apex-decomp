// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ColorCorrectionDataMap
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc_14D40B538;
extern "C" Memory* CreateGlobalMemAlloc_140462930();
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
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        value = static_cast<char*>(g_pMemAlloc_14D40B538->Alloc(size));
        u64 address;
        _addcarry_u64(0, 0, u64(value), &address);
        char* out = reinterpret_cast<char*>(address);
        strcpy(out, className);
        _ReadWriteBarrier();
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
    static Names names = { "CColorCorrection", 16, nullptr, 0, 0, 0 };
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
        { 0, names.Get(storage, "FadeInThink"), 0, 1, 32, nullptr, nullptr, Input_140D32AB0 },
        { 0, names.Get(storage, "FadeOutThink"), 0, 1, 32, nullptr, nullptr, Input_140D32C50 },
        { 0, "InputEnable", 0, 1, 8, "Enable", nullptr, Input_140D32DD0 },
        { 0, "InputDisable", 0, 1, 8, "Disable", nullptr, Input_140D32F70 },
        { 1, "InputSetFadeInDuration", 0, 1, 8, "SetFadeInDuration", nullptr, Input_140D33100 },
        { 1, "InputSetFadeOutDuration", 0, 1, 8, "SetFadeOutDuration", nullptr, Input_140D33160 },
    };
    g_Map_141728290.count = 23;
    g_Map_141728290.fields = fields + 1;
    return &g_Map_141728290;
}
