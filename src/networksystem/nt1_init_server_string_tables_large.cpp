// Source Engine networksystem: InitializeServerStringTables implementation.
#include "tier0/platform.h"

namespace
{
struct StringTable
{
    struct Methods
    {
        void* reserved[6];
        void (*SetTick)(StringTable*, int);
        void* reserved1;
        int (*AddString)(StringTable*, bool, const char*, int, const void*);
    }* methods;
};

struct StringTables
{
    struct Methods
    {
        void* reserved;
        StringTable* (*CreateTable)(StringTables*, bool, const char*, int, int, int, int);
        void* reserved1[2];
        StringTable* (*GetTable)(StringTables*, int);
    }* methods;
    int reserved;
    int tick;
    byte reserved1[0x20];
    int count;
};

extern "C" int g_tickIndex_16073AE10;
extern "C" StringTables* g_ServerStringTables_16073AEC0;
extern "C" StringTable* g_ModelPrecacheTable_1634F13D8;
extern "C" StringTable* g_InstanceBaselineTable_16073AEC8;
extern "C" StringTable* g_LightStylesTable_16073AED0;
extern "C" StringTable* g_UserInfoTable_16073AED8;
extern "C" StringTable* g_ServerQueryInfoTable_16073AEE0;
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
}

// @decomp va=0x140313650 symbol=InitializeServerStringTables_140313650 status=cleaned name=InitializeServerStringTables subsys=network
extern "C" DECOMP_NOINLINE void InitializeServerStringTables_140313650(u64 scratchStorage)
{
    auto* tables = g_ServerStringTables_16073AEC0;
    const int tick = g_tickIndex_16073AE10;
    tables->tick = tick;
    for (int i = 0; i < tables->count; ++i)
    {
        auto* table = tables->methods->GetTable(tables, i);
        table->methods->SetTick(table, tick);
    }

    g_ModelPrecacheTable_1634F13D8 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "modelprecache", 4096, 0, 0, 1);
    g_InstanceBaselineTable_16073AEC8 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "instancebaseline", 256, 0, 0, 0);
    g_LightStylesTable_16073AED0 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "lightstyles", 64, 0, 0, 0);
    g_UserInfoTable_16073AED8 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "userinfo", 128, 0, 0, 0);
    g_ServerQueryInfoTable_16073AEE0 = g_ServerStringTables_16073AEC0->methods->CreateTable(
        g_ServerStringTables_16073AEC0, true, "server_query_info", 4, 0, 0, 0);

    auto* text = reinterpret_cast<char*>(&scratchStorage);
    for (int i = 0; i < 64; ++i)
    {
        Format_14047CBE0(text, sizeof(scratchStorage), "%i", i);
        auto* table = g_LightStylesTable_16073AED0;
        table->methods->AddString(table, true, text, -1, nullptr);
    }
    for (int i = 0; i < 128; ++i)
    {
        Format_14047CBE0(text, sizeof(scratchStorage), "%i", i);
        auto* table = g_UserInfoTable_16073AED8;
        table->methods->AddString(table, true, text, -1, nullptr);
    }
}
