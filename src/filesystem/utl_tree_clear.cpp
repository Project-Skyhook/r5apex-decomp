#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_140363290(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_140363320(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 32>* TreeLinks_1403A6F60(CUtlRBTree<int, 32>*, int);
extern "C" RBNode<int, 20>* TreeLinks_1403B3190(CUtlRBTree<int, 20>*, int);

// @decomp va=0x140362f10 symbol=TreeRemoveAll_140362F10 status=cleaned name=sub_140362f10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140362F10(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_140363290>(tree);
}

// @decomp va=0x140362fa0 symbol=TreeRemoveAll_140362FA0 status=cleaned name=sub_140362fa0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140362FA0(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_140363320>(tree);
}

// @decomp va=0x1403a6b50 symbol=TreeRemoveAll_1403A6B50 status=cleaned name=sub_1403a6b50 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1403A6B50(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_1403A6F60>(tree);
}

// @decomp va=0x1403b2800 symbol=TreeRemoveAll_1403B2800 status=cleaned name=sub_1403b2800 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1403B2800(CUtlRBTree<int, 20>* tree)
{
    RemoveAll<int, u32, 20, TreeLinks_1403B3190>(tree);
}
