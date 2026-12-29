#include <intrin.h>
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
extern "C" void* MessageMapManager_1404D4770();
extern "C" Messages* MessageMap_Find_1404D4190(void*, const char*);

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
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" Variables* VariableMap_Find_1404D4540(void*, const char*);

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
    byte reserved[12];
};

extern "C" int UtlVec96_AddToTail(void*, PanelMessage*);

static FORCEINLINE void Install(PanelMessage& message, bool& installed, const char* event, void (*handler)(), int type, const char* key)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw;
    raw.callback = handler;
    raw.adjustment = 0;
    raw.vbptrOffset = 0;
    raw.vbaseOffset = 0;
    auto* map = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "MenuBar");
    message.name = event;
    message.method = raw;
    message.count = type ? 1 : 0;
    message.type1 = type;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    UtlVec96_AddToTail(map, &message);
}

struct MenuBar
{
    void** methods;
    byte panel[0x278];
    void* buttons;
    s64 capacity, growSize;
    int count, reserved, active;
};
extern "C" void Panel_Init_1404C1920(MenuBar*, void*, const char*);
extern "C" void MenuClose_1404BB480();
extern "C" void CursorEnteredMenuButton_1404BB48C();
extern "C" bool g_MenuCloseRegistered_1696CC8A8;
extern "C" bool g_CursorEnteredMenuButtonRegistered_1696CC8B1;
extern "C" void* g_Methods_14137EC10[];
extern "C" void* Create_1404BA870();
static bool g_MessagesRegistered_1696CC8B0;
extern "C" bool g_AnimationsRegistered_1696CC89D;
extern "C" bool g_VariablesRegistered_1696CC89C;
}

// @decomp va=0x1404ba8d0 symbol=InitMenuBar_1404BA8D0 status=cleaned name=MenuBar::MenuBar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE MenuBar* InitMenuBar_1404BA8D0(MenuBar* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = g_Methods_14137EC10;
    if (!g_MessagesRegistered_1696CC8B0)
    {
        g_MessagesRegistered_1696CC8B0 = true;
        auto entry = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "MenuBar");
        entry->factory = Create_1404BA870;
        entry->base = MessageMap_Find_1404D4190(MessageMapManager_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CC89D)
    {
        g_AnimationsRegistered_1696CC89D = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "MenuBar");
        entry->factory = Create_1404BA870;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CC89C)
    {
        g_VariablesRegistered_1696CC89C = true;
        auto entry = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "MenuBar");
        entry->factory = Create_1404BA870;
        entry->base = VariableMap_Find_1404D4540(KeyBindingMapManager_1404D4800(), "Panel");
    }

    PanelMessage message;
    Install(message, g_MenuCloseRegistered_1696CC8A8, "MenuClose", MenuClose_1404BB480, 0, nullptr);
    Install(message, g_CursorEnteredMenuButtonRegistered_1696CC8B1, "CursorEnteredMenuButton", CursorEnteredMenuButton_1404BB48C, 3, "VPanel");
    self->buttons = nullptr;
    static_cast<volatile MenuBar*>(self)->capacity = 0;
    self->growSize = 0;
    self->count = 0;
    self->active = 0;
    return self;
}
