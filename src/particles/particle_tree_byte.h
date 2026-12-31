#pragma once

#include "tier1/utl_tree_ops.h"

namespace UtlTree
{
extern "C" RBNode<u8, 24>* TreeLinks_140F3F8A0(CUtlRBTree<u8, 24>* tree, u8 index);
extern "C" void Tree_RotateLeftByte_140F41610(CUtlRBTree<u8, 24>* tree, u8 index);
extern "C" void Tree_RotateRightByte_140F41750(CUtlRBTree<u8, 24>* tree, u8 index);
}
