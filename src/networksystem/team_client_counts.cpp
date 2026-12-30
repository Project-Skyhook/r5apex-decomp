#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct KeyValues;
struct ClientSlot
{
    u64 team;
    byte padding[0x50];
    int state;
    bool bot;
    byte internal[0x4a4c0 - 0x5d];
};

struct TeamServer
{
    byte internal[0x3bc];
    int maxClients;
};

struct Cvar
{
    byte internal[0x6c];
    int value;
};

struct GameTypeSettings
{
    struct Methods
    {
        void* reserved[0x178 / sizeof(void*)];
        void (*SetTeamCounts)(GameTypeSettings*, unsigned, int, int, int);
    }* methods;
};

extern "C" bool g_LocalOnly_14B37C844;
extern "C" int g_MaxClientSlots_16073B1BC;
extern "C" ClientSlot g_ClientSlots_16073B558[];
extern "C" Cvar* g_TeamUpdatesEnabled_14173A7B8;
extern "C" KeyValues* g_ModeSettings_16705B9F0;
extern "C" KeyValues* g_DefaultSettings_1666EDE98;
extern "C" GameTypeSettings* g_GameTypeSettings_141732048;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int ReadInteger_1411ADD80(const char*);
extern "C" u64 FirstTeam_140249AD0(u64);
}

static FORCEINLINE const char* FindVariable(KeyValues* playlist, KeyValues* mode, const char* name)
{
    KeyValues* vars = FindKey_1404744E0(playlist, "vars", false);
    KeyValues* value = vars;
    if (value)
        value = FindKey_1404744E0(value, name, false);
    if (!value)
    {
        if (mode)
        {
            vars = FindKey_1404744E0(mode, "vars", false);
            if (!vars)
                return nullptr;
            value = FindKey_1404744E0(vars, name, false);
        }
        if (!value)
            return nullptr;
    }
    return GetString_140474AE0(value, nullptr, "");
}

// @decomp va=0x140310370 symbol=UpdateTeamClientCounts_140310370 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void UpdateTeamClientCounts_140310370(TeamServer* server)
{
    if (g_LocalOnly_14B37C844)
        return;
    const int maximum = g_MaxClientSlots_16073B1BC;
    int clients = 0;
    if (maximum <= 0)
        return;
    const auto* slot = &g_ClientSlots_16073B558->state;
    u64 remaining = static_cast<unsigned>(maximum);
    #pragma loop(no_vector)
    do
    {
        if (*slot >= 2)
            ++clients;
        slot += sizeof(ClientSlot) / sizeof(int);
    } while (--remaining);
    if (!clients || !g_TeamUpdatesEnabled_14173A7B8->value)
        return;

    byte teamCount;
    const char* text;
    if (g_ModeSettings_16705B9F0 && (text = FindVariable(g_ModeSettings_16705B9F0, g_DefaultSettings_1666EDE98, "max_teams")))
        teamCount = static_cast<byte>(ReadInteger_1411ADD80(text));
    else
        teamCount = 2;

    byte team = static_cast<byte>(FirstTeam_140249AD0(teamCount));
    const int end = team + teamCount;
    if (team >= end)
        return;
    auto* settings = g_GameTypeSettings_141732048;
    do
    {
        int humans = 0;
        int bots = 0;
        s64 clientsLeft = server->maxClients;
        const u64 currentTeam = team;
        if (clientsLeft > 0)
        {
            const auto* client = g_ClientSlots_16073B558;
            do
            {
                client = reinterpret_cast<const ClientSlot*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(uintptr_t(client))));
                unsigned state;
                _addcarry_u32(0, client->state, -2u, &state);
                if (state <= 5 && client->team == currentTeam)
                {
                    if (client->bot)
                        ++bots;
                    else
                        ++humans;
                }
                ++client;
            } while (--clientsLeft);
        }
        if (settings)
        {
            settings->methods->SetTeamCounts(settings, currentTeam, 0, humans, bots);
            settings = g_GameTypeSettings_141732048;
        }
    } while (++team < end);
}
