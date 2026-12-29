#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DropDownMenu_Create.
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
    byte data2[0x1cf];
    void* button;
    void* item;
    void* menu;
    char name[260];
    bool enabled;
    bool selected;
    void* listener;
};
extern "C" void EditablePanel_Init_14049E5B0(Panel*, void*, const char*);
extern "C" void Enable_1404CDFD0(Panel*, bool);
extern "C" Methods g_Methods_141483838;
extern "C" void* Create_14093A870();
static bool g_MessagesRegistered_1696E99D0;
static bool g_AnimationsRegistered_1696E98CD;
static bool g_VariablesRegistered_1696E9B82;
}

// @decomp va=0x14093a880 symbol=DropDownMenu_Create_14093A880 status=cleaned name=DropDownMenu_Create subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* DropDownMenu_Create_14093A880()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<Panel*>(g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x400));
    if (self)
    {
        EditablePanel_Init_14049E5B0(self, nullptr, nullptr);
        self->methods = &g_Methods_141483838;
        if (!g_MessagesRegistered_1696E99D0)
        {
            g_MessagesRegistered_1696E99D0 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "DropDownMenu");
            entry->factory = Create_14093A870;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
        }

        if (!g_AnimationsRegistered_1696E98CD)
        {
            g_AnimationsRegistered_1696E98CD = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "DropDownMenu");
            entry->factory = Create_14093A870;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
        }

        if (!g_VariablesRegistered_1696E9B82)
        {
            g_VariablesRegistered_1696E9B82 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "DropDownMenu");
            entry->factory = Create_14093A870;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
        }

        Enable_1404CDFD0(self, true);
        self->button = nullptr;
        self->menu = nullptr;
        self->item = nullptr;
        self->name[0] = 0;
        self->options |= 8;
        self->listener = nullptr;
        self->enabled = true;
        self->selected = false;
        return self;
    }
    return nullptr;
}
