#include "tier1/utl_tree_free_values.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 16>;
extern "C" u16 Leftmost_140481160(Tree*);
extern "C" u16 Tree_NextInorderShort_1404811D0(Tree*, u16);
extern "C" void TreeRemoveAll_1404810A0(Tree*);
}

static FORCEINLINE void FreeValues(Tree* tree)
{
    using namespace TreeValueCleanup;
    for (u16 index = Leftmost_140481160(tree); index != 0xffff; index = Tree_NextInorderShort_1404811D0(tree, index))
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(tree->m_pElements[index].m_pad));
    }
    TreeRemoveAll_1404810A0(tree);
}

// @decomp va=0x14047bee0 symbol=FreeStringTreeValues status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void FreeStringTreeValues(Tree& map)
{
    Tree* tree = &map;
    FreeValues(tree);
}
