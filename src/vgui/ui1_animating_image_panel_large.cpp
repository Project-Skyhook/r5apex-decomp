// Source Engine vgui: AnimatingImagePanel_Init implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);

using Factory = void* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

#pragma pack(push, 4)
struct AnimationState
{
    int frame, nextFrame, frameTime;
    void** images;
    size_t capacity, growSize;
    int count;
    int reserved;
    void* image;
    bool stopped, scale, loop;
};
#pragma pack(pop)

struct VGui
{
    struct Methods
    {
        void* slots[21];
        void (*AddTickSignal)(VGui*, void*, int);
    }* methods;
};
static VGui* g_VGui_14D40B3C0;
extern "C" Panel::Methods g_AnimatingImagePanelMethods_14136CEE8;
extern "C" void* CreateAnimatingImagePanel_140483DC0();
static bool g_MessagesRegistered_1696CC618;
static bool g_AnimationsRegistered_1696CC61A;
static bool g_VariablesRegistered_1696CC619;
}

// @decomp va=0x140483e20 symbol=AnimatingImagePanel_Init_140483E20 status=cleaned name=AnimatingImagePanel_Init subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* AnimatingImagePanel_Init_140483E20(Panel* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = &g_AnimatingImagePanelMethods_14136CEE8;

    if (!g_MessagesRegistered_1696CC618)
    {
        g_MessagesRegistered_1696CC618 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "AnimatingImagePanel");
        entry->factory = CreateAnimatingImagePanel_140483DC0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC61A)
    {
        g_AnimationsRegistered_1696CC61A = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "AnimatingImagePanel");
        entry->factory = CreateAnimatingImagePanel_140483DC0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC619)
    {
        g_VariablesRegistered_1696CC619 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "AnimatingImagePanel");
        entry->factory = CreateAnimatingImagePanel_140483DC0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    auto& state = *reinterpret_cast<AnimationState*>(reinterpret_cast<byte*>(self) + 0x27c);
    state.images = nullptr;
    state.capacity = 0;
    state.growSize = 0;
    state.count = 0;
    auto handle = *reinterpret_cast<void**>(reinterpret_cast<byte*>(self) + 0x68);
    state.frame = 0;
    state.nextFrame = 0;
    state.frameTime = 100;
    state.image = nullptr;
    state.scale = false;
    state.loop = false;
    state.stopped = false;
    auto vgui = g_VGui_14D40B3C0;
    vgui->methods->AddTickSignal(vgui, handle, 0);
    return self;
}
