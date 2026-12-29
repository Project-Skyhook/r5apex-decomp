// Source Engine vgui: ScalableImagePanel_Create implementation.
#include "tier0/platform.h"

namespace
{
#pragma pack(push, 4)
struct Panel
{
    void** methods;
    byte baseData[0x274];
    u64 segments[2];
    int textureId;
    byte gap[8];
    const char* textureName;
    u64 textureNameLength;
    int tint;
    byte padding[4];
};
#pragma pack(pop)
static_assert(sizeof(Panel) == 0x2b0, "Scalable image panel size");

struct Surface
{
    struct Methods
    {
        void* reserved[52];
        int (*CreateTextureId)(Surface*, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;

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
extern "C" void* g_ScalableImagePanelMethods_141389458[];
extern "C" void* CreateScalableImagePanel_1404E28A0();
static bool g_MessagesRegistered_1696CCAFD;
static bool g_AnimationsRegistered_1696CCAFC;
static bool g_VariablesRegistered_1696CCAFB;
}

// @decomp va=0x1404e28b0 symbol=ScalableImagePanel_Create_1404E28B0 status=cleaned name=ScalableImagePanel_Create subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* ScalableImagePanel_Create_1404E28B0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Panel* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x2b0));
    if (self)
    {
        Panel_Init_1404C1920(self, nullptr, nullptr);
        self->methods = g_ScalableImagePanelMethods_141389458;

        if (!g_MessagesRegistered_1696CCAFD)
        {
            g_MessagesRegistered_1696CCAFD = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScalableImagePanel");
            entry->factory = CreateScalableImagePanel_1404E28A0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
        }

        if (!g_AnimationsRegistered_1696CCAFC)
        {
            g_AnimationsRegistered_1696CCAFC = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScalableImagePanel");
            entry->factory = CreateScalableImagePanel_1404E28A0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
        }

        if (!g_VariablesRegistered_1696CCAFB)
        {
            g_VariablesRegistered_1696CCAFB = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScalableImagePanel");
            entry->factory = CreateScalableImagePanel_1404E28A0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
        }

        Surface* surface = g_Surface_14D40B3B0;
        self->segments[0] = 0;
        self->segments[1] = 0;
        self->textureName = nullptr;
        self->textureNameLength = 0;
        const volatile int white = -1;
        self->tint = white;
        self->textureId = surface->methods->CreateTextureId(surface, false);
        return self;
    }
    return nullptr;
}
