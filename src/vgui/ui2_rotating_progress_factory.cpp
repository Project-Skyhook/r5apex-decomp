// Source Engine vgui: RotatingProgressBar_Create implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    void** methods;
    byte reserved[0x60];
    void* handle;
    byte baseData[0x28];
    int flags;
    byte progressData[0x208];
    int textureId;
    char* textureName;
    u64 nameCapacity;
    int nameLength;
    float speed;
    byte tail[0x20];
};
static_assert(sizeof(Panel) == 0x2e0, "Rotating progress bar size");

struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;

extern "C" void InitProgressBar_1404D7C00(Panel*, Panel*, const char*);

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

struct Allocator
{
    struct Methods
    {
        void* first;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* g_RotatingProgressBarMethods_141388BD0[];
extern "C" void* CreateRotatingProgressBar_1404E1E00();
static bool g_MessagesRegistered_1696CCAF9;
static bool g_AnimationsRegistered_1696CCAFA;
static bool g_VariablesRegistered_1696CCAF8;
}

// @decomp va=0x1404e1e10 symbol=RotatingProgressBar_Create_1404E1E10 status=cleaned name=RotatingProgressBar_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* RotatingProgressBar_Create_1404E1E10()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2e0));
    if (self)
    {
        InitProgressBar_1404D7C00(self, nullptr, nullptr);
        self->methods = g_RotatingProgressBarMethods_141388BD0;

        if (!g_MessagesRegistered_1696CCAF9)
        {
            g_MessagesRegistered_1696CCAF9 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "RotatingProgressBar");
            entry->factory = CreateRotatingProgressBar_1404E1E00;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "ProgressBar");
        }

        if (!g_AnimationsRegistered_1696CCAFA)
        {
            g_AnimationsRegistered_1696CCAFA = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "RotatingProgressBar");
            entry->factory = CreateRotatingProgressBar_1404E1E00;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "ProgressBar");
        }

        if (!g_VariablesRegistered_1696CCAF8)
        {
            g_VariablesRegistered_1696CCAF8 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "RotatingProgressBar");
            entry->factory = CreateRotatingProgressBar_1404E1E00;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "ProgressBar");
        }

        VGui* gui = g_VGui_14D40B3C0;
        void* handle = self->handle;
        self->nameCapacity = 0;
        self->nameLength = 0;
        self->textureId = -1;
        self->textureName = nullptr;
        self->speed = 30.0f;
        gui->methods->AddTickSignal(gui, handle, 30);
        self->flags &= ~4;
        return self;
    }
    return nullptr;
}
