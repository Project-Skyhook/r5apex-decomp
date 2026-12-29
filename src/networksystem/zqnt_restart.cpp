// @decomp-ltcg
// Resets server signon state, cancels pending transfers, and rebuilds initial signon messages.
#include "tier0/platform.h"

namespace
{
struct Writer;
struct Message;
struct Methods
{
    void* reserved[5];
    bool (*Write)(Message*, Writer*);
    bool (*Reliable)(Message*);
    void* gap;
    int (*Type)(Message*);
    const char* (*Name)(Message*);
};
struct Message
{
    Methods* methods;
    int group;
    bool reliable;
    void* channel;
    void* handler;
    int state, count;
    char level[64], map[32];
    u64 id;
    char mode[32];
};

extern "C" Methods g_SignonMethods_141344CE0;

struct Client
{
    byte pad[0x3b0];
    int state;
    byte gap[0x5a0-0x3b4];
    bool fake;
    byte gap2[0x487c0-0x5a1];
    byte sender[0x4a4c0-0x487c0];
};
struct Var
{
    byte pad[0x38];
    int flags;
    byte gap[12];
    Var* parent;
    byte rest[8];
    const char* text;
};
struct Interface { void** methods; };
extern "C" {
extern Interface g_Events_141741310;
extern Interface* g_Game_141732048;
extern Interface* g_Vars_14D40B348;
extern Interface g_Audio_14173B210;
extern byte g_Map_1634423C0[];
extern bool g_Reset_1634DE418;
extern int g_State_16073AE08;
extern char g_Sky_16073AE55[64];
extern int g_Count_16073B1BC;
extern Client g_Clients_16073B200[];
extern bool g_Active_162C61208;
void Reset_140309600();
void CancelTransfer_140263A00(void*);
void Notify_140312A90();
void FillSignon_140308020(int, Message*);
bool RecordMessage_140302BC0(Client*, Message*, bool, bool, bool);
char* Copy_1411BD6D0(char*, const char*, size_t);
extern byte g_ListFlag_14173EAE0;
extern int g_ListCount_14173EB00;
extern void* g_ListMgr_14173EAD0;

static DECOMP_NOINLINE byte MgrList_SetFlag(void* self, byte val)
{
    (void)self;
    byte prev = g_ListFlag_14173EAE0;
    g_ListFlag_14173EAE0 = val;
    for (int i = 0; i < g_ListCount_14173EB00; ++i)
    {
        void* item = ((void* (*)(void*, int))(*(void***)&g_ListMgr_14173EAD0)[0x20 / 8])(&g_ListMgr_14173EAD0, i);
        ((void (*)(void*, byte))(*(void***)item)[0xb8 / 8])(item, val);
    }
    return prev;
}

}
}

// @decomp va=0x140309ae0 symbol=RestartSignon_140309AE0 status=cleaned name=RestartSignon subsys=network
extern "C" DECOMP_NOINLINE bool RestartSignon_140309AE0()
{
    ((void (*)(Interface*, int, int))g_Events_141741310.methods[11])(&g_Events_141741310, 11, 0);
    byte previous = MgrList_SetFlag(nullptr, 0);
    ((void (*)(Interface*, byte*, int))g_Game_141732048->methods[4])(g_Game_141732048, g_Map_1634423C0, g_Count_16073B1BC);
    g_State_16073AE08 = 2;
    Reset_140309600();
    g_Reset_1634DE418 = false;
    Var* sky = ((Var* (*)(Interface*, const char*))g_Vars_14D40B348->methods[16])(g_Vars_14D40B348, "sv_skyname");
    const char* text;
    if (sky)
    {
        if (sky->flags & 0x1000)
            text = "FCVAR_NEVER_AS_STRING";
        else
            text = sky->parent->text ? sky->parent->text : "";
    }
    else
        text = "unknown";
    Copy_1411BD6D0(g_Sky_16073AE55, text, 64);
    g_Sky_16073AE55[63] = 0;
    for (int i = 0; i < g_Count_16073B1BC; ++i)
    {
        Client* client = &g_Clients_16073B200[i];
        if (client->state < 2)
            continue;
        CancelTransfer_140263A00(client->sender);
        int old = client->state;
        client->state = 2;
        if (old < 2 && !client->fake)
            Notify_140312A90();
        Message msg;
        msg.reliable = true;
        msg.group = 0;
        msg.channel = nullptr;
        msg.methods = &g_SignonMethods_141344CE0;
        msg.handler = nullptr;
        msg.level[0] = 0;
        msg.map[0] = 0;
        msg.mode[0] = msg.mode[1] = 0;
        msg.id = 0;
        msg.state = client->state;
        msg.count = -1;
        FillSignon_140308020(msg.state, &msg);
        RecordMessage_140302BC0(client, &msg, false, false, false);
    }
    if (g_Active_162C61208)
        ((void (*)(Interface*, int))g_Audio_14173B210.methods[13])(&g_Audio_14173B210, 0);
    MgrList_SetFlag(nullptr, previous);
    return true;
}
