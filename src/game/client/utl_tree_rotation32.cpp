// @decomp-flags /d2ssa-cfg-hoist-
#include "tier1/utl_tree_rotation32.h"

using namespace UtlTree;

extern "C" RBNode<int, 56>* TreeLinks_1406BA860(CUtlRBTree<int, 56>*, int);
extern "C" RBNode<int, 32>* TreeLinks_14070FD20(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140711BF0(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140711EC0(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140711F50(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1407122B0(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1407127A0(CUtlRBTree<int, 32>*, int);

// @decomp va=0x1406bcee0 symbol=RotateLeft_1406BCEE0 status=cleaned name=sub_1406bcee0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_1406BCEE0(CUtlRBTree<int, 56>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 56>, RBNode<int, 56>, TreeLinks_1406BA860>(tree, elem);
}

// @decomp va=0x1406bcff0 symbol=RotateRight_1406BCFF0 status=cleaned name=sub_1406bcff0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_1406BCFF0(CUtlRBTree<int, 56>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 56>, RBNode<int, 56>, TreeLinks_1406BA860>(tree, elem);
}

// @decomp va=0x140713920 symbol=RotateLeft_140713920 status=cleaned name=sub_140713920 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140713920(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_14070FD20>(tree, elem);
}

// @decomp va=0x140713a40 symbol=RotateRight_140713A40 status=cleaned name=sub_140713a40 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_140713A40(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_14070FD20>(tree, elem);
}

// @decomp va=0x140714540 symbol=RotateLeft_140714540 status=cleaned name=sub_140714540 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140714540(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140711BF0>(tree, elem);
}

// @decomp va=0x140714660 symbol=RotateRight_140714660 status=cleaned name=sub_140714660 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_140714660(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140711BF0>(tree, elem);
}

// @decomp va=0x1407149c0 symbol=RotateLeft_1407149C0 status=cleaned name=sub_1407149c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_1407149C0(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140711EC0>(tree, elem);
}

// @decomp va=0x140714ae0 symbol=RotateRight_140714AE0 status=cleaned name=sub_140714ae0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_140714AE0(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140711EC0>(tree, elem);
}

// @decomp va=0x140714c00 symbol=RotateLeft_140714C00 status=cleaned name=sub_140714c00 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140714C00(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140711F50>(tree, elem);
}

// @decomp va=0x140714d20 symbol=RotateRight_140714D20 status=cleaned name=sub_140714d20 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_140714D20(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_140711F50>(tree, elem);
}

// @decomp va=0x140715080 symbol=RotateLeft_140715080 status=cleaned name=sub_140715080 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_140715080(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1407122B0>(tree, elem);
}

// @decomp va=0x1407151a0 symbol=RotateRight_1407151A0 status=cleaned name=sub_1407151a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_1407151A0(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1407122B0>(tree, elem);
}

// @decomp va=0x1407152c0 symbol=RotateLeft_1407152C0 status=cleaned name=sub_1407152c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateLeft_1407152C0(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateLeft32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1407127A0>(tree, elem);
}

// @decomp va=0x1407153e0 symbol=RotateRight_1407153E0 status=cleaned name=sub_1407153e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void RotateRight_1407153E0(CUtlRBTree<int, 32>* tree, int elem)
{
    RotateRight32<CUtlRBTree<int, 32>, RBNode<int, 32>, TreeLinks_1407127A0>(tree, elem);
}
