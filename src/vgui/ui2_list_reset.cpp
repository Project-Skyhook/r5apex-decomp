// Source Engine vgui: vgui::CTreeViewListControl::ResetTreeViewRows implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct ListRows
{
    BufferCleanup::Buffer storage;
    int count;
};

struct TreeViewList
{
    struct Methods
    {
        void* reserved[72];
        void (*InvalidateLayout)(TreeViewList*, bool, bool);
    }* methods;
    byte fields[0x280];
    ListRows rows;
};
extern "C" int InsertRecords_14050B4D0(ListRows*, int, int);
}

// @decomp va=0x14050ab30 symbol=ResetTreeViewRows_14050AB30 status=cleaned name=vgui::CTreeViewListControl::ResetTreeViewRows subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ResetTreeViewRows_14050AB30(TreeViewList* list, int count)
{
    ListRows& rows = list->rows;
    rows.count = 0;
    BufferCleanup::Purge(rows.storage);
    rows.count = 0;
    InsertRecords_14050B4D0(&rows, 0, count);
    list->methods->InvalidateLayout(list, false, false);
}
