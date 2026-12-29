// Updates player information from client settings.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Player
{
    byte pad[0x58];
    short index;
    byte pad2[0x5960 - 0x5a];
    char name[256];
    byte pad3[0x5e74 - 0x5a60];
    bool connectionFlag;
    byte pad4[0x612c - 0x5e75];
    bool hasMic, inPartyChat, hasPartialInstall, discardedAssets;
};
struct ClientInfo
{
    struct
    {
        void* pad0[15];
        bool (*GetConnectionFlag)(ClientInfo*, int);
        void* pad1[32];
        const char* (*GetSetting)(ClientInfo*, int, const char*);
        const char* (*GetName)(ClientInfo*, int);
    }* methods;
};
struct Server
{
    byte pad[0x78];
    struct
    {
        byte pad[0x40];
        short dirty[1];
    }* entities;
};

extern "C" ClientInfo* g_ClientInfo_14D4EC388;
extern "C" Server* g_Server_14D4EC368;
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" void CopyName_1405A0620(char*, const char*, size_t);

static FORCEINLINE int GetClientIndex(const Player* player)
{
    const short index = player->index;
    return index != -1 ? index : 0;
}

static FORCEINLINE bool GetSetting(const Player* player, const char* key)
{
    return ParseInt_1411ADD80(g_ClientInfo_14D4EC388->methods->GetSetting(g_ClientInfo_14D4EC388, GetClientIndex(player), key)) != 0;
}

static FORCEINLINE void SetFlag(Player* player, bool& field, bool value)
{
    if (field != value)
    {
        const short index = player->index;
        if (index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->entities->dirty[index], 0x200);
        field = value;
    }
}
}

// @decomp va=0x140bb47a0 symbol=UpdateClientInfo_140BB47A0 status=cleaned name=UpdateClientInfo subsys=particles
extern "C" DECOMP_NOINLINE void UpdateClientInfo_140BB47A0(void*, Player* player)
{
    char* buffer = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(player->name))));
    const char* name = g_ClientInfo_14D4EC388->methods->GetName(g_ClientInfo_14D4EC388, GetClientIndex(player));
    if (strcmp(buffer, name) && name)
        CopyName_1405A0620(buffer, name, sizeof(player->name));

    SetFlag(player, player->hasMic, GetSetting(player, "hasMic"));
    SetFlag(player, player->inPartyChat, GetSetting(player, "inPartyChat"));
    auto* info = g_ClientInfo_14D4EC388;
    int partial = ParseInt_1411ADD80(info->methods->GetSetting(info, GetClientIndex(player), "hasPartialInstall"));
    info = g_ClientInfo_14D4EC388;
    const char* key = "hasAnyAssetsWithDiscardedStreamableData";
    player->hasPartialInstall = partial != 0;
    int index = GetClientIndex(player);
    const auto* methods = info->methods;
    int discarded = ParseInt_1411ADD80(methods->GetSetting(info, index, key));
    info = g_ClientInfo_14D4EC388;
    player->discardedAssets = discarded != 0;
    index = GetClientIndex(player);
    methods = info->methods;
    SetFlag(player, player->connectionFlag, methods->GetConnectionFlag(info, index));
}
