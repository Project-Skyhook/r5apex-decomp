#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[47];
        void (*SetParent)(Panel*, void*);
        void* gap[41];
        void (*SetScheme)(Panel*, int);
    }* methods;
    byte base[0x90];
    int flags;
    byte gap[0x280 - 0x9c];
};
struct CHudSubtitles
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
    byte pad[0x328 - 0x2d0];
    void* data;
    bool visible;
};
struct UI
{
    struct Methods
    {
        void* pad[9];
        Panel* (*GetRoot)(UI*);
    }* methods;
};
struct Manager
{
    struct Methods
    {
        void* slots[2];
        void (*SetPos)(Manager*, void*, int, int);
        void* unused[8];
        void (*SetSize)(Manager*, void*, int, int);
    }* methods;
};
extern "C" Manager* Manager_14D40B358;
extern "C" UI* UI_167F508D8;
extern "C" void PanelInit_14049E5B0(Panel*, void*, const char*);
extern "C" void Enable_1404CDFD0(Panel*, bool);
extern "C" CHudSubtitles::Methods Base_1413FEDD0;
extern "C" Panel::Methods Panel_1413F71D0;
static_assert(offsetof(CHudSubtitles, data)==0x328, "caption panel size");

union ParentOrSize { void* parent; int height; };
struct Surface
{
    struct Methods
    {
        void* pad[53];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
struct Schemes
{
    struct Methods
    {
        void* pad[5];
        int (*Find)(Schemes*, const char*);
    }* methods;
};
extern "C" Surface* Surface_14D40B3B0;
extern "C" Schemes* Schemes_14D40B3A8;

extern "C" CHudSubtitles::Methods Methods_1413FEAE8;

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

extern "C" const char* SubtitlesName_1406FA560();
static bool g_MessagesRegistered_1696DE49C;
static bool g_AnimationsRegistered_1696DE101;
static bool g_VariablesRegistered_1696DDC32;
}

// @decomp va=0x1406fa5d0 symbol=ConstructCHudSubtitles_1406FA5D0 status=cleaned name=CHudSubtitles_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CHudSubtitles* ConstructCHudSubtitles_1406FA5D0(CHudSubtitles* self, ParentOrSize owner)
{
    self->methods = &Base_1413FEDD0;
    self->inputs[0] = nullptr;
    self->inputs[1] = nullptr;
    self->inputs[2] = nullptr;
    self->count = 0;
    self->metadata = nullptr;
    self->registered = false;
    self->flags = 0;
    self->name = "CHudSubtitles";
    self->handle = -1;
    self->index = 0;
    PanelInit_14049E5B0(&self->panel, nullptr, "HudSubtitles");
    self->methods = &Methods_1413FEAE8;
    self->panel.methods = &Panel_1413F71D0;

    if (!g_MessagesRegistered_1696DE49C)
    {
        g_MessagesRegistered_1696DE49C = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudSubtitles");
        entry->className = SubtitlesName_1406FA560;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::EditablePanel");
    }

    if (!g_AnimationsRegistered_1696DE101)
    {
        g_AnimationsRegistered_1696DE101 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudSubtitles");
        entry->className = SubtitlesName_1406FA560;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::EditablePanel");
    }

    if (!g_VariablesRegistered_1696DDC32)
    {
        g_VariablesRegistered_1696DDC32 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudSubtitles");
        entry->className = SubtitlesName_1406FA560;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::EditablePanel");
    }

    union { Manager* manager; Panel* root; };
    root = UI_167F508D8->methods->GetRoot(UI_167F508D8);
    union { Manager::Methods* methods; Panel::Methods* handlers; };
    handlers = self->panel.methods;
    if (root)
        handlers->SetParent(&self->panel, root->methods->Handle(root));
    else
        handlers->SetParent(&self->panel, nullptr);
    if (Schemes_14D40B3A8->methods->Find(Schemes_14D40B3A8, "basemodui_scheme"))
        self->panel.methods->SetScheme(&self->panel, Schemes_14D40B3A8->methods->Find(Schemes_14D40B3A8, "basemodui_scheme"));
    Enable_1404CDFD0(&self->panel, true);
    int width;
    int& height = owner.height;
    Surface_14D40B3B0->methods->GetScreenSize(Surface_14D40B3B0, width, height);
    manager = Manager_14D40B358;
    manager->methods->SetPos(manager, self->panel.methods->Handle(&self->panel), 0, 0);
    manager = Manager_14D40B358;
    methods = manager->methods;
    int h = height;
    int w = width;
    methods->SetSize(manager, self->panel.methods->Handle(&self->panel), w, h);
    self->data = nullptr;
    self->visible = false;
    return self;
}
