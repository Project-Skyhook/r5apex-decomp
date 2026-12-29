// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// VGUI ListPanel scroll helper requiring /fp:precise.

#include <stdint.h>
#include "tier0/platform.h"

typedef uint8_t u8;
typedef int32_t s32;

struct ListPanel_vfp {
    void** vtbl;
    u8 pad08[0x340];
    s32 m_nHeight348;      // +0x348
    u8 pad34C[0x2C];
    void*** m_pSub378;     // +0x378
};

// @decomp va=0x1404b54f0 size=80 status=cleaned symbol=ListPanel__vfunc_309_vfp
extern "C" DECOMP_NOINLINE s32 ListPanel__vfunc_309_vfp(ListPanel_vfp* self) {
    using GetRatioFn = float (__fastcall*)(ListPanel_vfp*);
    using GetPosFn = s32 (__fastcall*)(void*);
    s32 h = self->m_nHeight348;
    if (reinterpret_cast<GetRatioFn>(self->vtbl[0x9A0 / 8])(self) < static_cast<float>(h)) {
        return reinterpret_cast<GetPosFn>(self->m_pSub378[0][0x780 / 8])(self->m_pSub378);
    }
    return 0;
}
