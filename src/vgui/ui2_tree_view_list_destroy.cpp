// Source Engine vgui: DeleteTreeViewList implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct Vector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct TreeViewList
{
    byte panel[0x288];
    Vector rows;
    byte rowLayout[8];
    Vector selection;
    byte state[8];
};
static_assert(sizeof(TreeViewList) == 0x2d8, "Tree view list size");

extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x14050a920 symbol=DeleteTreeViewList_14050A920 status=cleaned name=DeleteTreeViewList subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeViewList* DeleteTreeViewList_14050A920(TreeViewList* list, unsigned flags)
{
    list->selection.Destroy();
    list->rows.Destroy();
    DestroyPanel_1404C3050(list);
    if (flags & 1)
        Delete_14117FCF0(list, sizeof(*list));
    return list;
}
