// CUtlRBTree short-index insertion rebalance instantiations used by server code.
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<u16, 12>* TreeLinks_140E7E3D0(CUtlRBTree<u16, 12>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_140D280E0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140C8E7D0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140C8EC40(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140C8EFA0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_140E7E7F0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 40>* TreeLinks_140C8F4E0(CUtlRBTree<u16, 40>*, u16);
extern "C" RBNode<u16, 40>* TreeLinks_140D289A0(CUtlRBTree<u16, 40>*, u16);
extern "C" void RotateLeft_140C8FDF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_140C918E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_140C91B80(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_140C91E20(CUtlRBTree<u16, 40>*, u16);
extern "C" void RotateLeft_140D29BD0(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateLeft_140D29E50(CUtlRBTree<u16, 40>*, u16);
extern "C" void RotateLeft_140E80110(CUtlRBTree<u16, 12>*, u16);
extern "C" void RotateLeft_140E803B0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_140C8FF40(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_140C91A30(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_140C91CD0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_140C91F70(CUtlRBTree<u16, 40>*, u16);
extern "C" void RotateRight_140D29D10(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateRight_140D29FA0(CUtlRBTree<u16, 40>*, u16);
extern "C" void RotateRight_140E80260(CUtlRBTree<u16, 12>*, u16);
extern "C" void RotateRight_140E80500(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x140c90090 symbol=Tree_InsertRebalanceShort_140C90090 status=cleaned name=Tree_InsertRebalanceShort_140C90090 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140C90090(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140C8E7D0, RotateLeft_140C8FDF0, RotateRight_140C8FF40>(tree, index);
}

// @decomp va=0x140c902e0 symbol=Tree_InsertRebalanceShort_140C902E0 status=cleaned name=Tree_InsertRebalanceShort_140C902E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140C902E0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140C8EC40, RotateLeft_140C918E0, RotateRight_140C91A30>(tree, index);
}

// @decomp va=0x140c908f0 symbol=Tree_InsertRebalanceShort_140C908F0 status=cleaned name=Tree_InsertRebalanceShort_140C908F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140C908F0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140C8EFA0, RotateLeft_140C91B80, RotateRight_140C91CD0>(tree, index);
}

// @decomp va=0x140c90f00 symbol=Tree_InsertRebalanceShort_140C90F00 status=cleaned name=Tree_InsertRebalanceShort_140C90F00 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140C90F00(CUtlRBTree<u16, 40>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 40>, RBNode<u16, 40>, u16,
        TreeLinks_140C8F4E0, RotateLeft_140C91E20, RotateRight_140C91F70>(tree, index);
}

// @decomp va=0x140d28ff0 symbol=Tree_InsertRebalanceShort_140D28FF0 status=cleaned name=Tree_InsertRebalanceShort_140D28FF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140D28FF0(CUtlRBTree<u16, 16>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16,
        TreeLinks_140D280E0, RotateLeft_140D29BD0, RotateRight_140D29D10>(tree, index);
}

// @decomp va=0x140d296d0 symbol=Tree_InsertRebalanceShort_140D296D0 status=cleaned name=Tree_InsertRebalanceShort_140D296D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140D296D0(CUtlRBTree<u16, 40>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 40>, RBNode<u16, 40>, u16,
        TreeLinks_140D289A0, RotateLeft_140D29E50, RotateRight_140D29FA0>(tree, index);
}

// @decomp va=0x140e7f4c0 symbol=Tree_InsertRebalanceShort_140E7F4C0 status=cleaned name=Tree_InsertRebalanceShort_140E7F4C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140E7F4C0(CUtlRBTree<u16, 12>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16,
        TreeLinks_140E7E3D0, RotateLeft_140E80110, RotateRight_140E80260>(tree, index);
}

// @decomp va=0x140e7fb50 symbol=Tree_InsertRebalanceShort_140E7FB50 status=cleaned name=Tree_InsertRebalanceShort_140E7FB50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140E7FB50(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_140E7E7F0, RotateLeft_140E803B0, RotateRight_140E80500>(tree, index);
}
