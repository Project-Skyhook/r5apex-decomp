// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Highlight { u8 reserved[0x1e0]; u32 slots[8]; };
struct Entity
{
    u8 reserved[0x3a4];
    int type;
    u32 contents;
    u8 gap[0xae8-0x3ac];
    u64 channels;
};
}

extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140b5a590 symbol=ServerState_HighlightIndex status=cleaned name=ServerState_HighlightIndex subsys=particles
extern "C" DECOMP_NOINLINE int ServerState_HighlightIndex(Highlight* self, int index)
{
    if (u32(index) <= 7)
    {
        u32 packed;
        _addcarry_u32(0, self->slots[index], 0, &packed);
        return (packed >> 24) & 63;
    }
    Error_1408DDB70("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, index);
    return 0;
}

// @decomp va=0x140b5cb00 symbol=ServerState_CanCollide_140B5CB00 status=cleaned name=ServerState_CanCollide_140B5CB00 subsys=particles
extern "C" DECOMP_NOINLINE bool ServerState_CanCollide_140B5CB00(Entity* self, Entity* other, int, u32 mask)
{
    if ((mask & 0xeb0000) && !(self->contents & mask))
        return false;
    if (self->type == 1 && !(mask & 0x4000000))
        return false;
    if (other)
    {
        u64 channels;
        _addcarry_u64(0, other->channels, 0, &channels);
        if (!(self->channels & channels))
            return false;
    }
    return true;
}
