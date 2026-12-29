// Source Engine networksystem: PartySyncLocalRecord implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
#pragma pack(push, 1)
struct PartyRecord
{
    int sequence;
    byte pad04[9];
    char group[64];
    char members[6][64];
    byte pad1CD[0x47];
    char playlist[64];
    byte pad254[4];
    char server[64];
    int serverType;
    char map[45];
    byte pad2C9[3];
    int settings;
    u16 port;
    byte pad2D2[2];
};

struct PartyClient
{
    byte reserved[0x178];
    int memberCount;
    byte internal[0x82];
    bool leader;
    bool joining;
    bool wasJoining;
    byte pad201[3];
    bool memberJoined;
    bool memberLeft;
    byte pad206[6];
    int previousCount;
    byte pad210[0xee10 - 0x210];
    PartyRecord previous;
    PartyRecord current;
};
#pragma pack(pop)

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void Party_UpdatePartyPlaylist(const char*);
extern "C" void NotifyPlaylist_1402790C0(const char*);
extern "C" void Party_UpdatePartyServerInfo_1403326E0(const char*, u16, const char*, int, int);
extern "C" char g_PartyGroup_14B37C534[64];
extern "C" char g_PartyMembers_14B37C574[6][64];
}

// @decomp va=0x140334170 symbol=PartySyncLocalRecord_140334170 status=cleaned name=PartySyncLocalRecord subsys=network
extern "C" DECOMP_NOINLINE void PartySyncLocalRecord_140334170(PartyClient* client)
{
    auto& previous = client->previous;
    const auto& current = client->current;
    auto* playlist = previous.playlist;
    if (strcmp(playlist, current.playlist) != 0)
    {
        if (client->leader)
        {
            if (previous.playlist[0])
                Party_UpdatePartyPlaylist(previous.playlist);
        }
        else
        {
            CopyText_1411BD6D0(previous.playlist, current.playlist, sizeof(previous.playlist));
            playlist[sizeof(previous.playlist) - 1] = 0;
            if (strlen(playlist) >= 1)
                NotifyPlaylist_1402790C0(previous.playlist);
        }
    }

    auto* server = previous.server;
    if (strcmp(server, current.server) != 0)
    {
        if (client->leader)
        {
            Party_UpdatePartyServerInfo_1403326E0(previous.server, previous.port,
                previous.map, previous.serverType, previous.settings);
        }
        else
        {
            CopyText_1411BD6D0(previous.server, current.server, sizeof(previous.server));
            server[sizeof(previous.server) - 1] = 0;
            previous.port = current.port;
            previous.serverType = current.serverType;
            previous.settings = current.settings;
            CopyText_1411BD6D0(previous.map, current.map, sizeof(previous.map));
            previous.map[sizeof(previous.map) - 1] = 0;
        }
    }

    if (!client->leader)
    {
        CopyText_1411BD6D0(g_PartyGroup_14B37C534, current.group, sizeof(current.group));
        g_PartyGroup_14B37C534[sizeof(current.group) - 1] = 0;
        int i = 0;
        auto* target = g_PartyMembers_14B37C574;
        do
        {
            CopyText_1411BD6D0(*target, current.members[i], sizeof(current.members[i]));
            (*target)[sizeof(current.members[i]) - 1] = 0;
            ++i;
            ++target;
        } while (static_cast<unsigned>(i) < 6);
        previous = current;
    }

    const int lastCount = client->previousCount;
    const int count = client->memberCount;
    if (count != lastCount)
    {
        if (lastCount > count)
            client->memberLeft = true;
        else
            client->memberJoined = true;
        client->previousCount = count;
    }

    client->wasJoining = client->joining;
    previous.sequence = current.sequence;
}
