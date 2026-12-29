// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from zq2e_loading_progress.cpp ---
namespace src_m0 {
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
} // namespace src_m0

// --- Merged from zq2e_player_list_item.cpp ---
namespace src_m1 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* unused[4];
        void (*Repaint)(Panel*);
        void* reserved[258];
        void (*AddChild)(Panel*, Panel*, bool);
    }* methods;
    byte reserved[0x90];
    int flags;
    byte baseData[0x1e4];
};
static_assert(sizeof(Panel) == 0x280, "Panel size");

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

struct HybridButton : Panel
{
    byte reserved[0x6a8 - 0x280];
};
extern "C" HybridButton* BaseModHybridButton_Init_140944860(HybridButton*, Panel*, const char*, const char*);
static DECOMP_NOINLINE HybridButton* InitPlayerListButton_140944860(HybridButton* item, Panel* parent, const char* name, const char* text, void*, const char*)
{
    return BaseModHybridButton_Init_140944860(item, parent, name, text);
}
extern "C" __declspec(dllexport) HybridButton* KeepPlayerListButton(HybridButton* item, Panel* parent, const char* name, const char* text)
{
    return InitPlayerListButton_140944860(item, parent, name, text, nullptr, nullptr);
}

#pragma pack(push, 4)
struct PlayerListItem : HybridButton
{
    byte reserved[0x1c];
    int playerIndex;
    byte reserved2;
    bool initialized;
    byte reserved3[0xa];
    u64 entryState;
    byte reserved4[0x2c];
    int residentSlot;
    byte reserved5[0x34];

    static FORCEINLINE void* operator new(size_t size);
    FORCEINLINE PlayerListItem(Panel* parent, const char* text);

};
#pragma pack(pop)
static_assert(sizeof(PlayerListItem) == 0x740, "PlayerListItem size");

struct MemAlloc
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(MemAlloc*, size_t);
    }* methods;
};
extern "C" MemAlloc* g_MemAlloc_14D40B538;
extern "C" MemAlloc* CreateGlobalMemAlloc();
extern "C" Panel::Methods g_PlayerListItemMethods_14148CBE8;
extern "C" void* CreatePlayerListItem_140931230();
extern "C" int g_PlayerListCount_14D4DCFC8;
static bool g_MessagesRegistered_1696E9B11;
static bool g_AnimationsRegistered_1696E9AF2;
static bool g_VariablesRegistered_1696E9B74;
}

FORCEINLINE void* PlayerListItem::operator new(size_t size)
{
    auto allocator = g_MemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc();
        g_MemAlloc_14D40B538 = allocator;
    }
    return allocator->methods->Allocate(allocator, size);
}

FORCEINLINE PlayerListItem::PlayerListItem(Panel* parent, const char* text)
{
    InitPlayerListButton_140944860(this, parent, "PlayerListEntry", text, nullptr, nullptr);
    this->methods = &g_PlayerListItemMethods_14148CBE8;
    if (!g_MessagesRegistered_1696E9B11)
    {
        g_MessagesRegistered_1696E9B11 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "PlayerListItem");
        entry->factory = CreatePlayerListItem_140931230;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "BaseModHybridButton");
    }
    if (!g_AnimationsRegistered_1696E9AF2)
    {
        g_AnimationsRegistered_1696E9AF2 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "PlayerListItem");
        entry->factory = CreatePlayerListItem_140931230;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "BaseModHybridButton");
    }
    if (!g_VariablesRegistered_1696E9B74)
    {
        g_VariablesRegistered_1696E9B74 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "PlayerListItem");
        entry->factory = CreatePlayerListItem_140931230;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "BaseModHybridButton");
    }

    static_cast<volatile PlayerListItem*>(this)->playerIndex = -1;
    const int slot = g_PlayerListCount_14D4DCFC8 - 1;
    this->baseData[0x6c] &= ~8;
    this->entryState = 0;
    this->playerIndex = -1;
    static_cast<volatile PlayerListItem*>(this)->residentSlot = slot;
    this->initialized = false;
}

// @decomp va=0x140950460 symbol=CreatePlayerListItem_140950460 status=cleaned name=CreatePlayerListItem subsys=hud_and_rui
extern "C" DECOMP_NOINLINE PlayerListItem* CreatePlayerListItem_140950460(Panel* parent, void*, const char* text)
{
    auto item = new PlayerListItem(parent, text);
    parent->methods->AddChild(parent, item, true);
    return item;
}
} // namespace src_m1
