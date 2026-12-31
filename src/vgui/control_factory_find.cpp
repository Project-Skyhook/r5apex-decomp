#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utl_tree_ops.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 32>;
extern "C" UtlTree::RBNode<int, 32>* Links_1404D5370(Tree*, int);
struct Entry
{
    const char* name;
    void* factory;
};
}

// @decomp va=0x1404d40b0 symbol=ControlFactory_Find status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* ControlFactory_Find(Tree* tree, const char* name)
{
    for (const char* p = name + 1; *p; ++p)
    {
        _ReadBarrier();
        if (*(p - 1) == ':' && *p == ':')
            name = p + 1;
    }
    if (!name)
        goto notFound;
    Entry item;
    item.name = name;
    int index = tree->m_Root;
    while (index != -1)
    {
        if (tree->m_LessFunc(&item, tree->m_pElements[index].m_pad))
            index = Links_1404D5370(tree, index)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[index].m_pad, &item))
            index = Links_1404D5370(tree, index)->m_Right;
        else
            break;
    }
    if (index == -1)
        goto notFound;
    return reinterpret_cast<Entry*>(tree->m_pElements[index].m_pad)->factory;
notFound:
    return nullptr;
}
