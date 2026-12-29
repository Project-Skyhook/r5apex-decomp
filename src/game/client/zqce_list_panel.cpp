// Client UI: allocates and initializes the community list panel.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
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

struct Methods
{
    void* (*GetVPanel)(void*);
    void* reserved[89];
    void (*SetScheme)(void*, int);
};
struct VGui
{
    struct Methods
    {
        void* reserved[21];
        void (*AddTickSignal)(VGui*, void*, int);
        void* pad[13];
        u16 (*AllocateHandle)(VGui*, void*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
struct Panel
{
    Methods* volatile methods;
    byte pad[0x90];
    int flags;
    byte data[0x6c];
    byte options;
    byte reserved[0x31a];
    volatile bool initialized;
    byte more[32];
    int selected;
};
extern "C" void ListPanel_Init_1404AED40(Panel*, void*, const char*);
extern "C" Methods g_Methods_141489D80;
extern "C" void* Create_140930C00();
static bool g_MessagesRegistered_1696E97E9;
static bool g_AnimationsRegistered_1696E97EA;
static bool g_VariablesRegistered_1696E97EB;

static FORCEINLINE void Customize(Panel* __restrict self)
{
    self->initialized = false;
    self->selected = -1;
    auto* gui = g_VGui_14D40B3C0;
    auto* methods = gui->methods;
    methods->AddTickSignal(gui, self->methods->GetVPanel(self), 100);
    self->flags |= 0x10000;
    self->options |= 8;
}
}

// @decomp va=0x140930eb0 symbol=CommunityList_Create_140930EB0 status=cleaned name=CommunityList_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* CommunityList_Create_140930EB0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x448));
    if (self)
    {
        ListPanel_Init_1404AED40(self, nullptr, nullptr);
        self->methods = &g_Methods_141489D80;
        if (!g_MessagesRegistered_1696E97E9)
        {
            g_MessagesRegistered_1696E97E9 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CCommunityList");
            entry->factory = Create_140930C00;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::ListPanel");
        }

        if (!g_AnimationsRegistered_1696E97EA)
        {
            g_AnimationsRegistered_1696E97EA = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CCommunityList");
            entry->factory = Create_140930C00;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::ListPanel");
        }

        if (!g_VariablesRegistered_1696E97EB)
        {
            g_VariablesRegistered_1696E97EB = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CCommunityList");
            entry->factory = Create_140930C00;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::ListPanel");
        }

        Customize(self);
        return self;
    }
    return nullptr;
}

