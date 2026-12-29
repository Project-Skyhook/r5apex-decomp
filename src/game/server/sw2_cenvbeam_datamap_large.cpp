// Server CEnvBeam datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140D40380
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
extern "C" Map g_Map_141725980;
extern "C" Map g_Map_141728C10;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D40F40();
extern "C" void Input_140D418A0();
extern "C" void Input_140D40D80();
extern "C" void Input_140D40D90();
extern "C" void Input_140D40DA0();
extern "C" void Input_140D40DC0();
}
using namespace EntityFields_140D40380;

// @decomp va=0x140d40380 symbol=GetEnvBeamDataMap status=cleaned name=GetEnvBeamDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvBeamDataMap(char* storage)
{
    static Names names = { "CEnvBeam", 8, nullptr, 0, 0, 0 };
    g_Map_141728C10.parent = &g_Map_141725980;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_active", 0xbc0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_spriteTexture", 0xbc4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszStartEntity", 0xbc8, 1, 6, "LightningStart", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszEndEntity", 0xbd0, 1, 6, "LightningEnd", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_life", 0xbd8, 1, 6, "life", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_boltWidth", 0xbdc, 1, 6, "BoltWidth", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_noiseAmplitude", 0xbe0, 1, 6, "NoiseAmplitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_speed", 0xbe4, 1, 6, "TextureScroll", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_restrike", 0xbe8, 1, 6, "StrikeTime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszSpriteName", 0xbf0, 1, 6, "texture", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_frameStart", 0xbf8, 1, 6, "framestart", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vEndPointWorld", 0xbfc, 1, 6, "targetpoint", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vEndPointRelative", 0xc08, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_radius", 0xc14, 1, 6, "Radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_TouchType", 0xc18, 1, 6, "TouchType", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nClipStyle", 0xba4, 1, 4, "ClipStyle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnTouchedByEntity", 0xc20, 1, 22, "OnTouchedByEntity", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "StrikeThink"), 0, 1, 32, nullptr, nullptr, Input_140D40F40 },
        { 0, names.Get(storage, "UpdateThink"), 0, 1, 32, nullptr, nullptr, Input_140D418A0 },
        { 0, "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, Input_140D40D80 },
        { 0, "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, Input_140D40D90 },
        { 0, "InputToggle", 0, 1, 8, "Toggle", nullptr, Input_140D40DA0 },
        { 0, "InputStrikeOnce", 0, 1, 8, "StrikeOnce", nullptr, Input_140D40DC0 },
    };
    g_Map_141728C10.count = 23;
    g_Map_141728C10.fields = fields + 1;
    return &g_Map_141728C10;
}
