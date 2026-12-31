// @decomp-ltcg
#include "tier0/index_bits.h"

#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

struct ModelHeader
{
    u8 pad00[0xa0];
    s32 count;      // +0xa0
    s32 tableOff;   // +0xa4
    u8 padA8[0xbc];
    s32 mapOff;     // +0x164
};

struct ModelOwner
{
    u8 pad00[0x08];
    ModelHeader* hdr; // +0x08
};

struct ModelEntry
{
    s32 nameOff;      // +0x00
    u8 pad04[0xb4];
}; // size 0xb8

}

// @decomp va=0x1401d7130 symbol=Model_FindEntryByName_1401D7130 status=cleaned name=Model_FindEntryByName subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Model_FindEntryByName_1401D7130(ModelOwner* self, const char* name)
{
    ModelHeader* hdr = self->hdr;
    const u8* map = (const u8*)hdr + hdr->mapOff;
    const ModelEntry* table = (const ModelEntry*)((const u8*)hdr + hdr->tableOff);
    s32 lo = 0;
    s32 hi = hdr->count - 1;
    while (lo <= hi)
    {
        s32 mid = (hi + lo) >> 1;
        s32 idx = map[IndexOps::ThroughSimd(mid)];
        const ModelEntry* e = &table[IndexOps::ThroughSimd(idx)];
        const char* entryName = (const char*)e + e->nameOff;
        s32 cmp = Compare_140466D30(entryName, name);
        if (cmp < 0)
            lo = mid + 1;
        else if (cmp > 0)
            hi = mid - 1;
        else
            return idx;
    }
    return -1;
}
