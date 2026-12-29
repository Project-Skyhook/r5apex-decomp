// Source Engine: CNetworkStringTableContainer::FindTable performs case-insensitive lookup by table name.

#include "tier0/platform.h"

namespace NetworkTables
{
struct Table
{
    virtual void Slot0() = 0;
    virtual const char* GetTableName() = 0;
};
struct Container
{
    byte pad[0x18];
    Table** tables;
    byte reserved[16];
    int count;
};
static FORCEINLINE int Compare(const char* left, const char* right)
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
using namespace NetworkTables;

// @decomp va=0x14025e550 symbol=FindNetworkTable_14025E550 status=cleaned name=CNetworkStringTableContainer::FindTable subsys=engine_core
extern "C" DECOMP_NOINLINE Table* FindNetworkTable_14025E550(const Container* container, const char* name)
{
    for (int i = 0; i < container->count; ++i)
    {
        if (!Compare(name, container->tables[i]->GetTableName()))
            return container->tables[i];
    }
    return nullptr;
}
