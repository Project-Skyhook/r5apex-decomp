// Server CSprite datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140C306A0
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
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141726800;
extern "C" void Input_140C321B0();
extern "C" void Input_140C32330();
extern "C" void Input_140C322E0();
extern "C" void Input_140C30640();
extern "C" void Input_140C32720();
extern "C" void Input_140C32750();
extern "C" void Input_140C32820();
extern "C" void Input_140C32760();
extern "C" void Input_140C327A0();
extern "C" void Input_140C327E0();
}
using namespace EntityFields_140C306A0;

// @decomp va=0x140c306a0 symbol=GetSpriteDataMap status=cleaned name=GetSpriteDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetSpriteDataMap(char* storage)
{
    static Names names = { "CSprite", 7, nullptr, 0, 0, 0 };
    g_Map_141726800.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hAttachedToEntity", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nAttachment", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpriteFramerate", 0xb18, 1, 6, "framerate", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flFrame", 0xb1c, 1, 6, "frame", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flDieTime", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 9, "m_clrRenderFriendly", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nBrightness", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flBrightnessDuration", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpriteScale", 0xb30, 1, 14, "SetScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flScaleDuration", 0xb34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bWorldSpaceScale", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flGlowProxySize", 0xb3c, 1, 6, "GlowProxySize", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flHDRColorScale", 0xb40, 1, 6, "HDRColorScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastTime", 0xb44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMaxFrame", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flStartScale", 0xb4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDestScale", 0xb50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flScaleTimeStart", 0xb54, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nStartBrightness", 0xb58, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDestBrightness", 0xb5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flBrightnessTimeStart", 0xb60, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "AnimateThink"), 0, 1, 32, nullptr, nullptr, Input_140C321B0 },
        { 0, names.Get(storage, "ExpandThink"), 0, 1, 32, nullptr, nullptr, Input_140C32330 },
        { 0, names.Get(storage, "AnimateUntilDead"), 0, 1, 32, nullptr, nullptr, Input_140C322E0 },
        { 0, names.Get(storage, "BeginFadeOutThink"), 0, 1, 32, nullptr, nullptr, Input_140C30640 },
        { 1, "m_flSpriteScale", 0xb30, 1, 4, "scale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputHideSprite", 0, 1, 8, "HideSprite", nullptr, Input_140C32720 },
        { 0, "InputShowSprite", 0, 1, 8, "ShowSprite", nullptr, Input_140C32750 },
        { 0, "InputToggleSprite", 0, 1, 8, "ToggleSprite", nullptr, Input_140C32820 },
        { 1, "InputColorRedValue", 0, 1, 8, "ColorRedValue", nullptr, Input_140C32760 },
        { 1, "InputColorGreenValue", 0, 1, 8, "ColorGreenValue", nullptr, Input_140C327A0 },
        { 1, "InputColorBlueValue", 0, 1, 8, "ColorBlueValue", nullptr, Input_140C327E0 },
    };
    g_Map_141726800.count = 32;
    g_Map_141726800.fields = fields + 1;
    return &g_Map_141726800;
}
