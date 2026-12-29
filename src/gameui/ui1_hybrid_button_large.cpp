// Source Engine gameui: BaseModHybridButton_Init implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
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

struct Handler
{
    void (*invoke)();
    int offset, index, delta;
};
struct Message
{
    const char* name;
    int symbol;
    Handler handler;
    int count;
    int type;
    const char* argument;
    int argumentSymbol;
    int padding;
    const char* argument2;
    size_t argumentSymbol2;
    int type2;
};
extern "C" void OnSiblingOpened_140496C54();
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
extern "C" void* Button_Init_140496FF0(void*, void*, const char*, const char*, void*, const char*);
extern "C" void Configure_140944B10(Panel*);
static bool g_SiblingRegistered_1696E9B08;

struct Item
{
    void* data;
    size_t capacity, growSize, count;
};

struct HybridButton : Panel
{
    byte reserved0[0x224];
    int id;
    byte reserved1[0x18];
    volatile unsigned color;
    unsigned colors[8];
    unsigned state;
    byte reserved2;
    byte flags2[4];
    byte reserved3[0x33];
    Item text;
    void* reserved4;
    void* entries;
    size_t capacity, growSize;
    int count;
    Item items[10];
};
extern "C" Panel::Methods g_BaseModHybridButtonMethods_141488110;
extern "C" void* CreateBaseModHybridButton_140926CE0();
static bool g_MessagesRegistered_1696E97FD;
static bool g_AnimationsRegistered_1696E9BC0;
static bool g_VariablesRegistered_1696E9B75;
}

// @decomp va=0x140944860 symbol=BaseModHybridButton_Init_140944860 status=cleaned name=BaseModHybridButton_Init subsys=hud_and_rui
extern "C" DECOMP_NOINLINE HybridButton* BaseModHybridButton_Init_140944860(HybridButton* self, Panel* parent, const char* name, const char* text)
{
    Button_Init_140496FF0(self, parent, name, text, nullptr, nullptr);
    self->methods = &g_BaseModHybridButtonMethods_141488110;

    if (!g_MessagesRegistered_1696E97FD)
    {
        g_MessagesRegistered_1696E97FD = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "BaseModHybridButton");
        entry->factory = CreateBaseModHybridButton_140926CE0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Button");
    }

    if (!g_AnimationsRegistered_1696E9BC0)
    {
        g_AnimationsRegistered_1696E9BC0 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "BaseModHybridButton");
        entry->factory = CreateBaseModHybridButton_140926CE0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Button");
    }

    if (!g_VariablesRegistered_1696E9B75)
    {
        g_VariablesRegistered_1696E9B75 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "BaseModHybridButton");
        entry->factory = CreateBaseModHybridButton_140926CE0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Button");
    }

    if (!g_SiblingRegistered_1696E9B08)
    {
        g_SiblingRegistered_1696E9B08 = true;
        Handler handler = { OnSiblingOpened_140496C54, 0, 0, 0 };
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "BaseModHybridButton");
        alignas(16) Message msg;
        msg.name = "OnSiblingHybridButtonOpened";
        msg.handler = handler;
        msg.count = 0;
        msg.type = 0;
        msg.argument = nullptr;
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }

    self->id = -1;
    self->color = 0;
    self->colors[0] = 0;
    self->colors[1] = 0;
    self->colors[2] = 0;
    self->colors[3] = 0;
    self->colors[4] = 0;
    self->colors[5] = 0;
    self->colors[6] = 0;
    self->colors[7] = 0;
    self->state = 0;
    self->flags2[0] = false;
    self->flags2[1] = false;
    self->flags2[2] = false;
    self->flags2[3] = false;
    self->text.data = nullptr;
    self->text.capacity = 0;
    self->text.growSize = 0;
    self->text.count = 0;
    self->entries = nullptr;
    self->capacity = 0;
    self->growSize = 0;
    self->count = 0;
    Item* item = self->items;
    size_t remaining = _mm_cvtsi128_si64(_mm_cvtsi64_si128(10));
    do
    {
        item->data = nullptr;
        item->capacity = 0;
        item->growSize = 0;
        item->count = 0;
        ++item;
    } while (--remaining);
    Configure_140944B10(self);
    return self;
}



