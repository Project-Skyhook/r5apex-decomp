// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct CHorizontalCommunityChatRoomList
{
    struct Methods { void* slots[1]; }* methods;
    byte base[0x108 - 8];
    byte flags;
    byte base2[0x2d3 - 0x109];
    byte selection[60];
    int count;
    byte pad[0x338 - 0x314];
    int textures[6];
    int active, selected;
    int state;
    bool enabled, pending;
    byte pad2[2];
    byte index;
    byte gap[0x798 - 0x361];
    void* owner;
    bool broadcast;
};
struct Surface
{
    struct Methods
    {
        void* pad[40];
        void (*SetTexture)(Surface*, int, const char*, int, bool);
        void* gap[11];
        int (*CreateTexture)(Surface*, bool);
    }* methods;
};
static_assert(offsetof(CHorizontalCommunityChatRoomList, textures)==0x338, "chat textures");
extern "C" Surface* Surface_14D40B3B0;
extern "C" void PanelInit_14049E5B0(CHorizontalCommunityChatRoomList*, void*, const char*);
extern "C" CHorizontalCommunityChatRoomList::Methods Methods_141486668;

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

extern "C" void* CreateCHorizontalCommunityChatRoomList_140930D10();
static bool g_MessagesRegistered_1696E9B94;
static bool g_AnimationsRegistered_1696E9B85;
static bool g_VariablesRegistered_1696E98AC;
}

// @decomp va=0x140933b70 symbol=ConstructCHorizontalCommunityChatRoomList_140933B70 status=cleaned name=CHorizontalCommunityChatRoomList_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE CHorizontalCommunityChatRoomList* ConstructCHorizontalCommunityChatRoomList_140933B70(CHorizontalCommunityChatRoomList* self)
{
    PanelInit_14049E5B0(self, nullptr, nullptr);
    self->methods = &Methods_141486668;

    if (!g_MessagesRegistered_1696E9B94)
    {
        g_MessagesRegistered_1696E9B94 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "CHorizontalCommunityChatRoomList");
        entry->factory = CreateCHorizontalCommunityChatRoomList_140930D10;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "EditablePanel");
    }

    if (!g_AnimationsRegistered_1696E9B85)
    {
        g_AnimationsRegistered_1696E9B85 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "CHorizontalCommunityChatRoomList");
        entry->factory = CreateCHorizontalCommunityChatRoomList_140930D10;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "EditablePanel");
    }

    if (!g_VariablesRegistered_1696E98AC)
    {
        g_VariablesRegistered_1696E98AC = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "CHorizontalCommunityChatRoomList");
        entry->factory = CreateCHorizontalCommunityChatRoomList_140930D10;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "EditablePanel");
    }

    Surface* surface = Surface_14D40B3B0;
    for (int i = 0; i < 7; ++i)
        *reinterpret_cast<__unaligned u64*>(self->selection + 8 * i) = 0;
    *reinterpret_cast<__unaligned int*>(self->selection + 56) = 0;
    self->count = 0;
    *reinterpret_cast<__unaligned int*>(self->selection) = -1;
    self->textures[0] = surface->methods->CreateTexture(surface, false);
    self->textures[1] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);
    self->textures[2] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);
    self->textures[3] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);
    self->textures[4] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);
    self->textures[5] = Surface_14D40B3B0->methods->CreateTexture(Surface_14D40B3B0, false);

    int first = self->textures[0];
    self->index = 0;
    self->active = -1;
    self->selected = -1;
    self->enabled = true;
    self->pending = false;
    self->state = 0;
    self->owner = nullptr;
    self->broadcast = false;
    surface->methods->SetTexture(surface, first, "ui/menu/scoreboard/sb_icon_voip_mute", 1, true);
    surface->methods->SetTexture(surface, self->textures[1], "ui/menu/scoreboard/sb_icon_voip_talk", 1, true);
    surface->methods->SetTexture(surface, self->textures[2], "ui/menu/scoreboard/sb_icon_voip_default", 1, true);
    surface->methods->SetTexture(surface, self->textures[3], "rui/menu/common/lobby_icon_owner", 1, true);
    surface->methods->SetTexture(surface, self->textures[4], "rui/menu/common/lobby_icon_admin", 1, true);
    surface->methods->SetTexture(surface, self->textures[5], "rui/menu/common/lobby_icon_broadcasting", 1, true);
    self->flags |= 8;
    return self;
}

