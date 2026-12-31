// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" void BaseUpdate_14061DF10(u8*, int);
extern "C" void RefreshEntity_1407D7880(u8*);

static FORCEINLINE u8* ApplyClientFade(u8* self, int type)
{
    BaseUpdate_14061DF10(self, type);
    bool special;
    if (self[0xa16])
    {
        u32 shifted = *reinterpret_cast<volatile u32*>(self + 0x37c) >> 2;
        if (static_cast<u8>(shifted) & 1)
        {
            special = false;
        }
        else
        {
            _ReadBarrier();
            special = true;
        }
    }
    else
    {
        special = false;
    }
    u8* entity = self - 0x18;
    using Set = void (*)(u8*, float);
    (*reinterpret_cast<Set**>(entity))[0x3a0 / 8](entity, static_cast<float>(special ? -1293 : -1));
    return entity;
}

// @decomp va=0x1406939c0 symbol=UpdateClientFade_1406939C0 status=cleaned name=UpdateClientFade subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClientFade_1406939C0(u8* self, int type)
{
    u8* entity = ApplyClientFade(self, type);
    if (type == 1)
        RefreshEntity_1407D7880(entity);
}

// @decomp va=0x14062b840 symbol=UpdateBreakableClientFade_14062B840 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateBreakableClientFade_14062B840(u8* self, int type)
{
    ApplyClientFade(self, type);
}
