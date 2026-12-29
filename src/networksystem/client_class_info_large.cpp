// Source Engine networksystem: finalizes client class registration after CL_ParseClassInfo.
#include "tier0/platform.h"

namespace ClientClassInfo
{
struct RecvTable
{
    byte pad[0x4c8];
    const char* name;
};

struct ClientClass
{
    byte pad[16];
    const char* name;
    RecvTable* table;
    ClientClass* next;
    int index;
};

struct ServerClass
{
    ClientClass* client;
    const char* name;
    const char* tableName;
    u64 reserved;
};

struct State
{
    byte pad[0x330];
    ServerClass* classes;
    int count;
};

struct ClientDLL
{
    ClientClass* (**vtable)(ClientDLL*);
};

extern "C" ClientDLL* g_ClientDLL_14B37C3C0;
extern "C" ClientClass* g_Classes_14B37B888;
extern "C" void ReportError_14022F9A0(int, const char*, ...);
extern "C" void Warning_140464C60(const char*, ...);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
using namespace ClientClassInfo;

// @decomp va=0x1402d4470 symbol=CL_ParseClassInfo_EndClasses_1402D4470 status=cleaned name=CL_ParseClassInfo_EndClasses subsys=network
extern "C" DECOMP_NOINLINE bool CL_ParseClassInfo_EndClasses_1402D4470(State* state)
{
    for (int i = 0; i < state->count; ++i)
    {
        if (!state->classes[i].tableName)
        {
            ReportError_14022F9A0(1, "CL_ParseClassInfo_EndClasses: class %d not initialized.\n", i);
            return false;
        }
    }

    int i = 0;
    if (i < state->count)
    {
        auto* dll = g_ClientDLL_14B37C3C0;
        do
        {
            ServerClass& entry = state->classes[i];
            const char* name = entry.name;
            ClientClass* client;
            ClientClass* head;
            if (dll)
            {
                head = dll->vtable[12](dll);
                dll = g_ClientDLL_14B37C3C0;
            }
            else
                head = g_Classes_14B37B888;
            for (auto* it = head; it; it = it->next)
            {
                if (!Compare_140466D30(it->name, name))
                {
                    client = it;
                    goto found;
                }
            }
            client = nullptr;
        found:
            entry.client = client;
            if (client)
            {
                const char* serverTable = entry.tableName;
                const char* clientTable = client->table->name;
                if (Compare_140466D30(serverTable, clientTable))
                {
                    ReportError_14022F9A0(1, "CL_ParseClassInfo_EndClasses: server and client classes for '%s' use different datatables (server: %s, client: %s)", entry.name, serverTable, clientTable);
                    return false;
                }
                client->index = i;
            }
            else
            {
                Warning_140464C60("Client missing DT class %s\n", entry.name);
                dll = g_ClientDLL_14B37C3C0;
            }
        } while (++i < state->count);
    }
    return true;
}
