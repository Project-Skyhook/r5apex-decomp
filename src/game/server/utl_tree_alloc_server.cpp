// CUtlRBTree node unlink instantiations used by server containers.
#include "tier1/utl_tree_alloc.h"

using namespace UtlTree;

extern "C" RBNode<u16, 12>* TreeLinks_140E7E3D0(CUtlRBTree<u16, 12>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140C8E7D0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140C8EC40(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140C8EFA0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_140C8E880(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_140C90530(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_140C90B40(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RemoveRebalance_140E7F710(CUtlRBTree<u16, 12>*, u16);

// @decomp va=0x140c8d8d0 symbol=Tree_Unlink_140C8D8D0 status=cleaned name=Tree_Unlink_140C8D8D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_Unlink_140C8D8D0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140C8E7D0, Tree_RemoveRebalance_140C8E880>(tree, index);
}

// @decomp va=0x140c8ecf0 symbol=Tree_Unlink_140C8ECF0 status=cleaned name=Tree_Unlink_140C8ECF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_Unlink_140C8ECF0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140C8EC40, Tree_RemoveRebalance_140C90530>(tree, index);
}

// @decomp va=0x140c8f050 symbol=Tree_Unlink_140C8F050 status=cleaned name=Tree_Unlink_140C8F050 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_Unlink_140C8F050(CUtlRBTree<u16, 24>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140C8EFA0, Tree_RemoveRebalance_140C90B40>(tree, index);
}

// @decomp va=0x140e7e480 symbol=Tree_Unlink_140E7E480 status=cleaned name=Tree_Unlink_140E7E480 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_Unlink_140E7E480(CUtlRBTree<u16, 12>* tree, u16 index)
{
    UnlinkNode<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16,
        TreeLinks_140E7E3D0, Tree_RemoveRebalance_140E7F710>(tree, index);
}
