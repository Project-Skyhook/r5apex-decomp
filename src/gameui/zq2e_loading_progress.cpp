// @decomp-ltcg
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
        void* extra[32];
        void (*SetVisible)(Panel*, bool);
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
        void* extra[35];
        void (*SetEnabled)(PanelManager*, void*, bool);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;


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


struct LoadingProgress : Panel
{
    byte pad[0xc8];
    Panel* close;
    Panel* minimize;
    Panel* unused;
    Panel* maximize;
    byte gap[0x34];
    byte frameFlags;
    byte reserved2[0x3c3];
    int rui;
    byte reserved3[0x1c];
    void* entries;
    size_t capacity, growSize;
    int count;
};
extern "C" void BaseModFrame_Init_140927140(Panel*, Panel*, const char*, int, bool);
extern "C" void* FindRuiAsset_140720EA0(const char*);
extern "C" int CreateRuiImpl_140720FC0(void*, u8, short, unsigned, int);
static DECOMP_NOINLINE int CreateRui_140720FC0(void* asset, u8 group, short sortKey, unsigned target, int flags, void*, void*)
{
    return CreateRuiImpl_140720FC0(asset, group, sortKey, target, flags);
}
extern "C" __declspec(dllexport) int KeepLoadingProgressRui(void* asset, u8 group, short sortKey, unsigned target, int flags)
{
    return CreateRui_140720FC0(asset, group, sortKey, target, flags, nullptr, nullptr);
}
extern "C" void Setup_14094AC10(LoadingProgress*);
extern "C" void Refresh_1404A4D60(Panel*);

extern "C" Panel::Methods g_LoadingProgressMethods_14148A740;
extern "C" void* CreateLoadingProgress_14092A390();
static bool g_MessagesRegistered_1696E9B81;
static bool g_AnimationsRegistered_1696E98BC;
static bool g_VariablesRegistered_1696E9B28;
}

// @decomp va=0x140949af0 symbol=LoadingProgress_Init_140949AF0 status=cleaned name=BaseModUI::LoadingProgress::LoadingProgress subsys=hud_and_rui
extern "C" DECOMP_NOINLINE LoadingProgress* LoadingProgress_Init_140949AF0(LoadingProgress* self, Panel* parent, const char* name)
{
    BaseModFrame_Init_140927140(self, parent, name, 0, false);
    self->methods = &g_LoadingProgressMethods_14148A740;

    if (!g_MessagesRegistered_1696E9B81)
    {
        g_MessagesRegistered_1696E9B81 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "LoadingProgress");
        entry->factory = CreateLoadingProgress_14092A390;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "CBaseModFrame");
    }

    if (!g_AnimationsRegistered_1696E98BC)
    {
        g_AnimationsRegistered_1696E98BC = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "LoadingProgress");
        entry->factory = CreateLoadingProgress_14092A390;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "CBaseModFrame");
    }

    if (!g_VariablesRegistered_1696E9B28)
    {
        g_VariablesRegistered_1696E9B28 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "LoadingProgress");
        entry->factory = CreateLoadingProgress_14092A390;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "CBaseModFrame");
    }

    self->entries = nullptr;
    self->capacity = 0;
    self->growSize = 0;
    self->count = 0;
    auto asset = FindRuiAsset_140720EA0("ui/loadscreen_full.rpak");
    self->rui = CreateRui_140720FC0(asset, 0, 0, ~0u, 0, nullptr, nullptr);
    Setup_14094AC10(self);
    self->frameFlags &= ~3;
    Refresh_1404A4D60(self);
    self->close->methods->SetVisible(self->close, false);
    self->minimize->methods->SetVisible(self->minimize, false);
    self->maximize->methods->SetVisible(self->maximize, false);
    auto manager = g_PanelManager_14D40B358;
    manager->methods->SetEnabled(manager, self->methods->Handle(self), true);
    return self;
}


