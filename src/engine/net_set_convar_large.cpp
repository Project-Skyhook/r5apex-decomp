// Source Engine: Initializes a SetConVar network message with a name/value entry.
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct ConfigEntry
{
    char name[260];
    char value[260];
};

struct ConfigList
{
    ConfigEntry* entries;
    ptrdiff_t capacity;
    ptrdiff_t grow;
    int count;
};

struct SetConVar
{
    void* methods;
    int type;
    bool reliable;
    void* channel;
    void* handler;
    ConfigList values;
};
}

extern "C" void* g_SetConVarMethods_141329B60[];
extern "C" void AddConfigEntry_140222610(ConfigList*, const ConfigEntry*);

// @decomp va=0x1401fb160 symbol=InitSetConVar_1401FB160 status=cleaned name=InitSetConVar subsys=engine_core
extern "C" DECOMP_NOINLINE SetConVar* InitSetConVar_1401FB160(SetConVar* msg, const char* name, const char* value)
{
    msg->reliable = true;
    msg->channel = nullptr;
    msg->methods = g_SetConVarMethods_141329B60;
    static_cast<volatile SetConVar*>(msg)->values.entries = nullptr;
    msg->values.capacity = 0;
    msg->values.grow = 0;
    msg->values.count = 0;
    msg->handler = nullptr;
    msg->type = 2;

    ConfigEntry entry;
    strncpy(entry.name, name, sizeof(entry.name));
    entry.name[sizeof(entry.name) - 1] = 0;
    strncpy(entry.value, value, sizeof(entry.value));
    entry.value[sizeof(entry.value) - 1] = 0;
    AddConfigEntry_140222610(&msg->values, &entry);
    return msg;
}
