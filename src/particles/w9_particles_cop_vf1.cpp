// Wave 9 - Side A particles: C_OP_RestartAfterDuration::vfunc_5.
// @decomp-flags /fp:precise

#include "tier0/platform.h"

extern "C" {
extern const f32 g_RandomFloatsW9[4096];
}

// @decomp va=0x140add4b0 symbol=COP_RestartAfterDuration_vf5W9 status=cleaned name=C_OP_RestartAfterDuration::vfunc_5 subsys=particles
extern "C" void COP_RestartAfterDuration_vf5W9(u8* pOp, u8* pColl, u8* pOut)
{
    f32 flMin = *reinterpret_cast<f32*>(pOp + 0x70);
    f32 flMax = *reinterpret_cast<f32*>(pOp + 0x74);
    u32 nIdx = (*reinterpret_cast<u32*>(pColl + 0x700))++;
    u32 nSlot = (*reinterpret_cast<u32*>(pColl + 0x704) + nIdx) & 0xFFFu;
    *reinterpret_cast<s32*>(pOut) = 0;
    *reinterpret_cast<f32*>(pOut + 4) = flMin + (flMax - flMin) * g_RandomFloatsW9[nSlot];
}
