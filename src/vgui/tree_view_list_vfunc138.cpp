// @decomp va=0x14050b0d0 symbol=CTreeViewListControl_vfunc138_14050B0D0 size=349 subsys=vgui_and_input status=cleaned
// Updates scrollbars and row positions for a tree view list control.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace TreeViewList_14050B0D0
{

struct IVGuiSurface
{
    void** vtable;
};

struct RowSpan
{
    u32 pad00;
    s32 height;     // +0x04
    u32 pad08;
    s32 endY;       // +0x0c
    u32 pad10;
};
static_assert(sizeof(RowSpan) == 0x14, "RowSpan size");

struct TreeViewListControl
{
    void** vtable;        // +0x000
    u8 pad008[0x280];
    RowSpan* m_pRows;     // +0x288
    u8 pad290[0x10];
    s32 m_nRowCount;      // +0x2a0
    u8 pad2a4[0x24];
    s32 m_nColCount;      // +0x2c8
    u32 pad2cc;
    u32 m_hVPanel;        // +0x2d0
};

extern "C" IVGuiSurface* g_pVGui_14D40B3B0;

} // namespace TreeViewList_14050B0D0

extern "C" DECOMP_NOINLINE void CTreeViewListControl_vfunc138_14050B0D0(
    TreeViewList_14050B0D0::TreeViewListControl* self)
{
    using namespace TreeViewList_14050B0D0;
    using FnInvalidate = void (*)(IVGuiSurface*, u32);
    using FnDoLayout = void (*)(TreeViewListControl*);
    using FnGetCol = void (*)(TreeViewListControl*, s32, s32, s32*, s32*, s32*, s32*);
    using FnSetPos = void (*)(IVGuiSurface*, s32, s32, s32, s32);

    reinterpret_cast<FnInvalidate>(g_pVGui_14D40B3B0->vtable[0x68 / 8])(g_pVGui_14D40B3B0, self->m_hVPanel);
    reinterpret_cast<FnDoLayout>(self->vtable[0x7d8 / 8])(self);

    s32 rowCount = self->m_nRowCount;
    if (rowCount <= 0)
        return;

    s32 lastEndY = self->m_pRows[rowCount - 1].endY;
    s32 lastX = 0;

    for (s32 col = 0; col < self->m_nColCount; ++col)
    {
        s32 x, y, w, h;
        reinterpret_cast<FnGetCol>(self->vtable[0x7b8 / 8])(self, 0, col, &h, &w, &y, &x);
        lastX = x;
        reinterpret_cast<FnSetPos>(g_pVGui_14D40B3B0->vtable[0xa0 / 8])(
            g_pVGui_14D40B3B0, 0, lastX, lastEndY + 1, lastX);
    }

    s32 yAcc = 0;
    for (s32 row = 0; row < self->m_nRowCount; ++row)
    {
        reinterpret_cast<FnSetPos>(g_pVGui_14D40B3B0->vtable[0xa0 / 8])(
            g_pVGui_14D40B3B0, yAcc, 0, yAcc, lastX);
        yAcc += PointerOps::ThroughCarry(self->m_pRows)[row].height;
    }

    reinterpret_cast<FnSetPos>(g_pVGui_14D40B3B0->vtable[0xa0 / 8])(
        g_pVGui_14D40B3B0, yAcc, 0, yAcc, lastX);
}
