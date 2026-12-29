#include "tier0/platform.h"
extern "C" int ParseNumber_1411ADD80(const char*);

namespace
{
struct MapEntry
{
    byte reserved[3];
    byte variant;
    byte pad[0x26];
    u16 map;
};

struct MapNames
{
    struct Methods
    {
        void* slots[4];
        const char* (*GetName)(MapNames*, int);
    }* methods;
};

struct MapConVar
{
    byte reserved[0x58];
    const char* value;
};

extern "C" const char g_EmptyMapName_141324120[];
extern "C" const char g_PartyMapName_14B37C574[];
extern "C" const char g_DefaultPartyMap_14186010C[];
struct PartyState
{
    int state;
    byte pad[64];
    char map[128];
    char group[64];
    char variant[64];
};
extern "C" PartyState g_PartyState_14B37C530;
extern "C" int g_DefaultMapFlags_14173E108;
extern "C" MapConVar* g_DefaultMap_14173E118;
extern "C" MapNames g_MapNames_141F105C0;
extern "C" MapEntry* g_PreferredMap_16705B9F0;
extern "C" void* g_MapDefinitions_166EEDFB8;

extern "C" MapEntry* FindMap_1402797A0(const char*, byte, byte);
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
extern "C" byte IsPlayableMap_140279800(void*);
extern "C" bool IsEnabledMap_1402793A0(void*);

FORCEINLINE const char* GetMapName(const MapEntry* entry)
{
    return g_MapNames_141F105C0.methods->GetName(&g_MapNames_141F105C0, (entry->map << 8) | entry->variant);
}
}

static FORCEINLINE const char* ChooseMap(const char* map)
{
    if (!*reinterpret_cast<const volatile char*>(map))
    {
        map = g_DefaultPartyMap_14186010C;
        if (!*reinterpret_cast<const volatile char*>(map))
        {
            if (g_DefaultMapFlags_14173E108 & 0x1000)
            {
                return "FCVAR_NEVER_AS_STRING";
            }
            else
            {
                const char* configured = g_DefaultMap_14173E118->value;
                map = configured ? configured : g_EmptyMapName_141324120;
                if (!*map)
                {
                    if (!g_PreferredMap_16705B9F0)
                        return nullptr;
                    map = GetMapName(g_PreferredMap_16705B9F0);
                }
            }
        }
    }

    return map;
}

// @decomp va=0x140245d50 symbol=Party_GetTargetMap_140245D50 status=cleaned name=Party_GetTargetMap subsys=network
extern "C" DECOMP_NOINLINE const char* Party_GetTargetMap_140245D50()
{
    const char* result = g_EmptyMapName_141324120;
    const char* map = result;
    if (g_PartyState_14B37C530.state == 3)
    {
        const int group = ParseNumber_1411ADD80(g_PartyState_14B37C530.group);
        const int variant = ParseNumber_1411ADD80(g_PartyState_14B37C530.variant);
        if (group >= 0 && variant >= 0)
        {
            const auto* entry = FindMap_1402797A0(g_PartyState_14B37C530.map, static_cast<byte>(variant), static_cast<byte>(group));
            if (entry)
            {
                const char* name = GetMapName(entry);
                if (*name)
                    return name;
            }
        }
        map = g_PartyMapName_14B37C574;
    }

    map = ChooseMap(map);
    if (!map || !*map)
        return result;

    void* key = FindKey_1404744E0(g_MapDefinitions_166EEDFB8, map, false);
    if (!key || IsPlayableMap_140279800(key) != 1 || !*map)
        return result;
    key = FindKey_1404744E0(g_MapDefinitions_166EEDFB8, map, false);
    if (!key || !IsEnabledMap_1402793A0(key))
        return result;

    const auto* entry = FindMap_1402797A0(map, 0, 0);
    if (entry)
        result = GetMapName(entry);
    return result;
}

