// Source Engine materialsystem: LookupEntry implementation.
#include <intrin.h>
// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

namespace
{
struct TextureEntry
{
    unsigned id;
    u16 next;
    u16 state;

    TextureEntry()
    {
        _ReadWriteBarrier();
        id = ~0u;
        next = 0xffff;
        state = 1;
    }
};
struct Node
{
    TextureEntry entry;
    byte storage[16];
};
struct Table
{
    void* compare;
    Node* nodes;
};
}

// @decomp va=0x1403e7710 symbol=LookupEntry_1403E7710 status=cleaned name=LookupEntry subsys=rendering
extern "C" DECOMP_NOINLINE TextureEntry* LookupEntry_1403E7710(Table* table, u16 index)
{
    static TextureEntry empty;
    if (index != 0xffff)
        return &table->nodes[index].entry;
    return &empty;
}

// @decomp va=0x1403e7b80 symbol=LookupEntry_1403E7B80 status=cleaned name=LookupEntry subsys=rendering
extern "C" DECOMP_NOINLINE TextureEntry* LookupEntry_1403E7B80(Table* table, u16 index)
{
    static TextureEntry empty;
    if (index != 0xffff)
        return &table->nodes[index].entry;
    return &empty;
}
