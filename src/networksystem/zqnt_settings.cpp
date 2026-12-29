// Network: updates client rate and userinfo settings clamped to server limits.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct KeyValues
{
    byte reserved[8];
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float real;
    } value;
    byte reserved2[0xc];
    signed char type;
    byte flags;
    u16 high;
};


extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ParseInteger_1411ADD80(const char*);
extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);

static FORCEINLINE int ReadInt(KeyValues* value)
{
    switch (value->type)
    {
        case 1:
            return ParseInteger_1411ADD80(value->text);
        case 3:
            return static_cast<int>(value->value.real);
        case 5:
            return ParseWideInteger_1411ADD54(value->wideText);
        case 7:
            return 0;
        default:
            return value->value.integer;
    }
}

struct Setting
{
    byte reserved[0x6c];
    int value;
};
struct Channel
{
    byte reserved[0x1b0];
    int maxRoutable;
};
struct KeySystem
{
    struct Methods
    {
        void *reserved[4];
        const char *(*name)(KeySystem *, int);
    } *methods;
};
struct ClientEvents
{
    struct Methods
    {
        void *reserved[7];
        void (*changed)(ClientEvents *, u16);
    } *methods;
};
struct Client
{
    byte pad[0x10];
    int slot;
    u16 id;
    byte pad2[0x31c - 0x16];
    bool goodReputation;
    byte pad3[0x360 - 0x31d];
    KeyValues *settings;
    bool dirty;
    void *server;
    byte pad4[0x3a0 - 0x378];
    Channel *channel;
    byte pad5[0x3dc - 0x3a8];
    char datacenter[64];
    byte pad6[0x10];
    bool communityValid;
    int community;
    byte pad7[0x5a0 - 0x434];
    bool fake;
    byte pad8[2];
    bool local;
    byte pad9[12];
    int updateTicks;
    byte pad10[0x4a400 - 0x5b4];
    bool loopback;
};
extern "C" const char match_myDatacenter_141328CF0[];
extern "C" Setting *g_MaxRate_141843858;
extern "C" Setting *g_MinRate_141842A78;
extern "C" Setting *g_CheckPlaylist_14173A7B8;
extern "C" float g_TickInterval_141740D60;
extern "C" bool g_Mode_14B37C844, g_Mode_14B37CA23, g_Mode_14B37C845, g_Mode_14B37C52E;
extern "C" bool g_ServerFlag_16073AEEA;
extern "C" int g_ServerMode_1634DE458;
extern "C" KeyValues *g_Playlist_16705B9F0;
extern "C" KeySystem g_Keys_141F105C0;
extern "C" ClientEvents *g_Events_14B383428;
extern "C" void Copy_1401F9C10(char *, const char *, size_t);
extern "C" void CheckName_1402790C0(const char *);
extern "C" void Record_140234980(const char *, ...);
extern "C" void Update_14030F540(void *, int);

static FORCEINLINE int GetInt(KeyValues *settings, const char *key, int fallback)
{
    KeyValues *value = FindKey_1404744E0(settings, key, false);
    return value ? ReadInt(value) : fallback;
}
static FORCEINLINE int Clamp(int value, int minimum, int maximum)
{
    return value < minimum ? minimum : value > maximum ? maximum : value;
}
static FORCEINLINE const char *PlaylistName(KeyValues *key)
{
    if (!key)
        return nullptr;
    return g_Keys_141F105C0.methods->name(&g_Keys_141F105C0, (key->high << 8) | key->reserved[3]);
}
static FORCEINLINE const char *GetDatacenter(Client *client, const char *key)
{
    if (client->settings && *key)
    {
        const char *value = GetString_140474AE0(client->settings, key, "");
        if (*value)
            return value;
        KeyValues *item = FindKey_1404744E0(client->settings, key, false);
        if ((item && item->type) || client->fake || client->local)
            return value;
    }
    return "";
}
}

// @decomp va=0x140307ad0 symbol=Client_UpdateUserSettings_140307AD0 status=cleaned name=CClient::UpdateUserSettings subsys=network
extern "C" DECOMP_NOINLINE void Client_UpdateUserSettings_140307AD0(Client *client)
{
    client->loopback = GetInt(client->settings, "voice_loopback", 0) != 0;
    int rate = GetInt(client->settings, "cl_updaterate_mp", 20);
    if (g_MaxRate_141843858->value > 0)
        rate = Clamp(rate, 1, g_MaxRate_141843858->value);
    if (g_MinRate_141842A78->value > 0)
        rate = Clamp(rate, g_MinRate_141842A78->value, 100);
    rate = Clamp(rate, 1, 100);
    client->updateTicks = int((1.0f / rate) / g_TickInterval_141740D60 + 0.5f);

    int packetSize = GetInt(client->settings, "net_maxroutable", 1200);
    if (client->channel)
        client->channel->maxRoutable = packetSize;
    Copy_1401F9C10(client->datacenter, GetDatacenter(client, match_myDatacenter_141328CF0), 64);
    const char *playlist = GetString_140474AE0(client->settings, "match_playlist", "");
    if (!g_Mode_14B37C844 && !g_Mode_14B37CA23 && !g_Mode_14B37C845 && !g_Mode_14B37C52E)
    {
        KeyValues *active = g_Playlist_16705B9F0;
        const char *name;
        if (!active)
            name = nullptr;
        else
        {
            name = PlaylistName(active);
            active = g_Playlist_16705B9F0;
        }
        if (strcmp(playlist, name) && !client->fake && !g_ServerFlag_16073AEEA &&
            g_CheckPlaylist_14173A7B8->value)
        {
            if (strlen(playlist) >= 1)
            {
                CheckName_1402790C0(playlist);
                active = g_Playlist_16705B9F0;
            }
            Record_140234980("dedi.wrongPlaylist.theirs.%s.ours.%s:1|c\n", playlist, PlaylistName(active));
        }
    }
    int community = GetInt(client->settings, "community", 1);
    if (client->community != community)
    {
        client->community = community;
        client->communityValid = false;
    }
    if (g_ServerMode_1634DE458 != 2)
        client->goodReputation = GetInt(client->settings, "match_goodReputation", 1) != 0;
    Update_14030F540(client->server, client->slot);
    client->dirty = false;
    g_Events_14B383428->methods->changed(g_Events_14B383428, client->id);
}


