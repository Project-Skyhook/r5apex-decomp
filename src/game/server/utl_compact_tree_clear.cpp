#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 24>* TreeLinks_140C8E7D0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140C8EC40(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140C8EFA0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 40>* TreeLinks_140C8F4E0(CUtlRBTree<u16, 40>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140E7E7F0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140E7FE60(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x140c7c550 symbol=TreeRemoveAll_140C7C550 status=cleaned name=sub_140c7c550 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140C7C550(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_140C8E7D0>(tree);
}

// @decomp va=0x140c7c6c0 symbol=TreeRemoveAll_140C7C6C0 status=cleaned name=sub_140c7c6c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140C7C6C0(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_140C8EC40>(tree);
}

// @decomp va=0x140c7c780 symbol=TreeRemoveAll_140C7C780 status=cleaned name=sub_140c7c780 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140C7C780(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_140C8EFA0>(tree);
}

// @decomp va=0x140c7c840 symbol=TreeRemoveAll_140C7C840 status=cleaned name=sub_140c7c840 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140C7C840(CUtlRBTree<u16, 40>* tree)
{
    RemoveAll<u16, u16, 40, TreeLinks_140C8F4E0>(tree);
}

// @decomp va=0x140e5cf50 symbol=TreeRemoveAll_140E5CF50 status=cleaned name=sub_140e5cf50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140E5CF50(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_140E7E7F0>(tree);
}

// @decomp va=0x140e7fda0 symbol=TreeRemoveAll_140E7FDA0 status=cleaned name=sub_140e7fda0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140E7FDA0(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_140E7FE60>(tree);
}
