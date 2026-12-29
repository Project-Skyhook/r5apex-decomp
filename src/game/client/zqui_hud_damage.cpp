// VGUI: constructs a vgui::CHudDamageIndicator control and registers its default handlers.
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
static FORCEINLINE void AddProperty(bool& installed, const char* panel, const char* key,
                                    const char* field, const char* type, const char* initial,
                                    void (*accessor)())
{
    if (installed)
        return;
    installed = true;
    auto map = FindAnimations_140489AF0(GetAnimations_140489E10(), panel);
    AnimatedProperty property;
    property.key = key;
    property.field = field;
    property.type = type;
    property.initial = initial;
    property.proportional = false;
    property.accessor = accessor;
    AddProperty_1404A8040(map, &property);
}
struct Vector
{
    void* data;
    s64 capacity, grow;
    int size;
    FORCEINLINE void Init()
    {
        data = nullptr;
        capacity = 0;
        grow = 0;
        size = 0;
    }
};
struct Parent
{
    struct Methods
    {
        void* (*Handle)(Parent*);
    }* methods;
};
struct Hud
{
    struct Table
    {
        void* slots[9];
        Parent* (*GetParent)(Hud*);
    }* methods;
};
struct CHudDamageIndicator;
struct Methods
{
    void* slots[48];
    void (*SetParent)(CHudDamageIndicator*, void*);
};
struct CHudDamageIndicator
{
    Methods* methods;
    byte pad[0x2c8];
    Vector damage, grenades;
    int count;
};
extern "C" Hud* g_Hud_167F508D8;
extern "C" CHudDamageIndicator* g_Damage_1693C2A48;
extern "C" void Panel_Init_1404C1920(CHudDamageIndicator*, void*, const char*);
extern "C" Methods g_Methods_141492810;
extern "C" const char* ClassName_140974DA0();
static bool g_MessagesRegistered_1696E9C80;
static bool g_AnimationsRegistered_1696E9C60;
static bool g_VariablesRegistered_1696E9C96;
static bool g_FadeOutPercentage_1696E9C91;
extern "C" void FadeOutPercentage_140974DB0();
static bool g_Noise_1696E9C61;
extern "C" void Noise_140974DC0();
static bool g_DamageIndicator_1696E9C71;
extern "C" void DamageIndicator_140974DD0();
static bool g_GrenadeIndicator_1696E9BC8;
extern "C" void GrenadeIndicator_140974DE0();
static bool g_GrenadeIcon_1696E9BC2;
extern "C" void GrenadeIcon_140974DF0();
static bool g_LifeTime_1696E9C9F;
extern "C" void LifeTime_1404E35A0();
static bool g_DamageIndicatorSize_1696E9CA3;
extern "C" void DamageIndicatorSize_140974E00();
static bool g_GrenadeIndicatorSize_1696E9C95;
extern "C" void GrenadeIndicatorSize_140974E10();
static bool g_GrenadeIconSize_1696E9C81;
extern "C" void GrenadeIconSize_140974E20();
static bool g_GrenadeRadiusScale_1696E9C9A;
extern "C" void GrenadeRadiusScale_140974E30();
static bool g_DamageRadiusScale_1696E9C92;
extern "C" void DamageRadiusScale_140974E40();
}

// @decomp va=0x140974ea0 symbol=CHudDamageIndicator_Init_140974EA0 status=cleaned name=CHudDamageIndicator::CHudDamageIndicator subsys=hud_and_rui
extern "C" DECOMP_NOINLINE CHudDamageIndicator* CHudDamageIndicator_Init_140974EA0(CHudDamageIndicator* self)
{
    Panel_Init_1404C1920(self, nullptr, nullptr);
    self->methods = &g_Methods_141492810;
    if (!g_MessagesRegistered_1696E9C80)
    {
        g_MessagesRegistered_1696E9C80 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHudDamageIndicator");
        entry->className = ClassName_140974DA0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
    }

    if (!g_AnimationsRegistered_1696E9C60)
    {
        g_AnimationsRegistered_1696E9C60 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHudDamageIndicator");
        entry->className = ClassName_140974DA0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
    }

    if (!g_VariablesRegistered_1696E9C96)
    {
        g_VariablesRegistered_1696E9C96 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHudDamageIndicator");
        entry->className = ClassName_140974DA0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
    }

    AddProperty(g_FadeOutPercentage_1696E9C91, "CHudDamageIndicator", "FadeOutPercentage", "m_flFadeOutPercentage", "float", "0.7", FadeOutPercentage_140974DB0);
    AddProperty(g_Noise_1696E9C61, "CHudDamageIndicator", "Noise", "m_flNoise", "float", "0.1", Noise_140974DC0);
    AddProperty(g_DamageIndicator_1696E9C71, "CHudDamageIndicator", "DamageIndicator", "m_nDamageIndicatorTextureId", "textureid", "vgui/damageindicator_3d", DamageIndicator_140974DD0);
    AddProperty(g_GrenadeIndicator_1696E9BC8, "CHudDamageIndicator", "GrenadeIndicator", "m_nGrenadeIndicatorTextureId", "textureid", "vgui/damageindicator_3d", GrenadeIndicator_140974DE0);
    AddProperty(g_GrenadeIcon_1696E9BC2, "CHudDamageIndicator", "GrenadeIcon", "m_nGrenadeIconTextureId", "textureid", "vgui/HUD/grenade_indicator", GrenadeIcon_140974DF0);
    AddProperty(g_LifeTime_1696E9C9F, "CHudDamageIndicator", "LifeTime", "m_flLifeTime", "float", "2.0", LifeTime_1404E35A0);
    AddProperty(g_DamageIndicatorSize_1696E9CA3, "CHudDamageIndicator", "DamageIndicatorSize", "m_flDamageIndicatorSize", "float", "72", DamageIndicatorSize_140974E00);
    AddProperty(g_GrenadeIndicatorSize_1696E9C95, "CHudDamageIndicator", "GrenadeIndicatorSize", "m_flGrenadeIndicatorSize", "float", "48", GrenadeIndicatorSize_140974E10);
    AddProperty(g_GrenadeIconSize_1696E9C81, "CHudDamageIndicator", "GrenadeIconSize", "m_flGrenadeIconSize", "float", "48", GrenadeIconSize_140974E20);
    AddProperty(g_GrenadeRadiusScale_1696E9C9A, "CHudDamageIndicator", "GrenadeRadiusScale", "m_flGrenadeRadiusScale", "float", "1.0", GrenadeRadiusScale_140974E30);
    AddProperty(g_DamageRadiusScale_1696E9C92, "CHudDamageIndicator", "DamageRadiusScale", "m_flDamageRadiusScale", "float", "1.0", DamageRadiusScale_140974E40);
    auto hud = g_Hud_167F508D8;
    self->damage.Init();
    self->grenades.Init();
    auto parent = hud->methods->GetParent(hud);
    auto table = self->methods;
    if (parent)
        table->SetParent(self, parent->methods->Handle(parent));
    else
        table->SetParent(self, nullptr);
    self->count = 0;
    g_Damage_1693C2A48 = self;
    return self;
}
