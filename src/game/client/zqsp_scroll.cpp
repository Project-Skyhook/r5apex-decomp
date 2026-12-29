// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct ScrollBarSlider;
struct RuiScrollBar
{
    struct Methods
    {
        void* (*Handle)(RuiScrollBar*);
    }* methods;
    byte base[0x30 - 8];
    struct State
    {
        byte reserved[0x78];
        bool active;
    }* state;
    byte pad[0x98 - 0x38];
    volatile int flags;
    byte reserved[0x280 - 0x9c];
    ScrollBarSlider* slider;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" PanelManager* PanelManager_14D40B358;
extern "C" void PanelInit_1404C1920(void*, void*, const char*);
extern "C" void SetSlider_140939850(RuiScrollBar*, ScrollBarSlider*);
struct Messages;
struct Handler
{
    void (*invoke)();
    int offset, index, delta;
};
struct Message
{
    const char* name;
    int symbol;
    Handler handler;
    int count;
    int type;
    const char* argument;
    int argumentSymbol;
    int padding;
    const char* argument2;
    size_t argumentSymbol2;
    int type2;
};
extern "C" void OnMoved_1409510E0();
extern "C" void OnReleased_1409510EC();
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
static bool g_MovedRegistered_1696E9BA1;
static bool g_ReleasedRegistered_1696E97DE;
extern "C" RuiScrollBar::Methods Methods_14148B148;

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

extern "C" const char* ClassName_14092E670();
static bool g_MessagesRegistered_1696E97EC;
static bool g_AnimationsRegistered_1696E9B80;
static bool g_VariablesRegistered_1696E9B59;

struct ScrollBarSlider;
struct Methods
{
    void* slots[5];
    void (*Repaint)(ScrollBarSlider*);
    void* slots2[75];
    void (*Size)(ScrollBarSlider*, int&, int&);
    void* unused[167];
    void (*Show)(ScrollBarSlider*, bool);
};
struct Color
{
    byte r, g, b, a;
    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Drag
{
    byte pad[0x78];
    bool enabled;
};
struct ScrollBarSlider
{
    Methods* methods;
    byte pad[0x28];
    Drag* drag;
    byte pad2[0x243];
    bool vertical, dragging, active;
    int thumb[2];
    byte pad3[0x10];
    int range[2];
    int value, window, offset, step;
    void* track;
    void* knob;
    void* border;
    Color colors[2];
};
extern "C" Methods g_Methods_14138B118;
extern "C" const char* ClassName_1404E50D0();
static bool g_MessagesRegistered_1696CCB44;
static bool g_AnimationsRegistered_1696CCB29;
static bool g_VariablesRegistered_1696CCB30;
}

static DECOMP_NOINLINE ScrollBarSlider* ScrollBarSlider_Init_1404E50E0(ScrollBarSlider* self, void*, const char* name, bool vertical)
{
    PanelInit_1404C1920(self, nullptr, name);
    self->methods = &g_Methods_14138B118;
    if (!g_MessagesRegistered_1696CCB44)
    {
        g_MessagesRegistered_1696CCB44 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB29)
    {
        g_AnimationsRegistered_1696CCB29 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB30)
    {
        g_VariablesRegistered_1696CCB30 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    *reinterpret_cast<unsigned*>(&self->colors[0]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[1]) = 0;
    self->dragging = false;
    self->active = false;
    self->vertical = vertical;
    self->range[1] = 0;
    self->value = 0;
    self->range[0] = 0;
    self->window = 0;
    self->offset = 0;
    self->track = nullptr;
    self->knob = nullptr;
    self->border = nullptr;
    union { int wide; Color white; };
    int tall;
    self->methods->Size(self, wide, tall);
    int width = wide - 1;
    int height = tall - 1;
    float span = float(self->range[1] - self->range[0]);
    float window = float(self->window);
    float fraction = span == window ? 0.f : (self->value - self->range[0]) / (span - window);
    if (window > 0.f)
    {
        if (span <= 0.f)
            span = 1.f;
        float length = float(!self->vertical ? width : height);
        float minimum = float(!self->vertical ? height : width);
        float size = window / span * length;
        if (size < minimum)
            size = minimum;
        float maximum = length - size;
        float start = maximum * fraction;
        self->thumb[0] = int(start);
        self->thumb[1] = int(start + size);
        if (self->thumb[1] > length)
        {
            self->thumb[0] = int(maximum);
            self->thumb[1] = int(length);
        }
    }
    self->methods->Repaint(self);
    auto drag = self->drag;
    white.r = 255; white.g = 255; white.b = 255; white.a = 255;
    drag->enabled = true;
    self->colors[0] = white;
    self->colors[1] = Color{255, 255, 255, 255};
    self->step = 1;
    return self;
}

// @decomp va=0x140939290 symbol=ConstructRuiScrollBar_140939290 status=cleaned name=RuiScrollBar_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE RuiScrollBar* ConstructRuiScrollBar_140939290(RuiScrollBar* self, void* parent, const char* name)
{
    PanelInit_1404C1920(self, parent, name);
    self->methods = &Methods_14148B148;

    if (!g_MessagesRegistered_1696E97EC)
    {
        g_MessagesRegistered_1696E97EC = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiScrollBar");
        entry->className = ClassName_14092E670;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696E9B80)
    {
        g_AnimationsRegistered_1696E9B80 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RuiScrollBar");
        entry->className = ClassName_14092E670;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696E9B59)
    {
        g_VariablesRegistered_1696E9B59 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "RuiScrollBar");
        entry->className = ClassName_14092E670;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    alignas(16) Message msg;
    if (!g_MovedRegistered_1696E9BA1)
    {
        g_MovedRegistered_1696E9BA1 = true;
        Handler handler = { OnMoved_1409510E0, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiScrollBar");
        msg.name = "ScrollBarSliderMoved";
        msg.handler = handler;
        msg.count = 1;
        msg.type = 2;
        msg.argument = "position";
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }

    if (!g_ReleasedRegistered_1696E97DE)
    {
        g_ReleasedRegistered_1696E97DE = true;
        Handler handler = { OnReleased_1409510EC, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiScrollBar");
        msg.name = "ScrollBarSliderReleased";
        msg.handler = handler;
        msg.count = 1;
        msg.type = 2;
        msg.argument = "position";
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }

    self->slider = nullptr;
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    void* storage = Memory_14D40B538->Alloc(0x2d0);
    ScrollBarSlider* slider = nullptr;
    if (storage)
        slider = ScrollBarSlider_Init_1404E50E0(static_cast<ScrollBarSlider*>(storage), nullptr, "vslider", true);
    SetSlider_140939850(self, slider);
    auto manager = PanelManager_14D40B358;
    manager->methods->SetSize(manager, self->methods->Handle(self), 17, 64);
    self->flags = (self->flags & ~8) | 0x14;
    self->state->active = true;
    if (self->slider)
        self->slider->methods->Show(self->slider, false);
    return self;
}

// Keep the shared slider initializer available for either orientation.
extern "C" DECOMP_NOINLINE __declspec(dllexport) ScrollBarSlider* InitializeScrollBarSlider(ScrollBarSlider* slider, const char* name, bool vertical)
{
    return ScrollBarSlider_Init_1404E50E0(slider, nullptr, name, vertical);
}
