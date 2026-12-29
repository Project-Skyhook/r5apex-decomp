// Weapons and combat: constructs and initializes a ScriptMenu panel.
#include <intrin.h>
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

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 5 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Panel
{
    struct Methods
    {
        void* slots[0x130 / 8];
        void (*Show)(Panel*, bool);
    }* methods;
};
struct ScriptMenu
{
    struct Methods
    {
        void* slots[0x8a0 / 8];
        void (*SetMovable)(ScriptMenu*, bool);
        void (*SetSizeable)(ScriptMenu*, bool);
        void (*SetCloseButton)(ScriptMenu*, bool);
        void* reserved;
        void (*SetTitleBar)(ScriptMenu*, bool);
    }* methods;
    byte pad[0x104 - 8];
    int scheme;
    byte flags;
    byte pad2[0x348 - 0x109];
    Panel* panels[5];
    byte pad3[0x39c - 0x370];
    byte options;
    byte pad4[0x3b8 - 0x39d];
    s64 invalid1;
    s64 reserved;
    s64 invalid2;
    byte pad5;
    bool active;
    volatile int state;
    void (*callback)();
    void* data;
    u64 size, count;
    int index, selected;
    void* extra;
};
struct Surface
{
    struct Methods
    {
        void* slots[0xd0 / 8];
        int (*GetScheme)(Surface*);
    }* methods;
};
extern "C" void Frame_Init_1404A3B70(ScriptMenu*, void*, const char*, bool, bool);
extern "C" void Keyboard_1402A1790();
extern "C" void Callback_140A23D60();
extern "C" void Invalidate_1404CDFD0(ScriptMenu*, bool);
extern "C" void Layout_1404A4D60(ScriptMenu*);
static bool g_Keyboard_1696F11D3;
extern "C" Surface* g_Surface_14D4DCFE8;
extern "C" ScriptMenu::Methods g_Methods_1414B2A70;
extern "C" const char* ClassName_140A23D50();
static bool g_MessagesRegistered_1696F11D1;
static bool g_AnimationsRegistered_1696F11D0;
static bool g_VariablesRegistered_1696F11D2;
}

// @decomp va=0x140a23da0 symbol=ScriptMenu_Init_140A23DA0 status=cleaned name=ScriptMenu_Init subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE ScriptMenu* ScriptMenu_Init_140A23DA0(ScriptMenu* self, void* parent, const char* name)
{
    Frame_Init_1404A3B70(self, parent, name, true, false);
    self->methods = &g_Methods_1414B2A70;
    if (!g_MessagesRegistered_1696F11D1)
    {
        g_MessagesRegistered_1696F11D1 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScriptMenu");
        entry->className = ClassName_140A23D50;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Frame");
    }

    if (!g_AnimationsRegistered_1696F11D0)
    {
        g_AnimationsRegistered_1696F11D0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScriptMenu");
        entry->className = ClassName_140A23D50;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Frame");
    }

    if (!g_VariablesRegistered_1696F11D2)
    {
        g_VariablesRegistered_1696F11D2 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScriptMenu");
        entry->className = ClassName_140A23D50;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Frame");
    }

    Install(g_Keyboard_1696F11D3, "ScriptMenu", "TextboxConsoleKeyboard", Keyboard_1402A1790, "panel");
    Surface* surface = g_Surface_14D4DCFE8;
    self->active = false;
    self->callback = nullptr;
    self->data = nullptr;
    self->size = 0;
    self->count = 0;
    self->index = 0xffff;
    self->selected = -1;
    self->extra = nullptr;
    int scheme = surface->methods->GetScheme(surface);
    if (scheme != self->scheme)
    {
        self->scheme = scheme;
        _ReadWriteBarrier();
    }
    Invalidate_1404CDFD0(self, true);
    self->flags |= 8;
    self->options &= ~0x20;
    self->methods->SetMovable(self, false);
    self->methods->SetSizeable(self, false);
    self->methods->SetCloseButton(self, false);
    self->methods->SetTitleBar(self, false);
    Panel* panel = self->panels[3];
    self->options &= ~2;
    panel->methods->Show(panel, false);
    self->panels[0]->methods->Show(self->panels[0], false);
    self->panels[1]->methods->Show(self->panels[1], false);
    self->panels[4]->methods->Show(self->panels[4], false);
    self->panels[2]->methods->Show(self->panels[2], false);
    self->options &= ~1;
    Layout_1404A4D60(self);
    self->invalid1 = -1;
    self->invalid2 = -1;
    if (!self->callback)
        self->callback = Callback_140A23D60;
    self->state = 0;
    return self;
}



