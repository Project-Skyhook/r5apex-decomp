#include "tier0/platform.h"
#include <intrin.h>

extern "C" void SetMovement_140CFA4A0(u8* self, s32 state, u8 sub);
extern "C" void SetCollisionType_140B72690(u8* coll, u32 flags);

// @decomp va=0x140d8bf60 size=61 symbol=CPhysExplosion_OnReset_140D8BF60 status=cleaned name=CPhysExplosion::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPhysExplosion_OnReset_140D8BF60(u8* self)
{
    SetMovement_140CFA4A0(self, 0, 0);
    SetCollisionType_140B72690(self + 0x328, 0);
    *reinterpret_cast<u64*>(self + 0x68) = 0;
    *reinterpret_cast<s32*>(self + 0xb24) = 0;
    _WriteBarrier();
    *reinterpret_cast<s32*>(self + 0xb28) = -1;
}
