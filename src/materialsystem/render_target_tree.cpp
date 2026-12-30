// Render target tree cleanup and refresh helper.
#include "tier1/utl_tree_ops.h"

namespace RenderTargetTree
{
struct NodeObj
{
    void** vtbl;
};

using Links = UtlTree::RBNode<u16, 24>;
using TreeMap = UtlTree::CUtlRBTree<u16, 24>;

struct Entry
{
    u16 left, right, parent, tag;
    NodeObj* obj;
    u64 pad10;
};

static_assert(sizeof(Entry) == sizeof(Links), "Render tree node size");

struct RenderMgr
{
    u8 pad0[0x3d0];
    TreeMap map; // +0x3d0
};

extern "C" Links* TreeLinks_1403B2D20(TreeMap*, u16);
extern "C" void RefreshRenderTargets_1403E63F0();

static FORCEINLINE u16 First(TreeMap* tree)
{
    u16 i = tree->m_Root;
    while (TreeLinks_1403B2D20(tree, i)->m_Left != 0xffff)
        i = TreeLinks_1403B2D20(tree, i)->m_Left;
    return i;
}

static FORCEINLINE u16 Next(TreeMap* tree, u16 i)
{
    if (TreeLinks_1403B2D20(tree, i)->m_Right != 0xffff)
    {
        i = TreeLinks_1403B2D20(tree, i)->m_Right;
        while (TreeLinks_1403B2D20(tree, i)->m_Left != 0xffff)
            i = TreeLinks_1403B2D20(tree, i)->m_Left;
        return i;
    }
    u16 parent = TreeLinks_1403B2D20(tree, i)->m_Parent;
    while (TreeLinks_1403B2D20(tree, TreeLinks_1403B2D20(tree, i)->m_Parent)->m_Right == i)
    {
        i = parent;
        if (i == 0xffff)
            break;
        parent = TreeLinks_1403B2D20(tree, i)->m_Parent;
    }
    return parent;
}
}

// @decomp va=0x1403c0880 status=cleaned name=CMaterialSystem::vfunc_97 subsys=rendering symbol=ClearRenderTree_1403C0880
extern "C" DECOMP_NOINLINE void ClearRenderTree_1403C0880(RenderTargetTree::RenderMgr* self)
{
    RenderTargetTree::TreeMap* map = &self->map;
    u16 i = RenderTargetTree::First(map);
    while (i != 0xffff)
    {
        RenderTargetTree::NodeObj* obj = reinterpret_cast<RenderTargetTree::Entry*>(self->map.m_pElements)[i].obj;
        i = RenderTargetTree::Next(map, i);
        using IsReadyFn = int (*)(RenderTargetTree::NodeObj*);
        using ReleaseFn = void (*)(RenderTargetTree::NodeObj*);
        if (!reinterpret_cast<IsReadyFn>(obj->vtbl[0x418 / 8])(obj))
            reinterpret_cast<ReleaseFn>(obj->vtbl[0x438 / 8])(obj);
    }
    RenderTargetTree::RefreshRenderTargets_1403E63F0();
}
