// Source Engine networksystem: CVEngineServer::SendClientEvent implementation.
#include "tier0/platform.h"

namespace SendClientEvent
{
struct Client
{
    byte data[0x4a4c0];
};

struct Message
{
    void** vtable;
    int group;
    bool reliable;
    void* channel;
    void* handler;
    int event, entity, a, b, c; float origin[3];
};

extern "C" Client g_Clients_16073B200[128];
extern "C" void* g_Vtable_1413451F8[];
extern "C" bool SendMessage_140302BC0(Client*, Message*, bool, bool, bool);
}
using namespace SendClientEvent;

// @decomp va=0x140314b10 symbol=SendClientEvent_140314B10 status=cleaned name=CVEngineServer::SendClientEvent subsys=network
extern "C" DECOMP_NOINLINE void SendClientEvent_140314B10(void*, s16 player, int event, int entity, const float* origin, int a, int b, int c)
{
    Client* client;
    if (u16(player - 1) >= 128)
        client = nullptr;
    else
        client = &g_Clients_16073B200[player - 1];
    Message msg;
    msg.vtable = g_Vtable_1413451F8;
    msg.group = 0;
    msg.channel = nullptr;
    msg.reliable = true;
    msg.event = event;
    msg.entity = entity;
    msg.origin[0] = origin[0];
    msg.origin[1] = origin[1];
    msg.origin[2] = origin[2];
    msg.a = a;
    msg.b = b;
    msg.c = c;
    SendMessage_140302BC0(client, &msg, false, true, false);
}
