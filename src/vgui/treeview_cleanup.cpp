// @decomp-flags /d2ssa-sdsu-trees- /d2ssa-pre-
#include "tier1/utl_buffer_purge.h"

using namespace BufferCleanup;

namespace TreeCleanup
{
struct PanelVector
{
    Buffer memory;
    int count;
    FORCEINLINE void Clear()
    {
        count = 0;
        // The vector and the underlying memory each release their storage.
        Purge(memory);
        Purge(memory);
    }
};
struct Tree
{
    const char* table;
    byte panel[0x274];
    byte flags;
    byte gap[3];
    Buffer nodes;
    byte state[0x38];
    void* images;
    byte layout[24];
    PanelVector selection;
};

extern const char vtable_14138FFA0[];
extern void ClearItems_1404BA520(Buffer*);
extern void DestroyPanel_1404C3050(void*);
extern void DestroyImages_1404AFBB0(void*);
}
using namespace TreeCleanup;

// @decomp va=0x1405079e0 symbol=DestroyTree_1405079E0 status=matched name=sub_1405079e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyTree_1405079E0(Tree* self)
{
    self->table = vtable_14138FFA0;
    if (self->images)
    {
        if (self->flags & 4)
            DestroyImages_1404AFBB0(self->images);
        self->images = nullptr;
    }
    self->selection.Clear();
    ClearItems_1404BA520(&self->nodes);
    Purge(self->nodes);
    DestroyPanel_1404C3050(self);
}
