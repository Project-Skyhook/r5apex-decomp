// Source Engine engine: FillInMatchmakingPlayerInfoWithClient implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeyValues
{
    byte reserved[0x28];
    byte type;
};
struct Client
{
    byte reserved0[0x16];
    char name[256];
    byte reserved1[0x206];
    byte state;
    byte reserved2[0x43];
    KeyValues* userInfo;
    byte reserved3[0x74];
    char platformName[64];
    byte reserved4[0x14];
    int userId;
    byte reserved5[0x16c];
    bool fakePlayer;
    byte reserved6[2];
    bool localPlayer;
    byte reserved7[0x10];
    int team;
    int squad;
    byte reserved8[0x481c4];
    u64 accountId;
    byte platform;
};
struct PlayerInfo
{
    bool present, fakePlayer;
    byte state, platform;
    char name[256];
    int team;
    u64 accountId;
    u64 otherId;
    byte reserved[4];
    int squad;
    byte padding[0x20];
    char platformName[64];
    char datacenter[64];
    int userId;
};
extern "C" const char g_MatchDatacenterKey_141328D08[];
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);

static FORCEINLINE void CopyPlayerText(char* out, const char* text, size_t length)
{
    CopyText_1411BD6D0(out, text, length);
    out[length - 1] = 0;
}
}

// @decomp va=0x140247d60 symbol=FillInMatchmakingPlayerInfoWithClient_140247D60 status=cleaned name=FillInMatchmakingPlayerInfoWithClient subsys=engine_core
extern "C" DECOMP_NOINLINE void FillInMatchmakingPlayerInfoWithClient_140247D60(PlayerInfo* info, const Client* client)
{
    info->present = true;
    info->fakePlayer = client->fakePlayer;
    CopyPlayerText(info->name, client->name, sizeof(info->name));
    CopyPlayerText(info->platformName, client->platformName, sizeof(info->platformName));
    const char* datacenter;
    if (client->userInfo && *g_MatchDatacenterKey_141328D08)
    {
        datacenter = "";
        const char* value = GetString_140474AE0(client->userInfo, g_MatchDatacenterKey_141328D08, datacenter);
        if (!*value)
        {
            KeyValues* key = FindKey_1404744E0(client->userInfo, g_MatchDatacenterKey_141328D08, false);
            if ((key && key->type != 0) || client->fakePlayer || client->localPlayer)
                datacenter = value;
        }
        else
            datacenter = value;
        datacenter = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(datacenter))));
    }
    else
        datacenter = "";
    CopyPlayerText(info->datacenter, datacenter, sizeof(info->datacenter));
    info->platform = client->platform;
    info->state = client->state;
    info->otherId = 0;
    info->accountId = client->accountId;
    info->team = client->team;
    info->squad = client->squad;
    info->userId = client->userId;
}
