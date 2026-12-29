#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[47];
        void (*SetParent)(Panel*, void*);
    }* methods;
    byte base[0x90];
    int flags;
    byte gap[0x280 - 0x9c];
};
struct CHudTrain
{
    struct Methods { void* head; }* methods;
    bool registered;
    int flags;
    int handle;
    const char* name;
    u16 index;
    void* inputs[3];
    int count;
    void* metadata;
    Panel panel;
};
struct UI
{
    struct Methods
    {
        void* pad[9];
        Panel* (*GetRoot)(UI*);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" UI* UI_167F508D8;
extern "C" void PanelInit_1404C1920(Panel*, void*, const char*);
extern "C" CHudTrain::Methods Base_1413FEDD0;
extern "C" Panel::Methods Panel_141428AE8;
static_assert(sizeof(CHudTrain)==0x2d0, "train panel size");
extern "C" CHudTrain::Methods Methods_14142B0E8;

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

extern "C" const char* TrainName_140747BA0();
static bool g_MessagesRegistered_1696E26EE;
static bool g_AnimationsRegistered_1696E321A;
static bool g_VariablesRegistered_1696E3218;
}

// @decomp va=0x140747bb0 symbol=ConstructCHudTrain_140747BB0 status=cleaned name=CHudTrain_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CHudTrain* ConstructCHudTrain_140747BB0()
{
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<CHudTrain*>(Memory_14D40B538->Alloc(sizeof(CHudTrain)));
    Clear_14119FFD0(self, 0, sizeof(*self));
    if (self)
    {
        auto* obj = reinterpret_cast<decltype(self)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        self->methods = &Base_1413FEDD0;
        self->inputs[0] = nullptr;
        self->inputs[1] = nullptr;
        self->inputs[2] = nullptr;
        self->count = 0;
        obj->metadata = nullptr;
        obj->registered = false;
        obj->flags = 0;
        obj->name = "CHudTrain";
        obj->handle = -1;
        obj->index = 0;
        PanelInit_1404C1920(&self->panel, nullptr, "HudTrain");
        self->methods = &Methods_14142B0E8;
        self->panel.methods = &Panel_141428AE8;

        if (!g_MessagesRegistered_1696E26EE)
        {
            g_MessagesRegistered_1696E26EE = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudTrain");
            entry->className = TrainName_140747BA0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
        }

        if (!g_AnimationsRegistered_1696E321A)
        {
            g_AnimationsRegistered_1696E321A = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudTrain");
            entry->className = TrainName_140747BA0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
        }

        if (!g_VariablesRegistered_1696E3218)
        {
            g_VariablesRegistered_1696E3218 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudTrain");
            entry->className = TrainName_140747BA0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
        }

        auto* root = UI_167F508D8->methods->GetRoot(UI_167F508D8);
        auto* handlers = self->panel.methods;
        if (root)
            handlers->SetParent(&self->panel, root->methods->Handle(root));
        else
            handlers->SetParent(&self->panel, nullptr);
        self->flags = 0x10;
        return self;
    }
    return nullptr;
}
