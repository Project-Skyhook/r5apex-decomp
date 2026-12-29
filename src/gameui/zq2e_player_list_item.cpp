// @decomp-ltcg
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
