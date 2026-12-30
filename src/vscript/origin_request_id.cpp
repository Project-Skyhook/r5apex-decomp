#include "tier0/platform.h"

struct OriginRequestState
{
    u8  pad00[0x368];
    u32 x;       // +0x368
    u32 y;       // +0x36c
    u32 z;       // +0x370
    u32 c;       // +0x374
    u64 counter; // +0x378
};

// @decomp va=0x1410ac720 symbol=OriginNextRequestId_1410AC720 status=cleaned subsys=squirrel_vm
extern "C" DECOMP_NOINLINE u64 OriginNextRequestId_1410AC720(OriginRequestState* self)
{
    u32 x1 = self->x * 0x12bf507du + 0x12d687u;
    self->x = x1;

    u32 y0 = self->y;
    u32 y1 = y0 ^ (y0 << 5);
    u32 y2 = y1 ^ (y1 >> 7);
    u32 y3 = y2 ^ (y2 << 22);
    self->y = y3;

    u64 t = static_cast<u64>(0xfffa2849u) * self->z + self->c;
    self->z = static_cast<u32>(t);
    self->c = static_cast<u32>(t >> 32);

    u32 v = y3 + self->z + x1;
    ++self->counter;
    return (((self->counter ^ 0x85du) << 12) + ((v & 0xfffff000u) << 8) + (v & 0xfffu)) & 0x7fffffffULL;
}
