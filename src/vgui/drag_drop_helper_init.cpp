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

struct Helper;
struct Methods
{
    void* (*Handle)(Helper*);
};
struct Helper
{
    Methods* methods;
    byte pad[0x60];
    void* handle;
    byte pad2[0x28];
    unsigned flags;
    byte pad3[0x1e4];
    void* items;
    s64 capacity, grow;
    int size;
};
struct Panels
{
    struct Methods
    {
        void* slots[30];
        void (*SetVisible)(Panels*, void*, bool);
        void* slots2[22];
        void (*SetMouseInput)(Panels*, void*, bool);
        void* slots3[28];
        void (*SetTopmost)(Panels*, void*, bool);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[53];
        void (*ScreenSize)(Surface*, int&, int&);
        void* slots2[10];
        void (*CreatePopup)(Surface*, void*, bool, bool, bool, bool, bool);
        void* slots3[54];
        void (*Prepare)(Surface*);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Panels* g_Panels_14D40B358;
extern "C" void Panel_Init_1404C1920(Helper*, void*, const char*);
extern "C" void Setup_1404CE0C0(Helper*, bool);
extern "C" void SetBounds_1404C3930(Helper*, int, int, int, int);
extern "C" Methods g_Methods_141382EC8;
extern "C" const char* ClassName_1404BEFB0();
static bool g_MessagesRegistered_1696CC96A;
static bool g_AnimationsRegistered_1696CC93C;
static bool g_VariablesRegistered_1696CC959;
}

// @decomp va=0x1404d1d60 symbol=CDragDropHelperPanel_Init_1404D1D60 status=cleaned name=CDragDropHelperPanel::CDragDropHelperPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Helper* CDragDropHelperPanel_Init_1404D1D60(Helper* self)
{
    Panel_Init_1404C1920(self, nullptr, "DragDropHelper");
    self->methods = &g_Methods_141382EC8;
    if (!g_MessagesRegistered_1696CC96A)
    {
        g_MessagesRegistered_1696CC96A = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CDragDropHelperPanel");
        entry->className = ClassName_1404BEFB0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC93C)
    {
        g_AnimationsRegistered_1696CC93C = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CDragDropHelperPanel");
        entry->className = ClassName_1404BEFB0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC959)
    {
        g_VariablesRegistered_1696CC959 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CDragDropHelperPanel");
        entry->className = ClassName_1404BEFB0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    union { decltype(g_Panels_14D40B358) panels; u64 address; };
    panels = g_Panels_14D40B358;
    self->items = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->size = 0;

    auto methods = panels->methods;
    methods->SetVisible(panels, self->methods->Handle(self), true);
    self->flags &= ~0x18;
    panels = g_Panels_14D40B358;
    panels->methods->SetMouseInput(panels, self->methods->Handle(self), false);
    g_Surface_14D40B3B0->methods->Prepare(g_Surface_14D40B3B0);
    Setup_1404CE0C0(self, false);
    g_Panels_14D40B358->methods->SetTopmost(g_Panels_14D40B358, self->handle, true);
    int width, height;
    g_Surface_14D40B3B0->methods->ScreenSize(g_Surface_14D40B3B0, width, height);
    SetBounds_1404C3930(self, 0, 0, width, height);
    self->flags |= 0x20;
    auto surface = g_Surface_14D40B3B0;
    auto surfaceMethods = surface->methods;
    surfaceMethods->CreatePopup(surface, self->methods->Handle(self), false, false, false, true, true);
    return self;
}
