// Source Engine networksystem: GetClientUserInfoValue implementation.
#include "tier0/platform.h"

namespace
{
struct ClientUserInfo
{
    byte reserved[0x360];
    void* values;
    byte pad[0x238];
    bool isFake;
    byte pad2[2];
    bool isLocal;
};

struct KeyValue
{
    byte reserved[0x28];
    byte type;
};

extern "C" const char g_EmptyString[];
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" KeyValue* FindKey_1404744E0(void*, const char*, bool);
}

// @decomp va=0x140302f20 symbol=GetClientUserInfoValue_140302F20 status=cleaned name=GetClientUserInfoValue subsys=network
extern "C" DECOMP_NOINLINE const char* GetClientUserInfoValue_140302F20(const ClientUserInfo* client, const char* key)
{
    if (!client->values || !key || !*key)
        return g_EmptyString;

    const char* value = GetString_140474AE0(client->values, key, g_EmptyString);
    if (!*value)
    {
        const auto* entry = FindKey_1404744E0(client->values, key, false);
        if ((!entry || !entry->type) && !client->isFake && !client->isLocal)
            return g_EmptyString;
    }
    return value;
}
