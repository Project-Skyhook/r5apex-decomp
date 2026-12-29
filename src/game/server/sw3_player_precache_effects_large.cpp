// Server CPlayer player precache effects.
#include "tier0/platform.h"

namespace
{
struct StringTable
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual int AddString(bool, const char*, int = -1, const void* = nullptr) = 0;
};
struct Player
{
    byte reserved[0x62fa];
    bool initHUD;
    int state;
};
extern "C" bool g_PrecacheEnabled_14D4E6F1B;
extern "C" bool g_InitHUD_1417242CE;
extern "C" StringTable* g_ParticleNames_14D4EC378;
extern "C" StringTable* g_Effects_14D4ECBF8;
extern "C" StringTable* g_Impacts_14D4EC398;
}

// @decomp va=0x140dc1850 symbol=Player_PrecacheEffects_140DC1850 status=cleaned name=CPlayer::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Player_PrecacheEffects_140DC1850(Player* __restrict player)
{
    if (!g_PrecacheEnabled_14D4E6F1B)
        return;
    g_ParticleNames_14D4EC378->AddString(true, "slime_splash_01");
    g_ParticleNames_14D4EC378->AddString(true, "slime_splash_02");
    g_ParticleNames_14D4EC378->AddString(true, "slime_splash_03");
    player->state = 5;
    if (g_InitHUD_1417242CE)
        player->initHUD = true;
    g_Effects_14D4ECBF8->AddString(true, "waterripple");
    g_Effects_14D4ECBF8->AddString(true, "watersplash");
    g_Impacts_14D4EC398->AddString(true, "grapple");
    g_Impacts_14D4EC398->AddString(true, "grapple_extract");
    g_Impacts_14D4EC398->AddString(true, "grapple_disallowed");
}
