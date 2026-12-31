#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Node
{
    byte pad[16];
    int value;
    byte reserved[10];
    u8 type;
    byte tail;
};
struct Table
{
    unsigned count;
    unsigned pad;
    u64 data;
};
extern "C" void FindNode_1401F0EC0(Table*, Node**, const char*);
}

// @decomp va=0x1401efa60 symbol=Engine_LookupCodeFlag status=cleaned name=Engine_LookupCodeFlag subsys=engine_core
extern "C" DECOMP_NOINLINE int Engine_LookupCodeFlag(Table* table, Node* hint)
{
    if (table)
    {
        FindNode_1401F0EC0(table, &hint, "code");
        auto* base = reinterpret_cast<Node*>(table->data & 0xffffffffffffull);
        auto* end = base + table->count;
        if (hint == end)
            return 0;
        u8 mask;
        _addcarry_u8(0, hint->type >> 5, 0, &mask);
        if (mask & 1)
            return hint->value;
    }
    return 0;
}
