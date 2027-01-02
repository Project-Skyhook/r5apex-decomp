#include "tier0/platform.h"

namespace
{
struct TileViewPanelObj
{
    using ContainsPoint = bool (*)(TileViewPanelObj*, s32, s32);
    ContainsPoint* vtable;
    u8 pad08[0x284];
    s32 cellW;      // +0x28c
    s32 cellH;      // +0x290
    s32 cols;       // +0x294
    s32 rows;       // +0x298
    u32 pad29c;
    s32 firstIndex; // +0x2a0
    s32 itemCount;  // +0x2a4
};
}

// @decomp va=0x1402c3820 symbol=TileViewPanelEx_GetItemAtPos status=cleaned name=vgui::TileViewPanelEx::vfunc_241 subsys=network
extern "C" DECOMP_NOINLINE int TileViewPanelEx_GetItemAtPos(TileViewPanelObj* self, s32 x, s32 y, s32* outIdx)
{
    *outIdx = -1;
    if (!self->vtable[0x7b8 / 8](self, x, y))
        return false;
    s32 col = x / self->cellW;
    s32 row = y / self->cellH;

    if (col >= self->cols)
        return false;
    if (row > self->rows)
        return false;
    s32 idx = row * self->cols + self->firstIndex + col;
    if (idx >= self->itemCount)
        return false;
    *outIdx = idx;
    return true;
}
