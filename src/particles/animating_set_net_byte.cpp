#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalVars
{
    u8 pad00[0x78];
    u8* slots;
};
extern "C" GlobalVars* g_Globals_14D4EC368;

struct NetByteEnt
{
    u8 pad00[0x58];
    s16 edictIdx;
    u8 pad5a[0xcfd - 0x5a];
    volatile u8 skipDirty;
    u8 padCFE[0x13b5 - 0xcfe];
    u8 arr13b5[1];
};
extern "C" void MarkChanged_140B5DFD0(NetByteEnt* self, s32 bits);
}

// @decomp va=0x140b438d0 symbol=AnimEnt_SetByte13B5_140B438D0 status=cleaned name=AnimEnt_SetByte subsys=particles
extern "C" DECOMP_NOINLINE void AnimEnt_SetByte13B5_140B438D0(NetByteEnt* self, s32 idx, u8 val)
{
    if (self->arr13b5[idx] != val)
    {
        if (self->edictIdx != -1)
            _InterlockedOr16(reinterpret_cast<volatile s16*>(g_Globals_14D4EC368->slots + 0x40) + self->edictIdx, 0x200);
        self = reinterpret_cast<NetByteEnt*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        self->arr13b5[idx] = val;
        if (!self->skipDirty)
            MarkChanged_140B5DFD0(self, 8);
    }
}
