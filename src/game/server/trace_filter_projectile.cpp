#include <intrin.h>
#include "tier0/platform.h"

extern "C" bool CTraceFilterEntity_ShouldHit_140C41890(u8*, u8*, int);

// @decomp va=0x140c41990 size=142 symbol=CTraceFilterProjectile_ShouldHitEntity_140C41990 status=cleaned name=CTraceFilterProjectile::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterProjectile_ShouldHitEntity_140C41990(u8* self, u8* ent, s32 contentsMask)
{
    u8* ownerInput = *reinterpret_cast<u8**>(self + 0xd8);
    u64 ownerBits;
    _addcarry_u64(0, reinterpret_cast<u64>(ownerInput), 0, &ownerBits);
    u8* owner = reinterpret_cast<u8*>(ownerBits);
    if (!owner)
        return true;
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(owner) + 0x378))(owner) &&
        (u8(*reinterpret_cast<u32*>(owner + 0xd8) >> 18) & 1))
    {
        if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
            return false;
        if ((u8(*reinterpret_cast<u32*>(ent + 0xd8) >> 7) & 1))
            return true;
    }
    return CTraceFilterEntity_ShouldHit_140C41890(self, ent, contentsMask);
}
