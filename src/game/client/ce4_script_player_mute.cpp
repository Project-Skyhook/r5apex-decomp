#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: Script_MutePlayer, Script_MuteUser.
// ---------------------------------------------------------------------------

namespace
{
struct Player
{
    byte reserved0[0x38];
    int entityIndex;
    byte reserved1[0x21e4];
    u64 userId;
    byte reserved2[0x186b];
    bool muteRestricted;
};

struct PlayerView
{
    struct Methods
    {
        void* slots[170];
        Player* (*GetPlayer)(PlayerView*);
    }* methods;
};

struct CVar
{
    byte reserved[0x6c];
    int value;
};

struct Client
{
    struct Methods
    {
        void* slots[103];
        void (*PlaySound)(Client*, const char*);
    }* methods;
};

struct EngineClient
{
    struct Methods
    {
        void* slots[393];
        void (*MuteUser)(EngineClient*, u64);
    }* methods;
};

extern "C" CVar* volatile g_MuteRestrictedOverride_142337C58;
extern "C" Client* g_ClientSound_14D40B3B0;
extern "C" EngineClient* g_EngineClient_14D415040;
extern "C" void MutePlayerByIndex_1409A8250(int);

static FORCEINLINE bool PlayMuteFeedback(Player* player)
{
    if (player->muteRestricted && g_MuteRestrictedOverride_142337C58->value == 0)
    {
        g_ClientSound_14D40B3B0->methods->PlaySound(g_ClientSound_14D40B3B0, "Menu.Mute.Deny");
        return false;
    }
    g_ClientSound_14D40B3B0->methods->PlaySound(g_ClientSound_14D40B3B0, "UI_Menu_Accept");
    return true;
}
}

// @decomp va=0x1407727c0 symbol=Script_MutePlayer_1407727C0 status=cleaned name=Script_MutePlayer subsys=client_entities
extern "C" DECOMP_NOINLINE bool Script_MutePlayer_1407727C0(PlayerView* view)
{
    Player* player;
    if (!view)
        player = nullptr;
    else
        player = view->methods->GetPlayer(view);
    if (!PlayMuteFeedback(player))
        return false;
    MutePlayerByIndex_1409A8250(player->entityIndex - 1);
    return true;
}

// @decomp va=0x1407728c0 symbol=Script_MuteUser_1407728C0 status=cleaned name=Script_MuteUser subsys=client_entities
extern "C" DECOMP_NOINLINE bool Script_MuteUser_1407728C0(PlayerView* view)
{
    Player* player;
    if (!view)
        player = nullptr;
    else
        player = view->methods->GetPlayer(view);
    if (!PlayMuteFeedback(player))
        return false;
    g_EngineClient_14D415040->methods->MuteUser(g_EngineClient_14D415040, player->userId);
    return true;
}

