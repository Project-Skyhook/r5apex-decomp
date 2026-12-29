// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace LightDataMap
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
extern "C" Map g_Map_141726FB0;
extern "C" void Input_140C95070();
extern "C" void Input_140C94EB0();
extern "C" void Input_140C94F40();
extern "C" void Input_140C94E90();
extern "C" void Input_140C94E70();
extern "C" void Input_140C94E80();
}
using namespace LightDataMap;

// @decomp va=0x140c94820 symbol=GetLightDataMap status=cleaned name=CLight::GetDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetLightDataMap(char* storage)
{
    static Names names = { "CLight", 6, nullptr, 0, 0, 0 };
    g_Map_141726FB0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iStyle", 0xb10, 1, 6, "style", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iDefaultStyle", 0xb14, 1, 6, "defaultstyle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszPattern", 0xb18, 1, 6, "pattern", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_iCurrentFade", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_iTargetFade", 0xb21, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "FadeThink"), 0, 1, 32, nullptr, nullptr, Input_140C95070 },
        { 2, "InputSetPattern", 0, 1, 8, "SetPattern", nullptr, Input_140C94EB0 },
        { 2, "InputFadeToPattern", 0, 1, 8, "FadeToPattern", nullptr, Input_140C94F40 },
        { 0, "InputToggle", 0, 1, 8, "Toggle", nullptr, Input_140C94E90 },
        { 0, "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, Input_140C94E70 },
        { 0, "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, Input_140C94E80 },
    };
    g_Map_141726FB0.count = 11;
    g_Map_141726FB0.fields = fields + 1;
    return &g_Map_141726FB0;
}
