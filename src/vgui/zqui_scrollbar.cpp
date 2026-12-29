// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Arrow;
struct ScrollBarSlider;
struct ScrollBar
{
    struct Methods
    {
        void* (*Handle)(ScrollBar*);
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
    Arrow* buttons[2];
    ScrollBarSlider* slider;
    int speed, delay;
    bool enabled, selected, hideButtons, padding, hideSelf;
    void* images[4];
};
struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int&, int&);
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
extern "C" void SetSlider_1404E4940(ScrollBar*, ScrollBarSlider*);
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
extern "C" void OnMoved_1404E1C78();
extern "C" void OnReleased_1404BA758();
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
static bool g_MovedRegistered_1696CCB08;
static bool g_ReleasedRegistered_1696CCB20;
extern "C" ScrollBar::Methods Methods_14138A7F0;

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

extern "C" const char* ClassName_1404E3580();
static bool g_MessagesRegistered_1696CCB28;
static bool g_AnimationsRegistered_1696CCB09;
static bool g_VariablesRegistered_1696CCB11;

struct ScrollBarSlider;
struct Methods
{
    void* slots[5];
    void (*Repaint)(ScrollBarSlider*);
    void* slots2[75];
    void (*Size)(ScrollBarSlider*, int&, int&);
    void* unused[159];
    bool (*Vertical)(ScrollBarSlider*);
    void* remaining[7];
    void (*SetButtonSize)(ScrollBarSlider*, int);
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

namespace
{
struct Property
{
    const char* name;
    const char* member;
    const char* type;
    const char* initial;
    bool proportional;
    void (*get)();
};
extern "C" void AddProperty_1404A8040(Animations*, Property*);
extern "C" void HideButtons_1404E3590();
extern "C" void HideSelf_1404E35A0();
static bool buttons_1696CCB0A;
static bool self_1696CCB10;
struct Arrow
{
    struct Table
    {
        void* (*Handle)(Arrow*);
        void* reserved[4];
        void (*Repaint)(Arrow*);
        void* gap[33];
        bool (*Visible)(Arrow*);
        void* tail[203];
        void (*Offset)(Arrow*, int, int);
    }* methods;
    byte pad[0x278];
    int alignment;
    byte gap[0xac];
    int activate;
};
extern "C" Arrow::Table arrows_141389DE0;
extern "C" void (*RepaintArrow_141389E08)(Arrow*);
extern "C" void InitButton_140496FF0(Arrow*, void*, const char*, const char*, void*, void*);
extern "C" void SetButton_1404E4860(ScrollBar*, Arrow*, int);

static FORCEINLINE Allocator* Memory()
{
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    return Memory_14D40B538;
}

static FORCEINLINE Arrow* Button(const char* name, const char* text)
{
    Arrow* arrow = static_cast<Arrow*>(Memory()->Alloc(0x468));
    if (arrow)
    {
        InitButton_140496FF0(arrow, nullptr, name, text, nullptr, nullptr);
        arrow->methods = &arrows_141389DE0;
        arrow->activate = 1;
        arrow->alignment = 4;
        RepaintArrow_141389E08(arrow);
    }
    else
        arrow = nullptr;
    return arrow;
}
}

// @decomp va=0x1404E39A0 symbol=ConstructScrollBar_1404E39A0 status=cleaned name=ScrollBar_Ctor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ScrollBar* ConstructScrollBar_1404E39A0(ScrollBar* self, void* parent, const char* name, bool vertical)
{
    PanelInit_1404C1920(self, parent, name);
    self->methods = &Methods_14138A7F0;

    if (!g_MessagesRegistered_1696CCB28)
    {
        g_MessagesRegistered_1696CCB28 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBar");
        entry->className = ClassName_1404E3580;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB09)
    {
        g_AnimationsRegistered_1696CCB09 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBar");
        entry->className = ClassName_1404E3580;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB11)
    {
        g_VariablesRegistered_1696CCB11 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScrollBar");
        entry->className = ClassName_1404E3580;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    alignas(16) Message msg;
    union { Handler handler; Property prop; };
    if (!g_MovedRegistered_1696CCB08)
    {
        g_MovedRegistered_1696CCB08 = true;
        handler.invoke = OnMoved_1404E1C78;
        handler.offset = 0;
        handler.index = 0;
        handler.delta = 0;
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBar");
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

    if (!g_ReleasedRegistered_1696CCB20)
    {
        g_ReleasedRegistered_1696CCB20 = true;
        handler.invoke = OnReleased_1404BA758;
        handler.offset = 0;
        handler.index = 0;
        handler.delta = 0;
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBar");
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


    if (!buttons_1696CCB0A)
    {
        buttons_1696CCB0A = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBar");
        prop.name = "autohide_buttons";
        prop.member = "m_bAutoHideButtons";
        prop.type = "bool";
        prop.initial = "0";
        prop.proportional = false;
        prop.get = HideButtons_1404E3590;
        AddProperty_1404A8040(entry, &prop);
    }
    if (!self_1696CCB10)
    {
        self_1696CCB10 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBar");
        prop.name = "autohide_self";
        prop.member = "m_bAutoHideSelf";
        prop.type = "bool";
        prop.initial = "0";
        prop.proportional = false;
        prop.get = HideSelf_1404E35A0;
        AddProperty_1404A8040(entry, &prop);
    }
    self->hideButtons = false;
    self->hideSelf = false;
    self->slider = nullptr;
    self->buttons[0] = nullptr;
    self->buttons[1] = nullptr;
    self->delay = 400;
    self->enabled = true;
    self->images[0] = nullptr;
    self->images[1] = nullptr;
    self->images[2] = nullptr;
    self->images[3] = nullptr;
    if (vertical)
    {
        auto storage = static_cast<ScrollBarSlider*>(Memory()->Alloc(0x2d0));
        auto slider = storage ? ScrollBarSlider_Init_1404E50E0(storage, nullptr, "vslider", true) : nullptr;
        SetSlider_1404E4940(self, slider);
        SetButton_1404E4860(self, Button("top", "t"), 0);
        SetButton_1404E4860(self, Button("bottom", "u"), 1);
        self->buttons[0]->methods->Offset(self->buttons[0], 0, 1);
        self->buttons[1]->methods->Offset(self->buttons[1], 0, -1);
        auto manager = PanelManager_14D40B358;
        manager->methods->SetSize(manager, self->methods->Handle(self), 17, 64);
    }
    else
    {
        auto storage = static_cast<ScrollBarSlider*>(Memory()->Alloc(0x2d0));
        auto slider = storage ? ScrollBarSlider_Init_1404E50E0(storage, nullptr, "hslider", false) : nullptr;
        SetSlider_1404E4940(self, slider);
        SetButton_1404E4860(self, Button("left", "w"), 0);
        SetButton_1404E4860(self, Button("right", "4"), 1);
        self->buttons[0]->methods->Offset(self->buttons[0], 0, 0);
        self->buttons[1]->methods->Offset(self->buttons[1], 0, 0);
        auto manager = PanelManager_14D40B358;
        manager->methods->SetSize(manager, self->methods->Handle(self), 64, 17);
    }
    self->flags = (self->flags & ~8) | 0x14;
    _WriteBarrier();
    self->speed = 20;
    self->state->active = true;
    if (self->slider)
    {
        int total = 0;
        for (int i = 0; i < 2; ++i)
        {
            Arrow*& button = self->buttons[i];
            if (!button || !button->methods->Visible(button))
                continue;
            if (self->slider->methods->Vertical(self->slider))
            {
                int width, height;
                auto manager = PanelManager_14D40B358;
                manager->methods->GetSize(manager, button->methods->Handle(button), width, height);
                total += height;
            }
            else
            {
                int width, height;
                auto manager = PanelManager_14D40B358;
                manager->methods->GetSize(manager, button->methods->Handle(button), width, height);
                total += width;
            }
        }
        self->slider->methods->SetButtonSize(self->slider, total);
    }
    return self;
}
