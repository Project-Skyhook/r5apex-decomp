// @decomp-flags /d2ssa-cfg-hoist- /d2ssaopt-local-copy-prop-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 24>* TreeLinks_1401F8A50(CUtlRBTree<int, 24>*, int);
extern "C" RBNode<int, 24>* TreeLinks_140224770(CUtlRBTree<int, 24>*, int);
extern "C" RBNode<int, 40>* TreeLinks_1402A0E70(CUtlRBTree<int, 40>*, int);

// @decomp va=0x1401f8d20 symbol=RotateLeft_1401F8D20 status=cleaned name=sub_1401f8d20 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateLeft_1401F8D20(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_1401F8A50>(tree, elem);
}

// @decomp va=0x1401f8e40 symbol=RotateRight_1401F8E40 status=cleaned name=sub_1401f8e40 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateRight_1401F8E40(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_1401F8A50>(tree, elem);
}

// @decomp va=0x1402280a0 symbol=RotateLeft_1402280A0 status=cleaned name=sub_1402280a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateLeft_1402280A0(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_140224770>(tree, elem);
}

// @decomp va=0x1402281c0 symbol=RotateRight_1402281C0 status=cleaned name=sub_1402281c0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateRight_1402281C0(CUtlRBTree<int, 24>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 24>, RBNode<int, 24>, TreeLinks_140224770>(tree, elem);
}

// @decomp va=0x1402a14e0 symbol=RotateLeft_1402A14E0 status=cleaned name=sub_1402a14e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateLeft_1402A14E0(CUtlRBTree<int, 40>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 40>, RBNode<int, 40>, TreeLinks_1402A0E70>(tree, elem);
}

// @decomp va=0x1402a1600 symbol=RotateRight_1402A1600 status=cleaned name=sub_1402a1600 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateRight_1402A1600(CUtlRBTree<int, 40>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 40>, RBNode<int, 40>, TreeLinks_1402A0E70>(tree, elem);
}
