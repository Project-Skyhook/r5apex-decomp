// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct ScrollBar
{
    struct Methods
    {
        void* pad00[5];
        void (*GetBounds)(ScrollBar*, int*, int*, int*, int*);
    }* methods;
};
struct InnerTree
{
    struct Methods
    {
        void* (*GetPanel)(InnerTree*);
        void* pad08[74];
        ScrollBar* (*GetScrollBar)(InnerTree*);
        void* pad260[207];
        int (*GetColumnWidth)(InnerTree*, int);
    }* methods;
};
struct Panels
{
    struct Methods
    {
        void* pad00[3];
        void (*GetPos)(Panels*, void*, int*, int*);
    }* methods;
};
struct ListRow
{
    int unused[2];
    int y;
    int height;
    int flags;
};
struct TreeList
{
    char pad[0x280];
    InnerTree* tree;
    ListRow* rows;
    char pad2[0x1c];
    int left;
};
extern "C" Panels* g_Panels_14D40B358;
}

// @decomp va=0x14050ac60 symbol=TreeListCellBounds status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeListCellBounds(TreeList* self, int row, int col, int* y, int* left, int* height, int* right)
{
    int column = col;
    int offset = 0;
    int sum = 0;
    *y = self->rows[row].y;

    *height = self->rows[row].height;
    auto* tree = self->tree;
    auto* scroller = tree->methods->GetScrollBar(tree);
    if (scroller)
    {
        int scratchRow, scratchOffset, scratchHeight, scratchY;
        scroller->methods->GetBounds(scroller, &scratchRow, &scratchOffset, &scratchHeight, &scratchY);
        offset = scratchOffset;
    }
    if (column == -1)
    {
        *left = 1;
        *right = self->left - 2;
        return;
    }
    if (self->tree)
    {
        auto* panels = g_Panels_14D40B358;
        int parentX, parentY;
        panels->methods->GetPos(panels, self->tree->methods->GetPanel(self->tree), &parentX, &parentY);
        for (int i = 0; i != column; ++i)
            sum += self->tree->methods->GetColumnWidth(self->tree, i);
        sum += self->left;
        *left = sum + offset;
        *right = self->tree->methods->GetColumnWidth(self->tree, column) + *left;
        return;
    }
    *right = sum;
    *height = sum;
    *left = sum;
    *y = sum;
}
