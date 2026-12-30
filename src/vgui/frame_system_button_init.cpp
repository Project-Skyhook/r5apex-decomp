// @decomp-ltcg
#include "tier0/pointer_bits.h"

namespace
{
struct Manager
{
    struct Methods
    {
        void* pad00[11];
        void (*SetSize)(Manager*, void*, int, int);
        void (*GetSize)(Manager*, void*, int*, int*);
    }* methods;
};
struct Parent
{
    struct Methods
    {
        void* pad00[290];
        bool (*Compact)(Parent*);
    }* methods;
};
struct Label
{
    byte pad00[0x34];
    int width;
    byte pad38[0x18];
    byte flags;
};
struct Settings
{
    byte pad00[0x78];
    bool active;
};
struct Button
{
    struct Methods
    {
        void* (*Handle)(Button*);
        void* pad08[4];
        void (*Layout)(Button*);
    }* methods;
    byte pad08[0x28];
    Settings* settings;
    byte pad38[0x248];
    int alignment;
    byte pad284[0x4];
    Label* label;
    byte pad290[0x20];
    int insetX;
    int insetY;
    byte pad2B8[0x1b0];
    void* normal;
    void* pressed;
    void* disabled;
    u64 flags;
    void* icon;
    bool active;
};
extern "C" Manager* g_Manager_14D40B358;
extern "C" Button::Methods g_Methods_141378C10;
extern "C" Button* Button_Init_140496FF0(Button*, void*, const char*, const char*, void*, const char*);
}

// @decomp va=0x1404a3130 symbol=FrameSystemButton_Init status=cleaned name=CFrameSystemButton::CFrameSystemButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Button* FrameSystemButton_Init(Button* self, Parent* parent, const char* name, const char* text)
{
    Button_Init_140496FF0(self, parent, name, text, nullptr, nullptr);
    Parent* compactReceiver = PointerOps::ThroughSimd(parent);
    self->methods = &g_Methods_141378C10;
    _ReadBarrier();
    self->flags = 0;
    self->icon = nullptr;

    int h = compactReceiver->methods->Compact(compactReceiver) ? 12 : 18;
    int w = parent->methods->Compact(parent) ? 12 : 18;
    auto manager = g_Manager_14D40B358;
    auto methods = manager->methods;
    methods->SetSize(manager, self->methods->Handle(self), w, h);
    self->normal = nullptr;
    self->pressed = nullptr;
    self->disabled = nullptr;
    self->active = true;
    self->alignment = 0;
    self->methods->Layout(self);
    self->insetX = 2;
    self->insetY = 1;

    manager = g_Manager_14D40B358;
    methods = manager->methods;
    int width, height;
    methods->GetSize(manager, PointerOps::ThroughCarry(self)->methods->Handle(self), &width, &height);
    int available = _mm_cvtsi128_si32(_mm_cvtsi32_si128(width - self->insetX));
    Label* label = self->label;
    label->flags |= 1;
    label->width = available;
    self->settings->active = true;
    return self;
}
