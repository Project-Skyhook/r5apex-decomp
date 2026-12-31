// @decomp va=0x1401daf70 symbol=FilterBoneMask_1401DAF70 status=cleaned subsys=engine_core
#include "tier0/platform.h"
#include "tier0/index_bits.h"
#include <string.h>

namespace
{
struct ModelInner
{
    u8 pad00[0xa0];
    u32 count; // +0xa0
};

struct ModelData
{
    u8 pad00[0x08];
    ModelInner* inner; // +0x08
    u8 pad10[0x48 - 0x10];
    u32 flags[1];      // +0x48
};

struct OutMask
{
    u8 indices[0x100]; // +0x00
    u32 count;         // +0x100
    u32 bits[8];       // +0x104
};
} // namespace

extern "C" DECOMP_NOINLINE void FilterBoneMask_1401DAF70(OutMask* out, const ModelData* data, u32 includeMask, u32 excludeMask)
{
    u32* bits = out->bits;
    if (bits)
    {
        memset(bits, 0, 32);
    }
    out->count = 0;
    u32 total = data->inner->count;
    for (s32 i = 0; static_cast<u32>(i) != total; ++i)
    {
        u32 f = data->flags[i];
        if ((f & includeMask) && !(f & excludeMask))
        {
            out->indices[out->count++] = static_cast<u8>(i);
            out->bits[i >> 5] |= IndexOps::ThroughCarry(1u) << (i & 31);
        }
    }
}
