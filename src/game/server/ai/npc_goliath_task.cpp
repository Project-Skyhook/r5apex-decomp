#include "tier0/platform.h"
#include <intrin.h>

extern "C" int GetTargetIndex_140CCEBD0(u8*, int);
extern "C" void CAI_BehaviorHost_Forward118(u8*, const s32*);
extern "C" void StopActorBehavior_140F0C730(u8*);

// @decomp va=0x140d71340 size=94 symbol=CNPC_Goliath_StartTask_140D71340 status=cleaned name=CNPC_Goliath::vfunc_402 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Goliath_StartTask_140D71340(u8* self, const s32* pTask)
{
    u64 address;
    _addcarry_u64(0, 0, u64(self), &address);
    self = reinterpret_cast<u8*>(address);
    switch (*pTask)
    {
    case 0x80:
    case 0x8a:
        break;
    case 0x8b:
        if (GetTargetIndex_140CCEBD0(self, 0xd5) != -1)
            return;
        break;
    default:
        CAI_BehaviorHost_Forward118(self, pTask);
        return;
    }
    StopActorBehavior_140F0C730(self + 0x5e20);
    if (*reinterpret_cast<s32*>(self + 0x5994) != 4)
        *reinterpret_cast<s32*>(self + 0x5994) = 3;
}
