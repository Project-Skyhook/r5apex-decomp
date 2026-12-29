// Source Engine game/shared: IconPanel_Create implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    void* methods;
    byte base[0x278];
};
#pragma pack(push, 1)
struct IconPanel : Panel
{
    void* volatile icon;
    volatile bool enabled;
    byte pad289[0x7f];
    volatile bool imageSet;
    byte pad309;
    volatile u32 imageState;
};
#pragma pack(pop)
struct Allocator
{
    struct Methods
    {
        void* reserved;
        IconPanel* (*Allocate)(Allocator*, size_t);
    }* methods;
};
using ClassName = const char* (*)();
struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassName className;
};
struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassName className;
};
struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassName className;
};
struct AnimationProperty
{
    const char* name;
    const char* member;
    const char* type;
    const char* defaultValue;
    bool proportional;
    void* (*resolve)(IconPanel*);
};
}

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Panel_Init_1404C1920(Panel*, Panel*, const char*);
extern "C" void* g_IconPanelMethods_1414BCFC8[];
extern "C" const char* IconPanelClassName_140A6DE50();
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);
extern "C" void RegisterAnimationProperty_1404A8040(Animations*, const AnimationProperty*);
extern "C" void* ResolveIconColor_140A6DE60(IconPanel*);
extern "C" const char g_IconDefaultColor_141409740[];
static bool g_messagesRegistered_1696F4E1A;
static bool g_animationsRegistered_1696F4E19;
static bool g_variablesRegistered_1696F4E18;
static bool g_propertiesRegistered_1696F4E1B;

// @decomp va=0x140a6de70 symbol=IconPanel_Create_140A6DE70 status=cleaned name=IconPanel_Create subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Panel* IconPanel_Create_140A6DE70()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    IconPanel* panel = g_Allocator_14D40B538->methods->Allocate(g_Allocator_14D40B538, 0x310);
    if (panel)
    {
        Panel_Init_1404C1920(panel, nullptr, nullptr);
        panel->methods = g_IconPanelMethods_1414BCFC8;
        if (!g_messagesRegistered_1696F4E1A)
        {
            g_messagesRegistered_1696F4E1A = true;
            auto* entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CIconPanel");
            entry->className = IconPanelClassName_140A6DE50;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
        }
        if (!g_animationsRegistered_1696F4E19)
        {
            g_animationsRegistered_1696F4E19 = true;
            auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CIconPanel");
            entry->className = IconPanelClassName_140A6DE50;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
        }
        if (!g_variablesRegistered_1696F4E18)
        {
            g_variablesRegistered_1696F4E18 = true;
            auto* entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CIconPanel");
            entry->className = IconPanelClassName_140A6DE50;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
        }
        if (!g_propertiesRegistered_1696F4E1B)
        {
            g_propertiesRegistered_1696F4E1B = true;
            auto* entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CIconPanel");
            const AnimationProperty property = {
                "iconColor", "m_IconColor", "Color", g_IconDefaultColor_141409740, false, ResolveIconColor_140A6DE60
            };
            RegisterAnimationProperty_1404A8040(entry, &property);
        }
        panel->imageState = 0;
        panel->enabled = false;
        panel->icon = nullptr;
        panel->imageSet = false;
    }
    else
        panel = nullptr;
    return panel;
}
