// Source Engine networksystem: CVEngineServer::vfunc_110 (IsClientInParty) implementation.
#include "tier0/platform.h"
#include <stdlib.h>

namespace
{
struct Client
{
    byte reserved[0x400];
    byte partyInfo[0x360];
    void* userInfo;
    byte pad[0x238];
    bool isFake;
    byte pad2[2];
    bool isLocal;
    byte remainder[0x49b1c];
};

struct UserInfoEntry
{
    byte reserved[0x28];
    bool hasValue;
};

extern "C" Client g_Clients[];
extern "C" const char g_PartySizeKey[];
extern "C" const char g_EmptyString[];
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" UserInfoEntry* FindKey_1404744E0(void*, const char*, bool);
extern "C" const char* GetClientPartySub_140308240(const void*);
}

// @decomp va=0x1403158a0 symbol=IsClientInParty_1403158A0 status=cleaned name=CVEngineServer::vfunc_110 subsys=network
extern "C" DECOMP_NOINLINE bool IsClientInParty_1403158A0(void*, int slot)
{
    const ptrdiff_t offset = static_cast<ptrdiff_t>(slot) * sizeof(Client);
    const auto info = [&]()
    {
        return *reinterpret_cast<void* const*>(
            reinterpret_cast<const byte*>(&g_Clients->userInfo) + offset);
    };

    const char* text;
    if (info() && *g_PartySizeKey)
    {
        text = g_EmptyString;
        const char* setting = GetString_140474AE0(info(), g_PartySizeKey, text);
        if (!*setting)
        {
            const auto* key = FindKey_1404744E0(info(), g_PartySizeKey, false);
            if ((key && key->hasValue) ||
                *reinterpret_cast<const bool*>(reinterpret_cast<const byte*>(&g_Clients->isFake) + offset) ||
                *reinterpret_cast<const bool*>(reinterpret_cast<const byte*>(&g_Clients->isLocal) + offset))
                text = setting;
        }
        else
        {
            text = setting;
        }
    }
    else
    {
        text = g_EmptyString;
    }

    const int partySize = atoi(text);
    return *GetClientPartySub_140308240(g_Clients->partyInfo + offset) && partySize > 1;
}
