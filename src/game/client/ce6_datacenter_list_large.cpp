#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DatacenterListPanel_Create.
// ---------------------------------------------------------------------------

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
    Methods* methods;
    byte pad[0x90];
    int flags;
    byte data[0x6c];
    byte options;
    byte reserved[0x31f];
    void* entries;
};
extern "C" void ListPanel_Init_1404AED40(Panel*, void*, const char*);
struct SchemeManager
{
    struct Methods
    {
        void* reserved[5];
        int (*GetScheme)(SchemeManager*, const char*);
    }* methods;
};
extern "C" SchemeManager* g_Scheme_14D40B3A8;
extern "C" Methods g_Methods_14148C228;
extern "C" void* Create_14092DAD0();
static bool g_MessagesRegistered_1696E97FC;
static bool g_AnimationsRegistered_1696E9B5B;
static bool g_VariablesRegistered_1696E9B84;
}

// @decomp va=0x14092dae0 symbol=DatacenterListPanel_Create_14092DAE0 status=cleaned name=DatacenterListPanel_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* DatacenterListPanel_Create_14092DAE0()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x430));
    if (self)
    {
        ListPanel_Init_1404AED40(self, nullptr, nullptr);
        self->methods = &g_Methods_14148C228;
        if (!g_MessagesRegistered_1696E97FC)
        {
            g_MessagesRegistered_1696E97FC = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CDatacenterListPanel");
            entry->factory = Create_14092DAD0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::ListPanel");
        }

        if (!g_AnimationsRegistered_1696E9B5B)
        {
            g_AnimationsRegistered_1696E9B5B = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CDatacenterListPanel");
            entry->factory = Create_14092DAD0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::ListPanel");
        }

        if (!g_VariablesRegistered_1696E9B84)
        {
            g_VariablesRegistered_1696E9B84 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CDatacenterListPanel");
            entry->factory = Create_14092DAD0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::ListPanel");
        }

        auto* scheme = g_Scheme_14D40B3A8;
        self->entries = nullptr;
        if (scheme->methods->GetScheme(scheme, "basemodui_scheme"))
        {
            auto* methods = self->methods;
            methods->SetScheme(self, g_Scheme_14D40B3A8->methods->GetScheme(g_Scheme_14D40B3A8, "basemodui_scheme"));
        }
        self->options |= 8;
        return self;
    }
    return nullptr;
}
