#include "tier0/platform.h"

namespace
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
    s64 table;
};

struct Key
{
    Definition* definition;
    s64 offset;
    s64 index;
    s64 reserved;
};

struct EnumTable
{
    const char* name;
    const char** names;
    size_t count;
    byte reserved[16];
};

struct Schema
{
    byte reserved[0x20730];
    EnumTable tables[240];
};

extern "C" Schema g_Schema_1634F4630;
extern "C" Client g_Clients_16073B200[128];
extern "C" Key g_Keys_1635172E8[];

static FORCEINLINE byte* GetData(int slot)
{
    Client* client = &g_Clients_16073B200[slot];
    if (!client) return nullptr;
    if (client->state < 2) return nullptr;
    if (client->signon < 5)
        return nullptr;
    return client->data;
}
}

// @decomp va=0x140315eb0 symbol=EngineServer_GetPersistenceEnum status=cleaned subsys=network
extern "C" DECOMP_NOINLINE const char* EngineServer_GetPersistenceEnum(void*, int slot, s64 key)
{
    byte* data = GetData(slot);
    const auto& entry = g_Keys_1635172E8[key];
    const auto& table = g_Schema_1634F4630.tables[entry.definition->table];
    size_t value = data[entry.offset];
    const char** names = table.names;
    if (value >= table.count)
        return names[0];
    return names[value];
}
