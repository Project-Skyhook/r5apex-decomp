#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Command
{
    int source;
    int argc;
    byte reserved[0x408];
    const char* argv[64];
};

struct Table
{
    struct Methods
    {
        void* reserved[3];
        int (*Count)(Table*);
        void* pad[6];
        const char* (*GetString)(Table*, int);
    }* methods;
};

struct Container
{
    struct Methods
    {
        void* reserved[3];
        Table* (*FindTable)(Container*, const char*);
    }* methods;
};

extern "C" Container* g_ClientStringTables_14180A3D0;
extern "C" byte g_ClientModelPrecache_14180A090[];
extern "C" byte g_ModelPrecacheConfig_14182EAA8[];
extern "C" int CompareString_1411C3A50(const char*, const char*);
extern "C" void FindPrecachedModel_1402D9CF0(void*, const char*);
}

// @decomp va=0x1402c2300 symbol=ModelPrecacheCommand_1402C2300 status=cleaned name=sub_1402c2300 subsys=network
extern "C" DECOMP_NOINLINE void ModelPrecacheCommand_1402C2300(const Command* command)
{
    if (command->argc == 2)
    {
        const char* model = command->argv[1];
        if (model)
            FindPrecachedModel_1402D9CF0(g_ClientModelPrecache_14180A090, model);
    }
    else
    {
        const char* name = "modelprecache";
        const void* config = CompareString_1411C3A50(name, name) ? nullptr : g_ModelPrecacheConfig_14182EAA8;
        auto* tables = g_ClientStringTables_14180A3D0;
        Table* table;
        if (!tables)
            table = nullptr;
        else
            table = tables->methods->FindTable(tables, name);
        if (config && table)
        {
            int count = table->methods->Count(table);
            for (int i = 0; i < count; ++i)
                table->methods->GetString(table, i);
        }
    }
}

// @decomp va=0x1402d9cf0 symbol=FindPrecachedModel_1402D9CF0 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void FindPrecachedModel_1402D9CF0(void* context, const char* name)
{
    if (*name)
    {
        auto* data = static_cast<byte*>(context);
        int result = CompareString_1411C3A50("modelprecache", name);
        _ReadWriteBarrier();
        const void* config = data + 0x24A18;
        if (result)
            config = nullptr;
        auto* tables = *reinterpret_cast<Container**>(data + 0x340);
        Table* table;
        if (!tables)
            table = nullptr;
        else
            table = tables->methods->FindTable(tables, name);
        if (config && table)
        {
            int count = table->methods->Count(table);
            for (int i = 0; i < count; ++i)
                table->methods->GetString(table, i);
        }
    }
}
