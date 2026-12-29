// Source Engine networksystem: InstallStringTableCallbacks implementation.
#include "tier0/platform.h"

namespace
{
struct Table;
using Callback = void (*)(void*, Table*, int, const char*, const void*);

struct Table
{
    struct Methods
    {
        void* reserved;
        const char* (*GetName)(Table*);
        void* pad;
        int (*Count)(Table*);
        void* pad2[6];
        const char* (*GetString)(Table*, int);
        void* pad3[4];
        const void* (*GetUserData)(Table*, int, int*);
        void* pad4[3];
        Callback (*GetCallback)(Table*);
        void* pad5[8];
        void (*SetCallback)(Table*, void*, Callback);
    }* methods;
};

struct Container
{
    struct Methods
    {
        void* reserved[3];
        Table* (*FindTable)(Container*, const char*);
        Table* (*GetTable)(Container*, int);
        int (*Count)(Container*);
    }* methods;
};

struct ClientDll
{
    struct Methods
    {
        void* reserved[48];
        void (*HookStringTable)(ClientDll*, const char*);
    }* methods;
};

struct ClientState
{
    struct Methods
    {
        void* reserved[11];
        void (*SetStringTableContext)(ClientState*, int, void*);
    }* methods;
};

extern "C" Container* g_ClientStringTables;
extern "C" ClientState g_ClientState;
extern "C" ClientDll* g_ClientDLL_14B37C3C0;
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
extern "C" void OnModelPrecache_1402C23D0(void*, Table*, int, const char*, const void*);
extern "C" void OnInstanceBaseline_1401B3280(void*, Table*, int, const char*, const void*);
}

// @decomp va=0x1402c2410 symbol=InstallStringTableCallbacks_1402C2410 status=cleaned name=InstallStringTableCallbacks subsys=network
extern "C" DECOMP_NOINLINE void InstallStringTableCallbacks_1402C2410()
{
    const int tableCount = g_ClientStringTables->methods->Count(g_ClientStringTables);
    for (int i = 0; i < tableCount; ++i)
    {
        auto* table = g_ClientStringTables->methods->GetTable(g_ClientStringTables, i);
        if (!table)
            continue;

        const auto previous = table->methods->GetCallback(table);
        const char* name = table->methods->GetName(table);
        auto* existing = g_ClientStringTables ? g_ClientStringTables->methods->FindTable(g_ClientStringTables, name) : nullptr;
        if (existing)
        {
            if (!Compare_140466D30(name, "modelprecache"))
                existing->methods->SetCallback(existing, nullptr, OnModelPrecache_1402C23D0);
            else if (!Compare_140466D30(name, "instancebaseline"))
                existing->methods->SetCallback(existing, nullptr, OnInstanceBaseline_1401B3280);
            else if (Compare_140466D30(name, "lightstyles") &&
                     Compare_140466D30(name, "userinfo") &&
                     Compare_140466D30(name, "server_query_info"))
                g_ClientDLL_14B37C3C0->methods->HookStringTable(g_ClientDLL_14B37C3C0, name);
        }
        else
        {
            g_ClientDLL_14B37C3C0->methods->HookStringTable(g_ClientDLL_14B37C3C0, name);
        }

        const auto callback = table->methods->GetCallback(table);
        if (!callback || callback == previous)
            continue;

        for (int index = 0; index < table->methods->Count(table); ++index)
        {
            g_ClientState.methods->SetStringTableContext(&g_ClientState, -1, nullptr);
            int size;
            const void* data = table->methods->GetUserData(table, index, &size);
            const char* value = table->methods->GetString(table, index);
            callback(nullptr, table, index, value, data);
        }
    }
}

