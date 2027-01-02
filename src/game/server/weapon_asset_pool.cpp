#include <intrin.h>
#include "tier0/platform.h"

#include <string.h>
#include <cassert>
#include <climits>

namespace
{
struct WeaponAsset
{
    byte pad[6];
    char name[0x6f8 - 6];
    char pool[0xc00];
    unsigned used;
};
extern "C" void Error_140464C60(const char*, ...);
}

// @decomp va=0x140c725a0 symbol=AddWeaponString_140C725A0 status=cleaned name=AddWeaponString subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 AddWeaponString_140C725A0(WeaponAsset* asset, const char* text)
{
    unsigned offset = 0;
    const unsigned total = asset->used;
    assert(total <= sizeof(asset->pool));
    assert(!total || !asset->pool[total - 1]);
    while (offset != total)
    {
        const char* stored = asset->pool + offset;
        unsigned i = 0;
        while (text[i] == stored[i])
        {
            if (!text[i])
                goto complete;
            ++i;
        }
        while (stored[i])
            ++i;
        offset += i + 1;
    }
    _ReadBarrier();
    offset = asset->used;
    assert(strlen(text) < UINT_MAX - offset);
    unsigned size = unsigned(strlen(text)) + 1;
    unsigned end = offset + size;
    if (end <= sizeof(asset->pool))
    {
        memmove(asset->pool + offset, text, size);
        asset->used = end;
        goto complete;
    }
    else
    {
        Error_140464C60("Hit limit of %u string pool size on weapon asset '%s' allocating string '%s'.",
            unsigned(sizeof(asset->pool)), asset->name, text);
        return 0xffff;
    }

complete:
    return u16(offset);
}
