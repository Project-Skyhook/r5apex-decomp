// Network: creates and initializes a fake (bot) client slot.
// @decomp-ltcg
// @decomp-flags /GA /fp:precise
// @decomp-remove-flags /GT /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}

namespace
{
struct Server
{
    byte pad[12];
    int index, tick;
    byte pad2[0x1b4 - 20];
    float joinTimes[128];
    float lastJoin;
};
struct KeyValues;
struct Client
{
    byte pad[20];
    u16 id;
    byte pad1[0x360 - 22];
    KeyValues *settings;
    byte pad2[0x3d0 - 0x368];
    int tick;
    byte pad3[0x5a8 - 0x3d4];
    int nextTick;
    float nextTime;
    int interval;
    int reserved;
    int slot;
    byte pad4[0x48780 - 0x5bc];
    s64 account;
    byte type;
};
struct Address
{
    int type;
    byte ip[16];
    u16 port;
    byte flags, scope;
};
struct Channel
{
    byte pad[0x1a8c];
    bool fake;
};
struct Setting
{
    byte pad[0x68];
    float real;
    int value;
};
struct Manager
{
    struct Methods
    {
        void *reserved[3];
        void (*set)(Manager *, int, int);
    } *methods;
};
extern "C" Server g_Server_16073AE00;
extern "C" Manager *g_Manager_14B37DE78;
extern "C" Setting *g_CreateChannel_141844578, *g_Rate_141843AD8, *volatile g_OtherRate_141841538, *g_FirstId_141843E98;
extern "C" int g_Mode_14184500C;
extern "C" float g_TickInterval_141740D60;
extern "C" double g_Now_14B37C838;
extern "C" bool g_Local_14B37C844;
extern "C" s64 g_Count_1670F9EB8;
extern "C" Client *GetClient_140310B20(Server *, int);
extern "C" Channel *CreateChannel_140264C90(int, Address *, const char *, Client *, bool);
extern "C" void Connect_1403047F0(Client *, const char *, Channel *, bool, void *, void *, int);
extern "C" KeyValues *FindKey_1404744E0(KeyValues *, const char *, bool);
extern "C" void SetString_140474FD0(KeyValues *, const char *);
extern "C" int FindSlot_140249F70(s64);
extern "C" void Disconnect_1403049C0(Client *, int, const char *, ...);
extern "C" void Prepare_140303D30(Client *);
extern "C" void Assign_1403028B0(Client *, s64);
extern "C" double Time_140466C00();
extern "C" void Activate_140303AE0(Client *);

extern "C" int g_OffsetGuard_16992D8B0, g_FirstGuard_1699EDA34;
extern "C" s64 g_Offset_16992D8B8, g_First_16992D8C0;
extern "C" void InitHeader_14117F8E4(int *);
extern "C" void InitFooter_14117F884(int *);

static FORCEINLINE void Set(KeyValues *keys, const char *name, const char *value)
{
    if (KeyValues *key = FindKey_1404744E0(keys, name, true))
        SetString_140474FD0(key, value);
}
}

// @decomp va=0x140311e10 symbol=CreateFakeClient_140311E10 status=cleaned name=CreateFakeClient subsys=network
extern "C" DECOMP_NOINLINE Client *CreateFakeClient_140311E10(void *, const char *name, int slot)
{
    Client *client = GetClient_140310B20(&g_Server_16073AE00, 0);
    if (!client)
        return nullptr;
    Channel *channel = nullptr;
    if (g_CreateChannel_141844578->value)
    {
        Address address;
        address.port = 0;
        address.type = 2;
        memset(address.ip, 0, sizeof(address.ip));
        address.scope = 0;
        channel = CreateChannel_140264C90(g_Server_16073AE00.index, &address, name, client, true);
        channel->fake = true;
    }
    Connect_1403047F0(client, name, channel, true, nullptr, nullptr, 0);
    Setting *rateSetting = g_Rate_141843AD8;
    if (g_Mode_14184500C != 3)
        rateSetting = g_OtherRate_141841538;
    float rate = rateSetting->real;
    rate = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(1.0f), _mm_set_ss(rate)));
    int interval = int(1.0f / rate / g_TickInterval_141740D60 + 0.5f);
    client->interval = interval;
    client->nextTick = g_Server_16073AE00.tick + interval;
    client->nextTime = float(g_Now_14B37C838 + interval * g_TickInterval_141740D60);
    Set(client->settings, "hasMic", "0");
    Set(client->settings, "hasPartialInstall", "0");
    Set(client->settings, "hasAnyAssetsWithDiscardedStreamableData", "0");
    Set(client->settings, "cl_updaterate_mp", "20");
    Set(client->settings, "cl_predict", "1");
    Set(client->settings, "cl_predictweapons", "1");
    Set(client->settings, "cl_lagcompensation", "1");
    Set(client->settings, "cl_autorezoom", "1");
    Set(client->settings, "cl_fovScale", "1.27216005");

    // The starting account offset and the first client ID have independent initialization guards.
    if (g_OffsetGuard_16992D8B0 > _Init_thread_epoch)
    {
        InitHeader_14117F8E4(&g_OffsetGuard_16992D8B0);
        if (g_OffsetGuard_16992D8B0 == -1)
        {
            g_Offset_16992D8B8 = g_Local_14B37C844 ? 0 : 9000;
            InitFooter_14117F884(&g_OffsetGuard_16992D8B0);
        }
    }
    if (g_FirstGuard_1699EDA34 > _Init_thread_epoch)
    {
        InitHeader_14117F8E4(&g_FirstGuard_1699EDA34);
        if (g_FirstGuard_1699EDA34 == -1)
        {
            g_First_16992D8C0 = g_FirstId_141843E98->value + g_Offset_16992D8B8;
            InitFooter_14117F884(&g_FirstGuard_1699EDA34);
        }
    }
    s64 id = g_Count_1670F9EB8 + g_First_16992D8C0;
    client->type = 2;
    ++g_Count_1670F9EB8;
    client->account = id;
    if (slot < 0)
        slot = FindSlot_140249F70(_mm_cvtsi128_si64(_mm_cvtsi64_si128(id)));
    if (slot < 0)
    {
        Disconnect_1403049C0(client, 1, "");
        return nullptr;
    }
    Prepare_140303D30(client);
    g_Manager_14B37DE78->methods->set(g_Manager_14B37DE78, client->id, 128);
    client->slot = slot;
    Assign_1403028B0(client, slot);
    g_Server_16073AE00.joinTimes[slot] = float(Time_140466C00());
    Activate_140303AE0(client);
    client->tick = g_Server_16073AE00.tick;
    g_Server_16073AE00.lastJoin = float(Time_140466C00());
    return client;
}
