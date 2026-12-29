// Source Engine networksystem: GetClientPartySub implementation.
#include "tier0/platform.h"
#include <stdlib.h>
#include <wchar.h>

namespace
{
struct ClientPartyInfo
{
    byte reserved[0x360];
    void* userInfo;
};

struct KeyValue
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte pad[12];
    signed char type;
};

extern "C" const char g_EmptyString[];
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
extern "C" KeyValue* FindKey_1404744E0(void*, const char*, bool);
}

// @decomp va=0x140308240 symbol=GetClientPartySub_140308240 status=cleaned name=GetClientPartySub subsys=network
extern "C" DECOMP_NOINLINE const char* GetClientPartySub_140308240(const void* object)
{
    const auto* client = static_cast<const ClientPartyInfo*>(object);
    const char* sub = GetString_140474AE0(client->userInfo, "match_partySub", g_EmptyString);
    const auto* key = FindKey_1404744E0(client->userInfo, "match_partySize", false);
    if (key)
    {
        int count;
        switch (key->type)
        {
        case 1:
            count = atoi(key->text);
            break;
        case 3:
            count = static_cast<int>(key->value.real);
            break;
        case 5:
            count = _wtoi(key->wideText);
            break;
        case 7:
            return g_EmptyString;
        default:
            count = key->value.integer;
            break;
        }

        if (count && sub && count > 1)
            return sub;
    }
    return g_EmptyString;
}
