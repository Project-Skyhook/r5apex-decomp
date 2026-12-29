// Source Engine filesystem: SendPersistence_Int implementation.
#include "tier0/platform.h"

namespace Persistence_int
{
struct Client
{
    byte pad[0x3b0];
    int state;
    byte pad2[0x5bc - 0x3b4];
    int signon;
    byte pad3[0x616 - 0x5c0];
    byte data[0x4a4c0 - 0x616];
};

struct Key
{
    void* definition;
    s64 offset;
    s64 index;
    s64 reserved;
};

struct Registry
{
    byte pad[0x22cb8];
    Key keys[1];
};

struct Message
{
    void** vtable;
    int group;
    bool reliable;
    void* channel;
    void* handler;
    s64 index;
    int type;
    union
    {
        byte buffer[272];
        int value;
        s64 number;
    };
};

extern "C" Client g_Clients_16073B200[128];
extern "C" Registry g_Registry_1634F4630;
extern "C" void* g_Vtable_141344EB8[];
extern "C" bool SendMessage_140302BC0(Client*, Message*, bool, bool, bool);

static FORCEINLINE byte* GetData(int slot, Client* volatile* out)
{
    Client* client = &g_Clients_16073B200[slot];
    if (!client) return nullptr;
    if (client->state < 2) return nullptr;
    if (client->signon < 5)
        return nullptr;
    *out = client;
    return client->data;
}
}
using namespace Persistence_int;

// @decomp va=0x140361240 symbol=SendPersistence_140361240 status=cleaned name=SendPersistence_Int subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SendPersistence_140361240(int slot, s64 key, int value)
{
    // The caller supplies a fully connected client slot.
    Client* volatile client;
    byte* base = GetData(slot, &client);
    const auto& entry = g_Registry_1634F4630.keys[key];
    Message msg;
    msg.reliable = true;
    msg.channel = nullptr;
    msg.group = 2;
    msg.type = 1;
    msg.value = value;
    *reinterpret_cast<int*>(base + entry.offset) = value;
    msg.vtable = g_Vtable_141344EB8;
    msg.index = entry.index;
    SendMessage_140302BC0(client, &msg, false, true, false);
}
