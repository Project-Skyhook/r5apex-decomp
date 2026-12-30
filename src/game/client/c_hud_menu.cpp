#include <stddef.h>
#include <string.h>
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

struct AnimatedProperty
{
    const char* key;
    const char* field;
    const char* type;
    const char* initial;
    bool proportional;
    void (*accessor)();
};
extern "C" void AddProperty_1404A8040(Animations*, AnimatedProperty*);

static FORCEINLINE void Register(bool& registered, const char* key, const char* field,
                                 const char* type, const char* initial, void (*accessor)())
{
    if (registered)
        return;
    registered = true;
    auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudMenu");
    AnimatedProperty property;
    property.key = key;
    property.field = field;
    property.type = type;
    property.initial = initial;
    property.proportional = false;
    property.accessor = accessor;
    AddProperty_1404A8040(map, &property);
}

struct Panel
{
    struct Methods
    {
        void* (*GetHandle)(Panel*);
        void* reserved[47];
        void (*SetParent)(Panel*, void*);
    } const* methods;
};

struct ClientMode
{
    struct Methods
    {
        void* reserved[9];
        Panel* (*GetViewport)(ClientMode*);
    } const* methods;
};

// Animated colors have a one-byte gap between their packed values.
#pragma pack(push, 1)
struct Menu
{
    void** methods;
    bool active;
    byte pad09[3];
    int hideBits;
    int index;
    int pad14;
    const char* name;
    short state;
    byte pad22[6];
    void* storage;
    s64 capacity, grow;
    int count;
    int pad44;
    void* owner;
    Panel panel;
    byte reserved[0x2d0 - 0x58];
    void* entries;
    s64 allocated, increment;
    int size;
    byte gap[0x308 - 0x2ec];
    int selected;
    byte fields[0x355 - 0x30c];
    u32 menuColor;
    byte pad;
    u32 itemColor;
    byte pad2;
    u32 boxColor;
};
#pragma pack(pop)

static_assert(offsetof(Menu, panel) == 0x50, "HUD panel offset");
static_assert(offsetof(Menu, boxColor) == 0x35f, "Menu color offset");

extern "C" void Panel_Init_1404C1920(Panel*, void*, const char*);
extern "C" ClientMode* g_Client_167F508D8;
extern "C" void* g_HudMethods_1413FEDD0[];
extern "C" void* g_Methods_141426BE8[];
extern "C" const Panel::Methods g_PanelMethods_14142B3B8;
extern "C" const char* ClassName_140723E90();
static bool g_MessagesRegistered_1696E2CC0;
static bool g_AnimationsRegistered_1696E320A;
static bool g_VariablesRegistered_1696E2C85;
extern "C" void AccessOpenCloseTime_140723EA0();
static bool g_OpenCloseTime_1696E2C81;
extern "C" void AccessBlur_140723EC0();
static bool g_Blur_1696E2C83;
extern "C" void AccessTextScane_140723EE0();
static bool g_TextScane_1696E26D0;
extern "C" void AccessAlpha_140723F00();
static bool g_Alpha_1696E321B;
extern "C" void AccessSelectionAlpha_140723F20();
static bool g_SelectionAlpha_1696E3219;
extern "C" void AccessTextFont_140723F40();
static bool g_TextFont_1696E26ED;
extern "C" void AccessItemFont_140723F60();
static bool g_ItemFont_1696E2C8C;
extern "C" void AccessItemFontPulsing_140723F80();
static bool g_ItemFontPulsing_1696E26E6;
extern "C" void AccessMenuColor_140723FA0();
static bool g_MenuColor_1696E26D1;
extern "C" void AccessMenuItemColor_140723FC0();
static bool g_MenuItemColor_1696E31F8;
extern "C" void AccessMenuBoxColor_140723FE0();
static bool g_MenuBoxColor_1696E2CC3;
}

// @decomp va=0x1407240a0 symbol=CHudMenu_Init_1407240A0 status=cleaned name=CHudMenu::CHudMenu subsys=client_entities
extern "C" DECOMP_NOINLINE Menu* CHudMenu_Init_1407240A0(Menu* __restrict self)
{
    self->methods = g_HudMethods_1413FEDD0;
    self->storage = nullptr;
    self->capacity = 0;
    self->grow = 0;
    self->count = 0;
    self->owner = nullptr;
    self->active = false;
    self->hideBits = 0;
    self->name = "CHudMenu";
    memset(&self->index, 0xff, sizeof(self->index));
    self->state = 0;
    Panel_Init_1404C1920(&self->panel, nullptr, "HudMenu");
    self->methods = g_Methods_141426BE8;
    self->panel.methods = &g_PanelMethods_14142B3B8;
    if (!g_MessagesRegistered_1696E2CC0)
    {
        g_MessagesRegistered_1696E2CC0 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudMenu");
        entry->className = ClassName_140723E90;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
    }

    if (!g_AnimationsRegistered_1696E320A)
    {
        g_AnimationsRegistered_1696E320A = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudMenu");
        entry->className = ClassName_140723E90;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
    }

    if (!g_VariablesRegistered_1696E2C85)
    {
        g_VariablesRegistered_1696E2C85 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudMenu");
        entry->className = ClassName_140723E90;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
    }

    self->entries = nullptr;
    self->allocated = 0;
    self->increment = 0;
    self->size = 0;

    Register(g_OpenCloseTime_1696E2C81, "OpenCloseTime", "m_flOpenCloseTime", "float", "1", AccessOpenCloseTime_140723EA0);
    Register(g_Blur_1696E2C83, "Blur", "m_flBlur", "float", "0", AccessBlur_140723EC0);
    Register(g_TextScane_1696E26D0, "TextScane", "m_flTextScan", "float", "1", AccessTextScane_140723EE0);
    Register(g_Alpha_1696E321B, "Alpha", "m_flAlphaOverride", "float", "255.0", AccessAlpha_140723F00);
    Register(g_SelectionAlpha_1696E3219, "SelectionAlpha", "m_flSelectionAlphaOverride", "float", "255.0", AccessSelectionAlpha_140723F20);
    Register(g_TextFont_1696E26ED, "TextFont", "m_hTextFont", "vgui::HFont", "MenuTextFont", AccessTextFont_140723F40);
    Register(g_ItemFont_1696E2C8C, "ItemFont", "m_hItemFont", "vgui::HFont", "MenuItemFont", AccessItemFont_140723F60);
    Register(g_ItemFontPulsing_1696E26E6, "ItemFontPulsing", "m_hItemFontPulsing", "vgui::HFont", "MenuItemFontPulsing", AccessItemFontPulsing_140723F80);
    Register(g_MenuColor_1696E26D1, "MenuColor", "m_MenuColor", "Color", "MenuColor", AccessMenuColor_140723FA0);
    self->menuColor = 0;
    Register(g_MenuItemColor_1696E31F8, "MenuItemColor", "m_ItemColor", "Color", "ItemColor", AccessMenuItemColor_140723FC0);
    self->itemColor = 0;
    Register(g_MenuBoxColor_1696E2CC3, "MenuBoxColor", "m_BoxColor", "Color", "MenuBoxBg", AccessMenuBoxColor_140723FE0);
    self->boxColor = 0;

    self->selected = -1;
    auto client = g_Client_167F508D8;
    auto* parent = client->methods->GetViewport(client);
    if (parent)
        self->panel.methods->SetParent(&self->panel, parent->methods->GetHandle(parent));
    else
        self->panel.methods->SetParent(&self->panel, nullptr);

    self->hideBits = 16;
    return self;
}
