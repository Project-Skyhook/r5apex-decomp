// VGUI: constructs a vgui::MenuButton control and registers its default handlers.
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
extern "C" void AddActionSignalTarget_1404C8680(void*, void*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* panel, const char* event, void (*handler)(), int type = 0)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    message.name = event;
    message.method = raw;
    message.count = type ? 1 : 0;
    message.type1 = type;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct MenuButton;
struct Icon;
struct IconMethods
{
    void* pad[6];
    void (*release)(Icon*, int);
};
struct Icon { IconMethods* methods; };
struct Methods
{
    void* pad[0x850/8];
    void (*update)(MenuButton*);
};
struct MenuButton
{
    Methods* methods;
    byte pad[0x318];
    unsigned short flags;
    byte pad2[14];
    volatile int activation;
    byte pad3[0x13c];
    void* menu;
    int direction, offset;
    byte style;
    byte pad4[7];
    Icon* icon;
    int imageIndex;
};
extern "C" Methods g_Methods_14137F3D8;
extern "C" const char* ClassName_1404BB5A0();
static bool g_MessagesRegistered_1696CC8B8;
static bool g_AnimationsRegistered_1696CC8E0;
static bool g_VariablesRegistered_1696CC8C8;
extern "C" void Button_Init_140496FF0(MenuButton*, void*, const char*, const char*, void*, const char*);
extern "C" void MenuClose_14049E22C();
extern "C" void KillFocus_1404BC2E8();
static bool g_MenuClose_1696CC8C9;
static bool g_KillFocus_1696CC8D0;
}

// @decomp va=0x1404bb600 symbol=MenuButton_Init_1404BB600 status=cleaned name=MenuButton::MenuButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuButton* MenuButton_Init_1404BB600(MenuButton* self, void* parent, const char* name, const char* text)
{
    Button_Init_140496FF0(self, parent, name, text, nullptr, nullptr);
    self->methods = &g_Methods_14137F3D8;
    if (!g_MessagesRegistered_1696CC8B8)
    {
        g_MessagesRegistered_1696CC8B8 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "MenuButton");
        entry->className = ClassName_1404BB5A0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Button");
    }

    if (!g_AnimationsRegistered_1696CC8E0)
    {
        g_AnimationsRegistered_1696CC8E0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "MenuButton");
        entry->className = ClassName_1404BB5A0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Button");
    }

    if (!g_VariablesRegistered_1696CC8C8)
    {
        g_VariablesRegistered_1696CC8C8 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "MenuButton");
        entry->className = ClassName_1404BB5A0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Button");
    }

    PanelMessage message;
    Install(message, g_MenuClose_1696CC8C9, "MenuButton", "MenuClose", MenuClose_14049E22C);
    Install(message, g_KillFocus_1696CC8D0, "MenuButton", "KillFocus", KillFocus_1404BC2E8, 7);
    self->menu = nullptr;
    self->direction = 3;
    self->offset = 0;
    self->icon = nullptr;
    self->imageIndex = -1;
    bool wasEnabled = (self->style & 1) != 0;
    self->style &= ~1;
    if (wasEnabled)
    {
        self->methods->update(self);
        if (self->icon)
            self->icon->methods->release(self->icon, 1);
        self->icon = nullptr;
        self->imageIndex = -1;
    }
    self->flags &= ~16;
    self->activation = 1;
    return self;
}
