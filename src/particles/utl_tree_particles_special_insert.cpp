#include "particle_tree_byte.h"
#include "tier1/utl_tree_short.h"

using namespace UtlTree;
using TreeType = CUtlRBTree<u8, 24>;
using Node = RBNode<u8, 24>;

// @decomp va=0x140f41890 symbol=Tree_InsertRebalance_140F41890 status=cleaned name=sub_140f41890 subsys=particles
extern "C" DECOMP_NOINLINE void Tree_InsertRebalance_140F41890(TreeType* tree, u8 index)
{
    InsertRebalanceShort<TreeType, Node, u8,
        TreeLinks_140F3F8A0, Tree_RotateLeftByte_140F41610, Tree_RotateRightByte_140F41750>(tree, index);
}
