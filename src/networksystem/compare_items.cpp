#include "tier0/platform.h"

namespace
{
struct NetSortItem
{
    u8 pad00[0x08];
    s32 flag08;     // +0x08
    char name[0x85];// +0x0c
    u8 flag91;      // +0x91
    u8 flag92;      // +0x92
    u8 pad93[0x05];
    s32 priority;   // +0x98
    u8 pad9c[0x0c];
    s64 score;      // +0xa8
};
}

extern "C" int Compare_140466D30(const char*, const char*);

// @decomp va=0x14034e090 symbol=Net_CompareItems status=cleaned name=CompareItems subsys=network
extern "C" DECOMP_NOINLINE s32 Net_CompareItems(const NetSortItem** pa, const NetSortItem** pb)
{
    const NetSortItem* a = *pa;
    const NetSortItem* b = *pb;
    if (a->flag92)
        return -1;
    if (b->flag92)
        return 1;
    if (a->priority != b->priority)
        return s32(u32(a->priority) - u32(b->priority));
    if (a->flag08 != b->flag08)
    {
        if (!a->flag08)
            return -1;
        return 1;
    }
    if (a->flag91 != b->flag91)
        return a->flag91 ? -1 : 1;
    if (!a->score && !b->score)
        return Compare_140466D30(a->name, b->name);
    return (a->score > b->score) ? -1 : 1;
}
