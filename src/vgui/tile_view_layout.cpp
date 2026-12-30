#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct TileView
{
    u8 pad00[0x28c];
    s32 cellW;      // +0x28c
    s32 cellH;      // +0x290
    s32 cols;       // +0x294
    s32 rows;       // +0x298
    u32 pad29c;
    s32 firstIndex; // +0x2a0
    s32 itemCount;  // +0x2a4
    void* scrollBar; // +0x2a8
};
}

// @decomp va=0x1402c3da0 symbol=TileViewPanelEx_vfunc135 status=cleaned name=vgui::TileViewPanelEx::vfunc_135 subsys=vgui
extern "C" DECOMP_NOINLINE void TileViewPanelEx_vfunc135(TileView* self)
{
    self = reinterpret_cast<TileView*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));

    using IsReadyFn = bool (*)(TileView*);
    using PositionFn = void (*)(TileView*, s32, s32, s32);
    if (!(*reinterpret_cast<IsReadyFn**>(self))[0x7b8 / 8](self))
        return;
    for (s32 i = self->firstIndex; i < self->itemCount; ++i)
    {
        s32 rel = i - self->firstIndex;
        s32 row = rel / self->cols;
        s32 col = rel % self->cols;
        (*reinterpret_cast<PositionFn**>(self))[0x7a8 / 8](
            self, i, col * self->cellW, row * self->cellH);
    }
}
