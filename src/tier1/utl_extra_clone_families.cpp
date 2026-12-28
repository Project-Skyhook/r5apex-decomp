// @decomp-flags /d2SSAOptimizer-
#include "tier1/utl_tree_ops.h"
#include "tier1/utl_tree_alloc_rebalance.h"
#include "tier1/utl_tree_short.h"

using namespace UtlTree;

namespace
{
template <typename TreeT, typename NodeT, typename IdxT, NodeT* (*LinksFn)(TreeT*, IdxT)>
static FORCEINLINE void RotateLeftShortX(TreeT* self, IdxT elem)
{
    const IdxT invalid = static_cast<IdxT>(-1);
    IdxT right = LinksFn(self, elem)->m_Right;
    IdxT child = LinksFn(self, right)->m_Left;
    self->m_pElements[elem].m_Right = child;
    if (LinksFn(self, right)->m_Left != invalid)
        self->m_pElements[LinksFn(self, right)->m_Left].m_Parent = elem;

    u64 promoted;
    if (right != invalid)
    {
        IdxT oldParent = LinksFn(self, elem)->m_Parent;
        self->m_pElements[right].m_Parent = oldParent;
        promoted = right;
    }
    else
    {
        promoted = invalid;
    }

    if (elem != self->m_Root)
    {
        IdxT left = LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Left;
        IdxT parent = LinksFn(self, elem)->m_Parent;
        NodeT* nodes = self->m_pElements;
        if (left == elem)
            nodes[parent].m_Left = right;
        else
            nodes[parent].m_Right = right;
    }
    else
    {
        self->m_Root = right;
    }
    self->m_pElements[promoted].m_Left = elem;
    if (elem != invalid)
        self->m_pElements[elem].m_Parent = right;
}

template <typename TreeT, typename NodeT, typename IdxT, NodeT* (*LinksFn)(TreeT*, IdxT)>
static FORCEINLINE void RotateRightShortX(TreeT* self, IdxT elem)
{
    const IdxT invalid = static_cast<IdxT>(-1);
    IdxT left = LinksFn(self, elem)->m_Left;
    IdxT child = LinksFn(self, left)->m_Right;
    self->m_pElements[elem].m_Left = child;
    if (LinksFn(self, left)->m_Right != invalid)
    {
        IdxT childIndex = LinksFn(self, left)->m_Right;
        self->m_pElements[childIndex].m_Parent = elem;
    }

    u64 promoted;
    if (left != invalid)
    {
        IdxT oldParent = LinksFn(self, elem)->m_Parent;
        self->m_pElements[left].m_Parent = oldParent;
        promoted = left;
    }
    else
    {
        promoted = invalid;
    }

    if (elem != self->m_Root)
    {
        IdxT right = LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Right;
        IdxT parent = LinksFn(self, elem)->m_Parent;
        NodeT* nodes = self->m_pElements;
        if (right == elem)
            nodes[parent].m_Right = left;
        else
            nodes[parent].m_Left = left;
    }
    else
    {
        self->m_Root = left;
    }
    self->m_pElements[promoted].m_Right = elem;
    if (elem != invalid)
        self->m_pElements[elem].m_Parent = left;
}

template <typename TreeT, typename NodeT, typename IdxT, NodeT* (*LinksFn)(TreeT*, IdxT)>
static FORCEINLINE IdxT NextInorderShortX(TreeT* tree, IdxT index)
{
    const IdxT invalid = static_cast<IdxT>(-1);
    if (LinksFn(tree, index)->m_Right != invalid)
    {
        IdxT cur = LinksFn(tree, index)->m_Right;
        while (LinksFn(tree, cur)->m_Left != invalid)
            cur = LinksFn(tree, cur)->m_Left;
        return cur;
    }
    IdxT parent = LinksFn(tree, index)->m_Parent;
    while (LinksFn(tree, LinksFn(tree, index)->m_Parent)->m_Right == index)
    {
        index = parent;
        if (parent == invalid)
            break;
        parent = LinksFn(tree, parent)->m_Parent;
    }
    return parent;
}
}

extern "C" RBNode<u16, 16>* TreeLinks_140013B00(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_14003D380(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 24>* TreeLinks_1401B5460(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 76>* TreeLinks_1402A6900(CUtlRBTree<u16, 76>*, u16);
extern "C" RBNode<u16, 72>* TreeLinks_1402CE560(CUtlRBTree<u16, 72>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_1402DAA10(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 160>* TreeLinks_14033FDE0(CUtlRBTree<u16, 160>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_14039F120(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 36>* TreeLinks_140538090(CUtlRBTree<u16, 36>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_1405C5430(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 72>* TreeLinks_1406BAB90(CUtlRBTree<u16, 72>*, u16);
extern "C" RBNode<u16, 200>* TreeLinks_1409C51E0(CUtlRBTree<u16, 200>*, u16);
extern "C" RBNode<u16, 112>* TreeLinks_1409C54B0(CUtlRBTree<u16, 112>*, u16);
extern "C" RBNode<u16, 48>* TreeLinks_140A25410(CUtlRBTree<u16, 48>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_140AF54C0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_140B20560(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 40>* TreeLinks_140C8F4E0(CUtlRBTree<u16, 40>*, u16);
extern "C" RBNode<u16, 40>* TreeLinks_140D289A0(CUtlRBTree<u16, 40>*, u16);
extern "C" RBNode<u16, 12>* TreeLinks_140E7E3D0(CUtlRBTree<u16, 12>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_140E7FE60(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_14111A530(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_14119C02C(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_14119FFD0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinks_1411BD6D0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateLeft_1401B5760(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeft_1402A6C00(CUtlRBTree<u16, 76>*, u16);
extern "C" void Tree_RotateLeft_1402CEFC0(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateLeft_140340290(CUtlRBTree<u16, 160>*, u16);
extern "C" void Tree_RotateLeft_140538850(CUtlRBTree<u16, 36>*, u16);
extern "C" void Tree_RotateLeft_1406BC570(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateLeft_1409C63B0(CUtlRBTree<u16, 200>*, u16);
extern "C" void Tree_RotateLeft_1409C6650(CUtlRBTree<u16, 112>*, u16);
extern "C" void Tree_RotateLeft_140A258B0(CUtlRBTree<u16, 48>*, u16);
extern "C" void Tree_RotateLeft_140C91E20(CUtlRBTree<u16, 40>*, u16);
extern "C" void Tree_RotateLeft_140D29E50(CUtlRBTree<u16, 40>*, u16);
extern "C" void Tree_RotateLeft_140E80110(CUtlRBTree<u16, 12>*, u16);
extern "C" void Tree_RotateRight_1401B58B0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRight_1402A6D40(CUtlRBTree<u16, 76>*, u16);
extern "C" void Tree_RotateRight_1402CF110(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateRight_1403403F0(CUtlRBTree<u16, 160>*, u16);
extern "C" void Tree_RotateRight_1405389A0(CUtlRBTree<u16, 36>*, u16);
extern "C" void Tree_RotateRight_1406BC6C0(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateRight_1409C6500(CUtlRBTree<u16, 200>*, u16);
extern "C" void Tree_RotateRight_1409C6790(CUtlRBTree<u16, 112>*, u16);
extern "C" void Tree_RotateRight_140A25A00(CUtlRBTree<u16, 48>*, u16);
extern "C" void Tree_RotateRight_140C91F70(CUtlRBTree<u16, 40>*, u16);
extern "C" void Tree_RotateRight_140D29FA0(CUtlRBTree<u16, 40>*, u16);
extern "C" void Tree_RotateRight_140E80260(CUtlRBTree<u16, 12>*, u16);

// @decomp va=0x1401b5760 symbol=Tree_RotateLeft_1401B5760 status=cleaned name=sub_1401b5760 subsys=startup_and_filler
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_1401B5760(CUtlRBTree<u16, 24>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinks_1401B5460>(tree, elem); }

// @decomp va=0x1402a6c00 symbol=Tree_RotateLeft_1402A6C00 status=cleaned name=sub_1402a6c00 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_1402A6C00(CUtlRBTree<u16, 76>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 76>, RBNode<u16, 76>, u16, TreeLinks_1402A6900>(tree, elem); }

// @decomp va=0x140340290 symbol=Tree_RotateLeft_140340290 status=cleaned name=sub_140340290 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_140340290(CUtlRBTree<u16, 160>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 160>, RBNode<u16, 160>, u16, TreeLinks_14033FDE0>(tree, elem); }

// @decomp va=0x140538850 symbol=Tree_RotateLeft_140538850 status=cleaned name=sub_140538850 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_140538850(CUtlRBTree<u16, 36>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 36>, RBNode<u16, 36>, u16, TreeLinks_140538090>(tree, elem); }

// @decomp va=0x1409c63b0 symbol=Tree_RotateLeft_1409C63B0 status=cleaned name=sub_1409c63b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_1409C63B0(CUtlRBTree<u16, 200>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 200>, RBNode<u16, 200>, u16, TreeLinks_1409C51E0>(tree, elem); }

// @decomp va=0x1409c6650 symbol=Tree_RotateLeft_1409C6650 status=cleaned name=sub_1409c6650 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_1409C6650(CUtlRBTree<u16, 112>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 112>, RBNode<u16, 112>, u16, TreeLinks_1409C54B0>(tree, elem); }

// @decomp va=0x140a258b0 symbol=Tree_RotateLeft_140A258B0 status=cleaned name=sub_140a258b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_140A258B0(CUtlRBTree<u16, 48>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 48>, RBNode<u16, 48>, u16, TreeLinks_140A25410>(tree, elem); }

// @decomp va=0x140c91e20 symbol=Tree_RotateLeft_140C91E20 status=cleaned name=sub_140c91e20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_140C91E20(CUtlRBTree<u16, 40>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 40>, RBNode<u16, 40>, u16, TreeLinks_140C8F4E0>(tree, elem); }

// @decomp va=0x140d29e50 symbol=Tree_RotateLeft_140D29E50 status=cleaned name=sub_140d29e50 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_140D29E50(CUtlRBTree<u16, 40>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 40>, RBNode<u16, 40>, u16, TreeLinks_140D289A0>(tree, elem); }

// @decomp va=0x1401b58b0 symbol=Tree_RotateRight_1401B58B0 status=cleaned name=sub_1401b58b0 subsys=startup_and_filler
extern "C" DECOMP_NOINLINE void Tree_RotateRight_1401B58B0(CUtlRBTree<u16, 24>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinks_1401B5460>(tree, elem); }

// @decomp va=0x1402a6d40 symbol=Tree_RotateRight_1402A6D40 status=cleaned name=sub_1402a6d40 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateRight_1402A6D40(CUtlRBTree<u16, 76>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 76>, RBNode<u16, 76>, u16, TreeLinks_1402A6900>(tree, elem); }

// @decomp va=0x1403403f0 symbol=Tree_RotateRight_1403403F0 status=cleaned name=sub_1403403f0 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RotateRight_1403403F0(CUtlRBTree<u16, 160>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 160>, RBNode<u16, 160>, u16, TreeLinks_14033FDE0>(tree, elem); }

// @decomp va=0x1405389a0 symbol=Tree_RotateRight_1405389A0 status=cleaned name=sub_1405389a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRight_1405389A0(CUtlRBTree<u16, 36>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 36>, RBNode<u16, 36>, u16, TreeLinks_140538090>(tree, elem); }

// @decomp va=0x1409c6500 symbol=Tree_RotateRight_1409C6500 status=cleaned name=sub_1409c6500 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_RotateRight_1409C6500(CUtlRBTree<u16, 200>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 200>, RBNode<u16, 200>, u16, TreeLinks_1409C51E0>(tree, elem); }

// @decomp va=0x1409c6790 symbol=Tree_RotateRight_1409C6790 status=cleaned name=sub_1409c6790 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_RotateRight_1409C6790(CUtlRBTree<u16, 112>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 112>, RBNode<u16, 112>, u16, TreeLinks_1409C54B0>(tree, elem); }

// @decomp va=0x140a25a00 symbol=Tree_RotateRight_140A25A00 status=cleaned name=sub_140a25a00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_RotateRight_140A25A00(CUtlRBTree<u16, 48>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 48>, RBNode<u16, 48>, u16, TreeLinks_140A25410>(tree, elem); }

// @decomp va=0x140c91f70 symbol=Tree_RotateRight_140C91F70 status=cleaned name=sub_140c91f70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateRight_140C91F70(CUtlRBTree<u16, 40>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 40>, RBNode<u16, 40>, u16, TreeLinks_140C8F4E0>(tree, elem); }

// @decomp va=0x140d29fa0 symbol=Tree_RotateRight_140D29FA0 status=cleaned name=sub_140d29fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateRight_140D29FA0(CUtlRBTree<u16, 40>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 40>, RBNode<u16, 40>, u16, TreeLinks_140D289A0>(tree, elem); }

// @decomp va=0x1402ce610 symbol=Tree_RemoveRebalance_1402CE610 status=cleaned name=sub_1402ce610 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_1402CE610(CUtlRBTree<u16, 72>* tree, u16 elem)
{ RemoveRebalance<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinks_1402CE560, Tree_RotateLeft_1402CEFC0, Tree_RotateRight_1402CF110>(tree, elem); }

// @decomp va=0x1406bac40 symbol=Tree_RemoveRebalance_1406BAC40 status=cleaned name=sub_1406bac40 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_1406BAC40(CUtlRBTree<u16, 72>* tree, u16 elem)
{ RemoveRebalance<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinks_1406BAB90, Tree_RotateLeft_1406BC570, Tree_RotateRight_1406BC6C0>(tree, elem); }

extern "C" RBNode<u16, 16>* TreeLinks_140481D30(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateLeft_1404827A0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateRight_1404828E0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 32>* TreeLinks_1407B6C50(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateLeft_1407B87D0(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateRight_1407B8910(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 64>* TreeLinks_140911CB0(CUtlRBTree<u16, 64>*, u16);

// @decomp va=0x140911fb0 symbol=Tree_RotateLeft_140911FB0 status=cleaned name=sub_140911fb0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_140911FB0(CUtlRBTree<u16, 64>* tree, u16 elem)
{ RotateLeftShortX<CUtlRBTree<u16, 64>, RBNode<u16, 64>, u16, TreeLinks_140911CB0>(tree, elem); }

// @decomp va=0x1409120f0 symbol=Tree_RotateRight_1409120F0 status=cleaned name=sub_1409120f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRight_1409120F0(CUtlRBTree<u16, 64>* tree, u16 elem)
{ RotateRightShortX<CUtlRBTree<u16, 64>, RBNode<u16, 64>, u16, TreeLinks_140911CB0>(tree, elem); }

// @decomp va=0x14033fe90 symbol=Tree_RemoveRebalance_14033FE90 status=cleaned name=sub_14033fe90 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_14033FE90(CUtlRBTree<u16, 160>* tree, u16 elem)
{ RemoveRebalance<CUtlRBTree<u16, 160>, RBNode<u16, 160>, u16, TreeLinks_14033FDE0, Tree_RotateLeft_140340290, Tree_RotateRight_1403403F0>(tree, elem); }

// @decomp va=0x1407b6d00 symbol=Tree_RemoveRebalance_1407B6D00 status=cleaned name=sub_1407b6d00 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_1407B6D00(CUtlRBTree<u16, 32>* tree, u16 elem)
{ RemoveRebalance<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinks_1407B6C50, Tree_RotateLeft_1407B87D0, Tree_RotateRight_1407B8910>(tree, elem); }

// @decomp va=0x14084a8d0 symbol=Tree_RemoveRebalance_14084A8D0 status=cleaned name=sub_14084a8d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_14084A8D0(CUtlRBTree<u16, 16>* tree, u16 elem)
{ RemoveRebalance<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinks_140481D30, Tree_RotateLeft_1404827A0, Tree_RotateRight_1404828E0>(tree, elem); }

// @decomp va=0x140a254c0 symbol=Tree_RemoveRebalance_140A254C0 status=cleaned name=sub_140a254c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_140A254C0(CUtlRBTree<u16, 48>* tree, u16 elem)
{ RemoveRebalance<CUtlRBTree<u16, 48>, RBNode<u16, 48>, u16, TreeLinks_140A25410, Tree_RotateLeft_140A258B0, Tree_RotateRight_140A25A00>(tree, elem); }

// @decomp va=0x1401b5510 symbol=Tree_InsertRebalance_1401B5510 status=cleaned name=sub_1401b5510 subsys=startup_and_filler
extern "C" DECOMP_NOINLINE void Tree_InsertRebalance_1401B5510(CUtlRBTree<u16, 24>* tree, u16 elem)
{ InsertRebalanceShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinks_1401B5460, Tree_RotateLeft_1401B5760, Tree_RotateRight_1401B58B0>(tree, elem); }

// @decomp va=0x140e7f710 symbol=Tree_RemoveRebalance_140E7F710 status=cleaned name=sub_140e7f710 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalance_140E7F710(CUtlRBTree<u16, 12>* tree, u16 elem)
{ RemoveRebalance<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16, TreeLinks_140E7E3D0, Tree_RotateLeft_140E80110, Tree_RotateRight_140E80260>(tree, elem); }
