#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <string.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 32>;
struct Surface
{
    byte reserved[0x101f0];
    u16* keys;
    byte padding[0x18];
    Tree tree;
};
extern "C" UtlTree::RBNode<int, 32>* Links_140226540(Tree*, int);
extern "C" void EnsureTable_14047FDC0();
extern "C" void* g_Table_14D40E7D0;
extern "C" const char* GetNetworkSymbolName_14033D690(void*, u16*);
}

// @decomp va=0x1405441c0 symbol=Surface_LookupSymbolName status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* Surface_LookupSymbolName(Surface* self, void* key)
{
    if (!key)
        goto empty;
    {
        auto& tree = self->tree;
        struct alignas(16) Search { void* name; };
        Search search;
        search.name = key;
        int index = tree.m_Root;
        while (index != -1)
        {
            if (tree.m_LessFunc(&search, tree.m_pElements[index].m_pad))
                index = Links_140226540(&tree, index)->m_Left;
            else if (tree.m_LessFunc(tree.m_pElements[index].m_pad, &search))
                index = Links_140226540(&tree, index)->m_Right;
            else
                break;
        }
        if (index == -1)
            goto empty;
        int slot;
        memcpy(&slot, self->tree.m_pElements[index].m_pad + 8, sizeof(slot));
        u16 id = self->keys[slot];
        EnsureTable_14047FDC0();
        return GetNetworkSymbolName_14033D690(g_Table_14D40E7D0, &id);
    }
empty:
    return "";
}
