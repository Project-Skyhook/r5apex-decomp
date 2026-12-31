#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct State
{
    byte pad00[0x3b8];
    int second;
};
struct Client
{
    byte pad00[0x370];
    State* state;
    byte pad378[0x38];
    int first;
};
struct Message
{
    void* vtable;
    int type;
    bool reliable;
    void* volatile channel;
    void* volatile extra;
    int first, second;
    byte data[64];
    bool enabled;
    byte pad89[31];
    void* pointer;
    u16 count;
    byte reserved[30];
};
extern "C" void* g_Message_141344CE0[];
extern "C" void Fill_140308020(void*, Message*);
extern "C" void Send_140302BC0(Client*, Message*, bool, bool, bool);
}

// @decomp va=0x140303a50 symbol=Network_SendLocalPing status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Network_SendLocalPing(Client* client)
{
    const int second = client->state->second;
    Message msg;
    msg.vtable = g_Message_141344CE0;
    msg.reliable = true;
    msg.type = 0;
    const int first = client->first;
    msg.channel = nullptr;
    msg.extra = nullptr;
    msg.data[0] = 0;
    msg.enabled = false;
    msg.count = 0;
    msg.pointer = nullptr;
    msg.second = second;
    msg.first = first;
    Fill_140308020(nullptr, &msg);
    Send_140302BC0(client, &msg, false, false, false);
}
