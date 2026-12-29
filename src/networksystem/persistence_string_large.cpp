// Source Engine networksystem: CVEngineServer::SendPersistence_String implementation.
#include "tier0/platform.h"

namespace Persistence_string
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

struct Definition
{
    byte pad[40];
    s64 size;
};

struct Key
{
    Definition* definition;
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
        const char* value;
        s64 number;
    };
};

extern "C" Client g_Clients_16073B200[128];
extern "C" Key g_Keys_1635172E8[];
extern "C" void CopyValue_1405A0620(char*, const char*, s64);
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
using namespace Persistence_string;

// @decomp va=0x140316100 symbol=SendPersistence_140316100 status=cleaned name=CVEngineServer::SendPersistence_String subsys=network
extern "C" DECOMP_NOINLINE void SendPersistence_140316100(void*, int slot, s64 key, const char* value)
{
    Client* volatile client;
    byte* base = GetData(slot, &client);
    const auto& entry = g_Keys_1635172E8[key];
    char* target = reinterpret_cast<char*>(base + entry.offset);
    if (*value)
        CopyValue_1405A0620(target, value, entry.definition->size);
    else
        *target = 0;
    Message msg;
    msg.vtable = g_Vtable_141344EB8;
    msg.reliable = true;
    msg.channel = nullptr;
    msg.group = 2;
    msg.index = entry.index;
    msg.type = 3;
    msg.value = value;
    SendMessage_140302BC0(client, &msg, false, true, false);
}
