#include "tier1/utlvector.h"
#include <intrin.h>

namespace
{
struct Column
{
    void* header;
    byte reserved[0x70];
};

extern "C" int VGuiPanel_GetWide(void*);

struct ListPanelBoundsVtbl
{
    void* pad0[308];
    float (*GetVisibleRowCount)(void* self);                        // +0x9a0
    s32 (*GetFirstVisibleRow)(void* self);                          // +0x9a8
};

struct ListPanelBounds
{
    ListPanelBoundsVtbl* vtbl;
    u8 pad08[0x280];
    Column* columns;             // +0x288 (stride 0x78)
    u8 pad290[0x40];
    CUtlVector<u8> colOrder;
    u8 pad2F0[0x58];
    s32 rowCount;            // +0x348
    u8 pad34c[0x40];
    s32 rowHeight;           // +0x38c
    u8 pad390[0x44];
    s32 padX;                // +0x3d4
    s32 padY;                // +0x3d8

    FORCEINLINE int ColumnWidth(int index) const
    {
        Column* column = &columns[colOrder[index]];
        _ReadBarrier();
        return VGuiPanel_GetWide(column->header);
    }
};
}

// @decomp va=0x1404b4530 symbol=ListPanel_CellBounds_1404B4530 status=cleaned name=vgui::ListPanel::GetCellBounds subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool ListPanel_CellBounds_1404B4530(ListPanelBounds* self, s32 row, s32 col, s32* outX, s32* outY, s32* outW, s32* outH)
{
    if (col < 0 || col >= self->colOrder.Count() || row < 0 || row >= self->rowCount)
        return false;

    s32 firstRow = self->vtbl->GetFirstVisibleRow(self);
    if (row < firstRow || static_cast<float>(row) >= self->vtbl->GetVisibleRowCount(self) + static_cast<float>(firstRow))
        return false;

    *outY = self->padY;
    *outY = (row - firstRow) * self->rowHeight + *outY;
    s32 i = 0;
    *outH = self->rowHeight;
    *outX = self->padX;
    for (; i < col; ++i)
    {
        *outX += self->ColumnWidth(i);
    }
    *outW = self->ColumnWidth(i);
    return true;
}
