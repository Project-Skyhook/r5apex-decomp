#include "tier0/platform.h"

extern "C" bool BaseTraceShouldHit_140C412D0(u8*, u8*, u8*, s32, s32);

// @decomp va=0x140c41670 size=60 symbol=TraceFilter_RejectFlag25_140C41670 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TraceFilter_RejectFlag25_140C41670(u8* self, u8* ent, s32 mask)
{
    u32 flags = *reinterpret_cast<u32*>(ent + 0x230);
    if (!(u8(~(flags >> 25)) & 1))
        return false;
    return BaseTraceShouldHit_140C412D0(ent, *reinterpret_cast<u8**>(self + 0x10),
        *reinterpret_cast<u8**>(self + 0x18), mask, *reinterpret_cast<s32*>(self + 0x20));
}
