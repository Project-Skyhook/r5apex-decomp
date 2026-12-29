// Source Engine networksystem: CBaseServer::Shutdown implementation.
#include "tier0/platform.h"

#pragma pack(push, 4)
struct NetAddress
{
    int type;
    u64 address[2];
    unsigned short port;
    byte reserved, channel;
};
#pragma pack(pop)

struct NetChannel
{
    byte pad[0x1ab0];
    NetAddress remote;
};

struct Server;

struct Client
{
    byte pad[0x10];
    int slot;
    short userID;
    byte pad1[0x370 - 0x16];
    Server* server;
    byte pad2[0x389 - 0x378];
    bool active;
    byte pad3[2];
    int tick;
    byte pad4[0x3a0 - 0x390];
    NetChannel* channel;
    byte pad5[8];
    int signonState;
    byte pad6[0x5a0 - 0x3b4];
    bool fake;
    byte pad7[0x48750 - 0x5a1];
    int trace;
    byte pad8[0x48840 - 0x48754];
    Client* owner;
    byte pad9[0x4a4c0 - 0x48848];
};

struct Server
{
    byte pad[8];
    int state, reserved, tick;
    byte pad1[0x3bc - 0x14];
    int maxClients, maxPlayers;
    byte pad2[0x400 - 0x3c4];
    Client clients[128];
};

extern "C" Server g_Server_16073AE00;
extern "C" bool g_Active_1634DE41B;
extern "C" bool g_TimerStarted_1696CC5B9;
extern "C" __declspec(dllimport) unsigned timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) void Sleep(unsigned);
extern "C" void Transmit_140261D10(NetChannel*, bool);
extern "C" void Disconnect_1403049C0(Client*, int, const char*, ...);
extern "C" void Clear_140302FD0(Client*);
extern "C" void Reset_140310020(Server*);

static FORCEINLINE void WaitForMessages(unsigned interval)
{
    if (!g_TimerStarted_1696CC5B9)
    {
        g_TimerStarted_1696CC5B9 = true;
        timeBeginPeriod(1);
    }
    Sleep(interval);
}

// @decomp va=0x140312250 symbol=Server_Shutdown_140312250 status=cleaned name=CBaseServer::Shutdown subsys=network
extern "C" DECOMP_NOINLINE void Server_Shutdown_140312250()
{
    g_Active_1634DE41B = false;
    Server& server = g_Server_16073AE00;
    if (server.state < 2)
        return;
    server.state = 0;
    for (int pass = 0; pass < 3; ++pass)
    {
        for (int i = 0; i < server.maxClients; ++i)
        {
            NetChannel* channel = server.clients[i].channel;
            if (channel)
                Transmit_140261D10(channel, false);
        }
        WaitForMessages(10);
    }

    for (int i = server.maxClients - 1; i >= 0; --i)
    {
        Client* client = &server.clients[i];
        if (client->signonState >= 2)
            Disconnect_1403049C0(client, 2, "#DISCONNECT_SERVERSHUTTINGDOWN");
        else
            Clear_140302FD0(client);
    }
    WaitForMessages(100);
    Reset_140310020(&server);
}
