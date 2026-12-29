// Source Engine networksystem: disconnects a CClient slot and releases connection state.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

struct Server
{
    byte pad[8];
    int state;
    int reserved;
    int tick;
};

struct Client
{
    byte pad0[0x10];
    int slot;
    short userID;
    byte pad1[0x358 - 0x16];
    int account;
    byte pad2[0x370 - 0x35c];
    Server* server;
    byte pad3[0x38c - 0x378];
    int tick;
    byte pad4[0x3a0 - 0x390];
    void* channel;
    byte pad5[8];
    int signonState;
    byte pad6[0x5a0 - 0x3b4];
    bool fake;
    byte pad7[0x186a4 - 0x5a1];
    int session;
    byte pad8[0x487c0 - 0x186a8];
    byte pending[0x4a4c0 - 0x487c0];
};

struct DisconnectListener
{
    void (**vtable)(DisconnectListener*, short, const char*);
};

extern "C" int g_MaxClients_16073B1BC;
extern "C" byte g_Disconnected_14B37CA62;
extern "C" int g_Pending_14C05F538;
extern "C" DisconnectListener* g_Listener_14B383428;
extern "C" int g_DisconnectTime_162C612BC;
extern "C" Server g_Server_16073AE00;

extern "C" void EndSession_14032A670(int);
extern "C" void ReleasePending_14045BF20(int, int, s64);
extern "C" int Time_140466C70();
extern "C" void Notify_140312A90();
extern "C" void RemoveClient_14030F540(Server*, int);
extern "C" void Shutdown_14025F190(void*, const char*, bool, bool);
extern "C" void Clear_140302FD0(Client*);
extern "C" void ForgetAccount_14030DA40(Server*, int);
extern "C" void Reset_140263730(void*);

// @decomp va=0x1403049c0 symbol=Client_Disconnect_1403049C0 status=cleaned name=CClient::Disconnect subsys=network
extern "C" DECOMP_NOINLINE void Client_Disconnect_1403049C0(Client* client, int reason, const char* format, ...)
{
    if (!client->signonState)
        return;

    char text[1024];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (unsigned(count) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;

    EndSession_14032A670(client->session);
    if (!client->signonState || client->slot < 0 || client->slot >= g_MaxClients_16073B1BC)
        return;
    auto* clients = reinterpret_cast<Client*>(reinterpret_cast<byte*>(client->server) + 0x400);
    if (&clients[client->slot] != client)
        return;

    int length = int(strlen(text));
    while (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = 0;
        --length;
    }

    if (reason)
        g_Disconnected_14B37CA62 = g_Disconnected_14B37CA62 ? g_Disconnected_14B37CA62 : 1;
    if (g_Pending_14C05F538)
    {
        ReleasePending_14045BF20(g_Pending_14C05F538, 0, -1);
        g_Pending_14C05F538 = 0;
    }
    if (client->userID != -1 && client->signonState >= 3 && client->server->state >= 2)
        g_Listener_14B383428->vtable[4](g_Listener_14B383428, client->userID, text);

    g_DisconnectTime_162C612BC = Time_140466C70();
    int oldState = client->signonState;
    client->signonState = 0;
    if (oldState >= 2 && !client->fake)
        Notify_140312A90();
    RemoveClient_14030F540(client->server, client->slot);

    if (client->channel)
    {
        Shutdown_14025F190(client->channel, text, reason == 2, true);
        client->channel = nullptr;
    }
    Clear_140302FD0(client);
    if (reason)
        ForgetAccount_14030DA40(&g_Server_16073AE00, client->account);
    client->tick = g_Server_16073AE00.tick;
    Reset_140263730(client->pending);
}
