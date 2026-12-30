#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#pragma function(memset)

namespace
{
struct PlayerInfo
{
    char name[256];
    char tag[16];
    char identifier[64];
    int playerId;
    byte fake;
    byte reserved[3];
};

static_assert(sizeof(PlayerInfo) == 0x158, "Player information size");

struct StringTable
{
    struct Methods
    {
        void* slots[3];
        int (*Count)(StringTable*);
        void* reserved[11];
        const PlayerInfo* (*GetUserData)(StringTable*, int, int*);
    }* methods;
};

struct Tables
{
    struct Methods
    {
        void* slots[3];
        StringTable* (*FindTable)(Tables*, const char*);
    }* methods;
};

extern "C" StringTable* g_Players_14182EA98;
extern "C" int g_MaxPlayers_14180A388;
extern "C" Tables* g_Tables_16073AEC0;
extern "C" StringTable* g_UserInfo_16073AED8;
extern "C" StringTable* GetUserInfo_140310330();

static FORCEINLINE void ClearPlayerInfo(PlayerInfo* out)
{
    u64 length;
    _addcarry_u64(0, sizeof(*out), 0, &length);
    _ReadBarrier();
    memset(out, 0, length);
}
}

// @decomp va=0x140315330 symbol=GetPlayerInfo_140315330 status=cleaned name=CVEngineServer::GetPlayerInfo subsys=network
extern "C" DECOMP_NOINLINE bool GetPlayerInfo_140315330(void*, int entity, PlayerInfo* out)
{
    int index = entity - 1;
    if (!out)
        return false;
    if (index >= 0)
    {
        if (!g_UserInfo_16073AED8 && g_Tables_16073AEC0)
            g_UserInfo_16073AED8 = g_Tables_16073AEC0->methods->FindTable(g_Tables_16073AEC0, "userinfo");
        if (index < g_UserInfo_16073AED8->methods->Count(g_UserInfo_16073AED8))
        {
            StringTable* table = GetUserInfo_140310330();
            const PlayerInfo* info = table->methods->GetUserData(table, index, nullptr);
            if (info)
            {
                *out = *info;
                return true;
            }
        }
    }
    ClearPlayerInfo(out);
    return false;
}

// @decomp va=0x140202330 symbol=GetPlayerInfo_140202330 status=cleaned name=CEngineClient::GetPlayerInfo subsys=engine_core
extern "C" DECOMP_NOINLINE bool GetPlayerInfo_140202330(void*, int index, PlayerInfo* result)
{
    --index;
    if (index < g_MaxPlayers_14180A388 && index >= 0 && g_Players_14182EA98)
    {
        const PlayerInfo* info = g_Players_14182EA98->methods->GetUserData(g_Players_14182EA98, index, nullptr);
        if (info)
        {
            *result = *info;
            return true;
        }
    }
    ClearPlayerInfo(result);
    return false;
}
