// Source Engine networksystem: ClientCommandKeyValues implementation.
#include "tier0/platform.h"

struct KeyValues;
struct ClientSlot { byte data[0x4a4c0]; };

struct KeyValuesMessage
{
    void* vtable;
    int group;
    bool reliable;
    void* channel;
    KeyValues* data;
    u64 reserved;
};

struct KeyValuesAllocator
{
    void (**vtable)(KeyValuesAllocator*, KeyValues*);
};

extern "C" ClientSlot g_Clients_16073B200[];
extern "C" void* g_KeyValuesVTable_141352A98[];
extern "C" void* g_BaseVTable_141352948[];
extern "C" KeyValuesAllocator g_KeyValuesAllocator_141F105C0;
extern "C" bool SendMessage_140302BC0(ClientSlot*, KeyValuesMessage*, bool, bool, bool);
extern "C" void Destroy_140473210(KeyValues*);

// @decomp va=0x140314530 symbol=ClientCommandKeyValues_140314530 status=cleaned name=ClientCommandKeyValues subsys=network
extern "C" DECOMP_NOINLINE void ClientCommandKeyValues_140314530(void*, short index, KeyValues* values)
{
    if (!values || static_cast<unsigned short>(index - 1) >= 128)
        return;

    ClientSlot* client = &g_Clients_16073B200[index - 1];
    if (!client)
        return;

    KeyValuesMessage message;
    message.group = 0;
    message.channel = nullptr;
    message.vtable = g_KeyValuesVTable_141352A98;
    message.reliable = true;
    message.data = values;
    SendMessage_140302BC0(client, &message, false, false, false);

    message.vtable = g_BaseVTable_141352948;
    KeyValues* payload = message.data;
    if (payload)
    {
        Destroy_140473210(payload);
        g_KeyValuesAllocator_141F105C0.vtable[2](&g_KeyValuesAllocator_141F105C0, payload);
    }
}
