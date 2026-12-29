// VGUI: constructs a vgui::Slider control and registers its default handlers.
#include "tier0/platform.h"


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

struct Slider;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Slider*);
    void* slots2[255];
    void (*GetTrackRect)(Slider*, int&, int&, int&, int&);
    void (*Position)(Slider*, int, float&);
};
struct Drag
{
    byte pad[0x78];
    bool enabled;
};
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);
struct Slider
{
    Methods* methods;
    byte pad[0x28];
    Drag* drag;
    byte pad2[0x243];
    bool dragging;
    int thumb[2];
    byte pad3[0x10];
    int range[2];
    int custom[2];
    int value, step;
    void* leftLabel;
    void* rightLabel;
    float thumbWidth;
    void* track;
    void* knob;
    unsigned colors[4];
    int ticks;
    int unused;
    byte flags;
};
extern "C" void Panel_Init_1404C1920(Slider*, void*, const char*);
extern "C" Methods g_Methods_14138D830;
extern "C" const char* ClassName_1404EC5C0();
static bool g_MessagesRegistered_1696CCB9C;
static bool g_AnimationsRegistered_1696CCB94;
static bool g_VariablesRegistered_1696CCB95;
}

// @decomp va=0x1404ec620 symbol=Slider_Init_1404EC620 status=cleaned name=Slider::Slider subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Slider* Slider_Init_1404EC620(Slider* self, void* parent, const char* name)
{
    Panel_Init_1404C1920(self, parent, name);
    self->methods = &g_Methods_14138D830;
    if (!g_MessagesRegistered_1696CCB9C)
    {
        g_MessagesRegistered_1696CCB9C = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "Slider");
        entry->className = ClassName_1404EC5C0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB94)
    {
        g_AnimationsRegistered_1696CCB94 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "Slider");
        entry->className = ClassName_1404EC5C0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB95)
    {
        g_VariablesRegistered_1696CCB95 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "Slider");
        entry->className = ClassName_1404EC5C0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    self->colors[0] = 0;
    self->colors[1] = 0;
    self->colors[2] = 0;
    self->colors[3] = 0;
    self->flags &= ~1;
    self->dragging = false;
    self->value = 0;
    self->step = 0;
    self->range[0] = 0;
    self->range[1] = 0;
    self->leftLabel = nullptr;
    self->rightLabel = nullptr;
    self->ticks = 10;
    self->track = nullptr;
    self->knob = nullptr;
    self->thumbWidth = 8.f;
    int x, y, width, height;
    self->methods->GetTrackRect(self, x, y, width, height);
    float position;
    self->methods->Position(self, self->value, position);
    self->thumb[0] = int(position);
    self->thumb[1] = int(position + self->thumbWidth);
    int right = x + width;
    if (self->thumb[1] > right)
    {
        self->thumb[0] = right - int(self->thumbWidth);
        self->thumb[1] = right;
    }
    self->methods->Repaint(self);
    AddActionSignalTarget_1404C8680(self, self);
    self->drag->enabled = true;
    self->custom[0] = 0;
    self->custom[1] = 0;
    self->flags &= ~14;
    return self;
}
