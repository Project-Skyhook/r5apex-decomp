// Source Engine: CUtlRBTree<T, u16/s16> insertion rebalance specializations across engine node sizes.

#include "tier1/utl_tree_short.h"

using namespace UtlTree;

extern "C" RBNode<s16, 24>* TreeLinks_1401EEC70(CUtlRBTree<s16, 24>*, s16);
extern "C" RBNode<u16, 16>* TreeLinks_1402244B0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_140224800(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1401EA0E0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_14026B9C0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1402A76A0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_14105B150(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 32>* TreeLinks_140225610(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 72>* TreeLinks_14026BF70(CUtlRBTree<u16, 72>*, u16);
extern "C" RBNode<u16, 76>* TreeLinks_1402A6900(CUtlRBTree<u16, 76>*, u16);
extern "C" void RotateLeft_1401EAA50(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_1401EF1E0(CUtlRBTree<s16, 24>*, s16);
extern "C" void RotateLeft_140227C00(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateLeft_1402282E0(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateLeft_140228560(CUtlRBTree<u16, 32>*, u16);
extern "C" void RotateLeft_14026F750(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_14026F9F0(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateLeft_1402A6C00(CUtlRBTree<u16, 76>*, u16);
extern "C" void RotateLeft_1402A79A0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateLeft_14105B450(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1401EABA0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_1401EF320(CUtlRBTree<s16, 24>*, s16);
extern "C" void RotateRight_140227D40(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateRight_140228420(CUtlRBTree<u16, 16>*, u16);
extern "C" void RotateRight_1402286A0(CUtlRBTree<u16, 32>*, u16);
extern "C" void RotateRight_14026F8A0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_14026FB40(CUtlRBTree<u16, 72>*, u16);
extern "C" void RotateRight_1402A6D40(CUtlRBTree<u16, 76>*, u16);
extern "C" void RotateRight_1402A7AF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void RotateRight_14105B5A0(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1401eacf0 symbol=Tree_InsertRebalanceShort_1401EACF0 status=cleaned name=Tree_InsertRebalanceShort_1401EACF0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1401EACF0(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1401EA0E0, RotateLeft_1401EAA50, RotateRight_1401EABA0>(tree, index);
}

// @decomp va=0x1401eeed0 symbol=Tree_InsertRebalanceShort_1401EEED0 status=cleaned name=Tree_InsertRebalanceShort_1401EEED0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1401EEED0(CUtlRBTree<s16, 24>* tree, s16 index)
{
    InsertRebalanceShort<CUtlRBTree<s16, 24>, RBNode<s16, 24>, s16,
        TreeLinks_1401EEC70, RotateLeft_1401EF1E0, RotateRight_1401EF320>(tree, index);
}

// @decomp va=0x1402260b0 symbol=Tree_InsertRebalanceShort_1402260B0 status=cleaned name=Tree_InsertRebalanceShort_1402260B0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1402260B0(CUtlRBTree<u16, 16>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16,
        TreeLinks_1402244B0, RotateLeft_140227C00, RotateRight_140227D40>(tree, index);
}

// @decomp va=0x140226810 symbol=Tree_InsertRebalanceShort_140226810 status=cleaned name=Tree_InsertRebalanceShort_140226810 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140226810(CUtlRBTree<u16, 16>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16,
        TreeLinks_140224800, RotateLeft_1402282E0, RotateRight_140228420>(tree, index);
}

// @decomp va=0x140226f20 symbol=Tree_InsertRebalanceShort_140226F20 status=cleaned name=Tree_InsertRebalanceShort_140226F20 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_140226F20(CUtlRBTree<u16, 32>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16,
        TreeLinks_140225610, RotateLeft_140228560, RotateRight_1402286A0>(tree, index);
}

// @decomp va=0x14026e840 symbol=Tree_InsertRebalanceShort_14026E840 status=cleaned name=Tree_InsertRebalanceShort_14026E840 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_14026E840(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_14026B9C0, RotateLeft_14026F750, RotateRight_14026F8A0>(tree, index);
}

// @decomp va=0x14026ea90 symbol=Tree_InsertRebalanceShort_14026EA90 status=cleaned name=Tree_InsertRebalanceShort_14026EA90 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_14026EA90(CUtlRBTree<u16, 72>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16,
        TreeLinks_14026BF70, RotateLeft_14026F9F0, RotateRight_14026FB40>(tree, index);
}

// @decomp va=0x1402a69b0 symbol=Tree_InsertRebalanceShort_1402A69B0 status=cleaned name=Tree_InsertRebalanceShort_1402A69B0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1402A69B0(CUtlRBTree<u16, 76>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 76>, RBNode<u16, 76>, u16,
        TreeLinks_1402A6900, RotateLeft_1402A6C00, RotateRight_1402A6D40>(tree, index);
}

// @decomp va=0x1402a7750 symbol=Tree_InsertRebalanceShort_1402A7750 status=cleaned name=Tree_InsertRebalanceShort_1402A7750 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_1402A7750(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_1402A76A0, RotateLeft_1402A79A0, RotateRight_1402A7AF0>(tree, index);
}

// @decomp va=0x14105b200 symbol=Tree_InsertRebalanceShort_14105B200 status=cleaned name=Tree_InsertRebalanceShort_14105B200 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Tree_InsertRebalanceShort_14105B200(CUtlRBTree<u16, 24>* tree, u16 index)
{
    InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16,
        TreeLinks_14105B150, RotateLeft_14105B450, RotateRight_14105B5A0>(tree, index);
}
