#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<int, 32>* TreeLinks_140A6D860(CUtlRBTree<int, 32>*, int);

// @decomp va=0x140a6d760 symbol=TreeRemoveAll_140A6D760 status=cleaned name=sub_140a6d760 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TreeRemoveAll_140A6D760(CUtlRBTree<int, 32>* tree)
{
    RemoveAll<int, u32, 32, TreeLinks_140A6D860>(tree);
}
