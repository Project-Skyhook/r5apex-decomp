// @decomp-flags /volatile:iso
// Server AI contact tree rebalancing helper.
#include "tier1/utl_tree_alloc_rebalance.h"

namespace AIContactBalance
{
using Tree = UtlTree::CUtlRBTree<byte, 24>;
using Node = UtlTree::RBNode<byte, 24>;
extern Node* Links_140F3F8A0(Tree*, byte);
extern void RotateLeft_140F41610(Tree*, byte);
extern void RotateRight_140F41750(Tree*, byte);
}
using namespace AIContactBalance;

// @decomp va=0x140f3f930 symbol=AI_RebalanceContacts_140F3F930 status=cleaned name=AI_RebalanceContacts subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_RebalanceContacts_140F3F930(Tree* self, byte index)
{
    UtlTree::RemoveRebalance<Tree, Node, byte, Links_140F3F8A0,
        RotateLeft_140F41610, RotateRight_140F41750>(self, index);
}
