// Initialize the HUD progress bar and register its panel animation properties.
#include "tier0/pointer_bits.h"
#include <stddef.h>

namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct AnimatedProperty
{
    const char* key;
    const char* field;
    const char* type;
    const char* initial;
    bool proportional;
    void* (*accessor)(byte*);
};
extern "C" int AddProperty_1404A8040(Animations*, const AnimatedProperty*);
static FORCEINLINE void AddProperty(bool& installed, const char* panel, const char* key,
                                    const char* field, const char* type, const char* initial,
                                    void* (*accessor)(byte*))
{
    if (installed)
        return;
    installed = true;
    auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), panel);
    AnimatedProperty property;
    property.key = key;
    property.field = field;
    property.type = type;
    property.initial = initial;
    property.proportional = false;
    property.accessor = accessor;
    AddProperty_1404A8040(map, &property);
}
struct Methods;
#pragma pack(push, 1)
struct CHudProgressBar
{
    Methods* methods;
    byte pad[0x2b9];
    unsigned changeColor;
    byte gap[0x1b];
    struct Point { int x, y; } state[4];
    float scaleX;
    int x;
    float scaleY;
    int y;
    int texture;
    struct Segment
    {
        s64 start, end;
    } segments[10];
    int count;
    s64 current, last, bounds[6];
};
#pragma pack(pop)
static_assert(sizeof(AnimatedProperty) == 48, "Panel animation record size");
static_assert(offsetof(CHudProgressBar, changeColor) == 0x2c1, "Change color offset");
static_assert(offsetof(CHudProgressBar, texture) == 0x310, "Texture offset");
static_assert(offsetof(CHudProgressBar, current) == 0x3b8, "Current segment offset");

extern "C" CHudProgressBar* Panel_Init_1404C1920(CHudProgressBar*, void*, const char*);
extern "C" Methods g_Methods_141490B48;
extern "C" const char* ClassName_140976DD0();
static bool g_MessagesRegistered_1696E9C7E;
static bool g_AnimationsRegistered_1696E9BC9;
static bool g_VariablesRegistered_1696E9BC5;
static bool g_SegmentFill_1696E9CA0;
extern "C" void* SegmentFill_140974DB0(byte*);
static bool g_ProgressDirection_1696E9C62;
extern "C" void* ProgressDirection_140974DC0(byte*);
static bool g_Inset_1696E9C7D;
extern "C" void* Inset_140974DD0(byte*);
static bool g_Margin_1696E9C97;
extern "C" void* Margin_140974DE0(byte*);
static bool g_SegmentSize_1696E9C99;
extern "C" void* SegmentSize_140974DF0(byte*);
static bool g_SegmentGap_1696E9C9D;
extern "C" void* SegmentGap_1404E35A0(byte*);
static bool g_ChangeStyle_1696E9C9C;
extern "C" void* ChangeStyle_140974E00(byte*);
static bool g_ChangeTime_1696E9C7C;
extern "C" void* ChangeTime_140974E10(byte*);
static bool g_ChangeDir_1696E9C90;
extern "C" void* ChangeDir_140974E20(byte*);
static bool g_ChangeColor_1696E9CA2;
extern "C" void* ChangeColor_140976DE0(byte*);
static bool g_ChangeScale_1696E9CA1;
extern "C" void* ChangeScale_140976DF0(byte*);
static bool g_CircularEnabled_1696E9BD8;
extern "C" void* CircularEnabled_140976E00(byte*);
static bool g_CircularClockwise_1696E9C7F;
extern "C" void* CircularClockwise_140976E10(byte*);
}

// @decomp va=0x140976e70 symbol=CHudProgressBar_Init_140976E70 status=cleaned name=CHudProgressBar::CHudProgressBar subsys=hud_and_rui
extern "C" DECOMP_NOINLINE CHudProgressBar* CHudProgressBar_Init_140976E70(CHudProgressBar* __restrict self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = &g_Methods_141490B48;
    if (!g_MessagesRegistered_1696E9C7E)
    {
        g_MessagesRegistered_1696E9C7E = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudProgressBar");
        entry->className = ClassName_140976DD0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696E9BC9)
    {
        g_AnimationsRegistered_1696E9BC9 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudProgressBar");
        entry->className = ClassName_140976DD0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696E9BC5)
    {
        g_VariablesRegistered_1696E9BC5 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudProgressBar");
        entry->className = ClassName_140976DD0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    AddProperty(g_SegmentFill_1696E9CA0, "CHudProgressBar", "SegmentFill", "m_iSegmentFill", "int", "0", SegmentFill_140974DB0);
    AddProperty(g_ProgressDirection_1696E9C62, "CHudProgressBar", "ProgressDirection", "m_iProgressDirection", "int", "0", ProgressDirection_140974DC0);
    AddProperty(g_Inset_1696E9C7D, "CHudProgressBar", "Inset", "m_iBarInset", "int", "0", Inset_140974DD0);
    AddProperty(g_Margin_1696E9C97, "CHudProgressBar", "Margin", "m_iBarMargin", "int", "0", Margin_140974DE0);
    AddProperty(g_SegmentSize_1696E9C99, "CHudProgressBar", "SegmentSize", "m_segmentSize", "int", "8", SegmentSize_140974DF0);
    AddProperty(g_SegmentGap_1696E9C9D, "CHudProgressBar", "SegmentGap", "m_segmentGap", "int", "4", SegmentGap_1404E35A0);
    AddProperty(g_ChangeStyle_1696E9C9C, "CHudProgressBar", "ChangeStyle", "m_changeStyle", "int", "0", ChangeStyle_140974E00);
    AddProperty(g_ChangeTime_1696E9C7C, "CHudProgressBar", "ChangeTime", "m_changeTime", "float", "0.15", ChangeTime_140974E10);
    AddProperty(g_ChangeDir_1696E9C90, "CHudProgressBar", "ChangeDir", "m_changeDir", "int", "0", ChangeDir_140974E20);
    AddProperty(g_ChangeColor_1696E9CA2, "CHudProgressBar", "ChangeColor", "m_changeColor", "Color", "255 255 255 255", ChangeColor_140976DE0);
    self->changeColor = 0;
    AddProperty(g_ChangeScale_1696E9CA1, "CHudProgressBar", "ChangeScale", "m_changeScale", "int", "0", ChangeScale_140976DF0);
    AddProperty(g_CircularEnabled_1696E9BD8, "CHudProgressBar", "CircularEnabled", "m_circularEnabled", "bool", "0", CircularEnabled_140976E00);
    AddProperty(g_CircularClockwise_1696E9C7F, "CHudProgressBar", "CircularClockwise", "m_circularClockwise", "bool", "1", CircularClockwise_140976E10);

    self->texture = -1;
    auto result = PointerOps::ThroughSimd(self);
    _WriteBarrier();
    self->state[0].x = 0;
    self->state[0].y = 0;
    self->state[1].x = 0;
    self->state[1].y = 0;
    self->state[2].x = 0;
    self->state[2].y = 0;
    self->state[3].x = 0;
    self->state[3].y = 0;
    self->x = 0;
    self->scaleX = 1.0f;
    self->y = 0;
    self->scaleY = 1.0f;
    self->texture = -1;
    self->current = -1;
    self->bounds[0] = 0;
    self->bounds[4] = 0;
    self->bounds[1] = 0;
    self->last = -1;
    self->bounds[2] = 0;
    self->bounds[5] = 0;
    self->bounds[3] = 0;
    for (int i = 0; i < 10; ++i)
    {
        self->segments[i].end = 0;
        self->segments[i].start = 0;
    }
    self->count = 0;
    return result;
}
