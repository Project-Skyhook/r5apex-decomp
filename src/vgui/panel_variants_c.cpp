// CVGuiTree, CMessageCharsPanel, and CHudSubtitles lifecycle helpers
#include "tier0/platform.h"

namespace
{
struct TreeNode
{
    void* item;
    int previous;
    int next;
};

struct TreeView
{
    u8 pad[0x280];
    TreeNode* nodes;
    int capacity;
    u8 reserved[0x20];
    int lastIndex;
};
}

static FORCEINLINE bool IsValidTreeItem(TreeView* self, int id)
{
    if (u32(id) >= u32(self->capacity))
        return false;
    if (id > self->lastIndex)
        return false;
    TreeNode* nodes = self->nodes;
    // The second eight-byte slot in each entry holds the two list links.
    struct Links { int previous, next; };
    static_assert(sizeof(*nodes) == 2 * sizeof(Links), "Invalid entry stride");
    auto& link = reinterpret_cast<const Links*>(nodes)[static_cast<ptrdiff_t>(id) * 2 + 1];
    return link.previous != id || link.next == id;
}

// @decomp va=0x140508a10 symbol=CVGuiTree_IsValidItem status=cleaned name=CVGuiTree::vfunc_269 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CVGuiTree_IsValidItem(TreeView* self, int id)
{
    return IsValidTreeItem(self, id);
}

// @decomp va=0x14074e670 symbol=CMessageCharsPanel_UpdateVisibility status=cleaned name=CMessageCharsPanel::vfunc_33 subsys=client_entities
extern "C" DECOMP_NOINLINE void CMessageCharsPanel_UpdateVisibility(void*** panel)
{
    using ShouldDraw = bool (*)(void*);
    using SetVisible = void (*)(void*, bool);
    void** methods = *panel;
    bool visible = reinterpret_cast<ShouldDraw>(methods[0x788 / 8])(panel);
    reinterpret_cast<SetVisible>(methods[0x130 / 8])(panel, visible);
}

// @decomp va=0x1406fa900 symbol=CHudSubtitles_Shutdown status=cleaned name=CHudSubtitles::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudSubtitles_Shutdown(u8* self)
{
    auto& panel = *reinterpret_cast<void****>(self + 0x328);
    if (panel)
    {
        using Destroy = void (*)(void*, unsigned);
        reinterpret_cast<Destroy>((*panel)[0x128 / 8])(panel, 1);
    }
    panel = nullptr;
}
