#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Symbol
{
    u16 pool, offset;
};
struct Table
{
    byte tree[48];
    bool insensitive;
    u16 hash;
    const char* search;
    byte** pools;
};
extern "C" int Compare_140466D30(const char*, const char*);
}

// @decomp va=0x14047ff00 symbol=SymbolLess_14047FF00 status=cleaned name=CUtlSymbolTable::Less subsys=engine_core
extern "C" DECOMP_NOINLINE bool SymbolLess_14047FF00(const Table* table, const Symbol& a, const Symbol& b)
{
    unsigned ha, hb;
    const char* left;
    const char* right;
    if (a.pool == 0xffff && a.offset == 0xffff)
    {
        left = table->search;
        ha = table->hash;
    }
    else
    {
        left = reinterpret_cast<const char*>(table->pools[a.pool] + 16 + a.offset);
        ha = *reinterpret_cast<const u16*>(left);
        left += 2;
    }
    if (b.pool == 0xffff && b.offset == 0xffff)
    {
        right = table->search;
        hb = table->hash;
    }
    else
    {
        right = reinterpret_cast<const char*>(table->pools[b.pool] + 16 + b.offset);
        hb = *reinterpret_cast<const u16*>(right);
        right += 2;
    }
    if (ha == hb)
    {
        if (!left)
        {
            if (right)
                return true;
            goto equal;
        }
        if (!right)
            goto equal;
        if (!table->insensitive)
            return strcmp(left, right) < 0;
        return static_cast<unsigned>(Compare_140466D30(left, right)) >> 31;
    equal:
        return false;
    }
    return ha < hb;
}
