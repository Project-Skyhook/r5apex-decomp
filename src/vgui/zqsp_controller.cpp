#include "tier0/platform.h"

namespace
{
struct List
{
    void* memory;
    u64 capacity;
    void* data;
    int count;
};
struct AnimationController
{
    struct Methods
    {
        void* (*Handle)(AnimationController*);
    }* methods;
    byte base[0x27b-8];
    bool active;
    int state;
    List lists[3];
    u16 names[8];
    List sequences;
    void* target;
    int start[2], end[2];
};
struct Manager
{
    struct Methods
    {
        void* pad[30];
        void (*SetVisible)(Manager*, void*, bool);
    }* methods;
};
static_assert(offsetof(AnimationController, names)==0x2e0, "property names");
extern "C" Manager* Manager_14D40B358;
extern "C" void PanelInit_1404C1920(AnimationController*, void*, const char*);
extern "C" void Enable_1404CDFD0(AnimationController*, bool);
extern "C" byte Symbols_141F0A400[];
extern "C" u16* Intern_140480280(void*, u16*, const char*);

static FORCEINLINE void Reset(List& list)
{
    list.memory = nullptr;
    list.capacity = 0;
    list.data = nullptr;
    list.count = 0;
}
extern "C" AnimationController::Methods Methods_14136D7F8;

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

extern "C" const char* AnimationControllerName_140484790();
static bool g_MessagesRegistered_1696CC668;
static bool g_AnimationsRegistered_1696CC650;
static bool g_VariablesRegistered_1696CC678;
}

// @decomp va=0x140484830 symbol=ConstructAnimationController_140484830 status=cleaned name=AnimationController_Ctor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE AnimationController* ConstructAnimationController_140484830(AnimationController* self, void* parent)
{
    PanelInit_1404C1920(self, parent, nullptr);
    self->methods = &Methods_14136D7F8;

    if (!g_MessagesRegistered_1696CC668)
    {
        g_MessagesRegistered_1696CC668 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "AnimationController");
        entry->className = AnimationControllerName_140484790;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC650)
    {
        g_AnimationsRegistered_1696CC650 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "AnimationController");
        entry->className = AnimationControllerName_140484790;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    union { Variables* entry; Manager* manager; };
    if (!g_VariablesRegistered_1696CC678)
    {
        g_VariablesRegistered_1696CC678 = true;
        entry = FindVariables_1404D4540(GetVariables_1404D4800(), "AnimationController");
        entry->className = AnimationControllerName_140484790;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    manager = Manager_14D40B358;
    Reset(self->lists[0]);
    Reset(self->lists[1]);
    Reset(self->lists[2]);
    Reset(self->sequences);
    self->target = nullptr;
    self->start[0] = -1;
    self->start[1] = -1;
    self->end[0] = -1;
    self->end[1] = -1;
    self->active = false;
    manager->methods->SetVisible(manager, self->methods->Handle(self), false);
    Enable_1404CDFD0(self, true);

    u16 id;
    self->names[0] = *Intern_140480280(Symbols_141F0A400, &id, "position");
    self->names[1] = *Intern_140480280(Symbols_141F0A400, &id, "size");
    self->names[2] = *Intern_140480280(Symbols_141F0A400, &id, "fgcolor");
    self->names[3] = *Intern_140480280(Symbols_141F0A400, &id, "bgcolor");
    self->names[4] = *Intern_140480280(Symbols_141F0A400, &id, "xpos");
    self->names[5] = *Intern_140480280(Symbols_141F0A400, &id, "ypos");
    self->names[6] = *Intern_140480280(Symbols_141F0A400, &id, "wide");
    self->names[7] = *Intern_140480280(Symbols_141F0A400, &id, "tall");
    self->state = 0;
    return self;
}

