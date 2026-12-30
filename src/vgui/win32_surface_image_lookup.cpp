// @decomp-ltcg
#include "tier1/utl_tree_ops.h"
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

using Tree = UtlTree::CUtlRBTree<int, 88>;
using Node = UtlTree::RBNode<int, 88>;
struct ImageEntry
{
    int id;
    void* bitmap;
    void* mask;
    void* resources[2];
    int width;
    int height;
    u64 reserved[2];
    const char* path;
};
static_assert(sizeof(ImageEntry) == sizeof(Node::m_pad), "Image record size");
struct Surface
{
    byte reserved[0x170];
    ImageEntry* current;
    Tree images;
};
extern "C" Node* GetTreeLinks_14052E050(Tree*, int);

// @decomp va=0x140515ed0 symbol=CWin32Surface_vfunc_38 status=cleaned name=CWin32Surface::FindImageByPath subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CWin32Surface_vfunc_38(Surface* self, const char* path)
{
    Tree& tree = self->images;
    int index = tree.m_Root;
    while (GetTreeLinks_14052E050(&tree, index)->m_Left != -1)
        index = GetTreeLinks_14052E050(&tree, index)->m_Left;

    while (index != -1)
    {
        auto* image = reinterpret_cast<ImageEntry*>(self->images.m_pElements[index].m_pad);
        if (Compare_140466D30(path, image->path) == 0)
            return image->id;

        if (GetTreeLinks_14052E050(&tree, index)->m_Right != -1)
        {
            index = GetTreeLinks_14052E050(&tree, index)->m_Right;
            while (GetTreeLinks_14052E050(&tree, index)->m_Left != -1)
                index = GetTreeLinks_14052E050(&tree, index)->m_Left;
        }
        else
        {
            int parent = GetTreeLinks_14052E050(&tree, index)->m_Parent;
            while (GetTreeLinks_14052E050(&tree, GetTreeLinks_14052E050(&tree, index)->m_Parent)->m_Right == index)
            {
                index = parent;
                if (index == -1)
                    break;
                parent = GetTreeLinks_14052E050(&tree, index)->m_Parent;
            }
            index = parent;
        }
    }
    return -1;
}
}
