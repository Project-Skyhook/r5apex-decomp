#include <intrin.h>
// @decomp-ltcg
#include "tier1/stricmp.h"

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

namespace
{
struct Item
{
    u8 pad[0x1e8];
    const char* name;
    u8 reserved[0x10];
    size_t count;
};
struct Record
{
    u8 pad[0x98];
    Item* item;
};
}

// @decomp va=0x140732de0 symbol=CompareClientRecords_140732DE0 status=cleaned name=CompareClientRecords subsys=client_entities
extern "C" DECOMP_NOINLINE int CompareClientRecords_140732DE0(Record** left, Record** right)
{
    Item* a = (*left)->item;
    Item* bInput = (*right)->item;
    u64 bBits;
    _addcarry_u64(0, reinterpret_cast<u64>(bInput), 0, &bBits);
    Item* b = reinterpret_cast<Item*>(bBits);
    if (a == b)
        return 0;
    const char* first = "";
    const char* second = first;
    if (b->count)
        second = b->name;
    if (a->count)
        first = a->name;
    int order = Compare_140466D30(first, second);
    if (order)
        return order;
    return a < b ? -1 : 1;
}
