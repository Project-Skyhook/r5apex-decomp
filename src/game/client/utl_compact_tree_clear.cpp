#include "tier1/utl_tree_clear.h"

using namespace UtlTree;

extern "C" RBNode<u16, 72>* TreeLinks_1406BAB90(CUtlRBTree<u16, 72>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1407B6720(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1407B6AE0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 32>* TreeLinks_1407B6C50(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1407B7180(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1406baad0 symbol=TreeRemoveAll_1406BAAD0 status=cleaned name=sub_1406baad0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1406BAAD0(CUtlRBTree<u16, 72>* tree)
{
    RemoveAll<u16, u16, 72, TreeLinks_1406BAB90>(tree);
}

// @decomp va=0x1407b3fa0 symbol=TreeRemoveAll_1407B3FA0 status=cleaned name=sub_1407b3fa0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1407B3FA0(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_1407B6720>(tree);
}

// @decomp va=0x1407b6a20 symbol=TreeRemoveAll_1407B6A20 status=cleaned name=sub_1407b6a20 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1407B6A20(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_1407B6AE0>(tree);
}

// @decomp va=0x1407b6b90 symbol=TreeRemoveAll_1407B6B90 status=cleaned name=sub_1407b6b90 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1407B6B90(CUtlRBTree<u16, 32>* tree)
{
    RemoveAll<u16, u16, 32, TreeLinks_1407B6C50>(tree);
}

// @decomp va=0x1407b70c0 symbol=TreeRemoveAll_1407B70C0 status=cleaned name=sub_1407b70c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeRemoveAll_1407B70C0(CUtlRBTree<u16, 24>* tree)
{
    RemoveAll<u16, u16, 24, TreeLinks_1407B7180>(tree);
}
