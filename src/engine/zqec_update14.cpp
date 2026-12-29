// Engine core: updates active datacenter search entries and dispatches callbacks.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Player
{
    u64 id;
    byte pad[0x1d0];
};
struct Search
{
    bool active;
    byte pad[7];
    float lastPing;
    bool ping;
    float started;
    int attempts;
    bool retry;
    byte pad2[7];
    int type;
    byte pad3[0x60 - 0x24];
    int count;
    byte pad4[0x170 - 0x64];
    Player players[127];
    byte pad5[0xecb0 - 0x170 - 127 * sizeof(Player)];
    bool submit;
    int status;
    byte payload[0x58];
    u32 handle;
    byte data[0xf838 - 0xed14];
    bool connecting;
};
static_assert(sizeof(Search) == 0xf840, "Search stride");
struct Methods
{
    void* callback;
    void (*retry)(Search*);
};
struct Setting
{
    byte pad[88];
    const char* text;
    byte pad2[8];
    float value;
};
#pragma pack(push, 1)
struct Client
{
    bool bot;
    byte pad[0x1e];
    int state;
    byte pad2[0x483ef - 0x23];
    u64 id;
    byte rest[0x4a4c0 - 0x483f7];
};
#pragma pack(pop)
extern "C" Search g_Searches_162C612E8[130];
extern "C" Methods g_Methods_141717440[];
extern "C" Client g_Clients_16073B591[];
extern "C" int g_Count_16073B1BC;
extern "C" Setting* g_PingDelay_14173DB98;
extern "C" Setting* g_RetryDelay_141739048;
extern "C" u32 g_Flags_141739D08;
extern "C" Setting* g_Address_141739D18;
extern "C" double Time_140466C00();
extern "C" void Submit_14032A5E0(u32*, const char*, byte*, byte*, void*, int, int);

}

// @decomp va=0x1402485f0 symbol=UpdateSearches_1402485F0 status=cleaned name=UpdateSearches subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateSearches_1402485F0()
{
    for (s64 i = 0, left = 130; left; --left, ++i)
    {
        Search& search = g_Searches_162C612E8[i];
        if (!search.active)
            continue;
        float now = float(Time_140466C00());
        if (now - g_PingDelay_14173DB98->value > search.lastPing)
        {
            search.lastPing = now;
            search.ping = true;
        }
        if (search.submit)
        {
            void* callback = g_Methods_141717440[search.type].callback;
            int index = int(&search - g_Searches_162C612E8);
            const char* address = (g_Flags_141739D08 & 0x1000) ? "FCVAR_NEVER_AS_STRING" :
                (g_Address_141739D18->text ? g_Address_141739D18->text : "");
            Submit_14032A5E0(&search.handle, address, search.data, search.payload, callback, index, -1);
            search.submit = false;
        }
        else if (search.retry && !search.connecting)
        {
            if (_mm_comigt_ss(_mm_set_ss(g_RetryDelay_141739048->value), _mm_set_ss(float(Time_140466C00()) - search.started)))
                continue;
            search.status = 0;
            for (int j = 0; j < search.count; ++j)
            {
                u64 id = search.players[j].id;
                if (!id)
                    continue;
                for (int k = 0; k < g_Count_16073B1BC; ++k)
                {
                    Client& client = g_Clients_16073B591[k];
                    if (client.state >= 2 && !client.bot && g_Clients_16073B591[k].id == id)
                        break;
                }
            }
            ++search.attempts;
            g_Methods_141717440[search.type].retry(&search);
        }
    }
}
