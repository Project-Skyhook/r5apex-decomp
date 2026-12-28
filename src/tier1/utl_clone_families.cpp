// @decomp-flags /d2SSAOptimizer-
#include "tier1/utl_tree_ops.h"
#include "tier1/utl_tree_alloc_rebalance.h"

using namespace UtlTree;

namespace
{
template <typename TreeT, typename NodeT, typename IdxT, NodeT* (*LinksFn)(TreeT*, IdxT)>
static FORCEINLINE void RotateLeftShort(TreeT* self, IdxT elem)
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
static FORCEINLINE void RotateRightShort(TreeT* self, IdxT elem)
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
}

extern "C" RBNode<u16, 24>* TreeLinksShort_1401EA0E0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 16>* TreeLinksShort_1402244B0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinksShort_140224800(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 32>* TreeLinksShort_140225610(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_14026B9C0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 72>* TreeLinksShort_14026BF70(CUtlRBTree<u16, 72>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1402A76A0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1402CE040(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 32>* TreeLinksShort_1402CE2B0(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 72>* TreeLinksShort_1402CE560(CUtlRBTree<u16, 72>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_140397BC0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1403B2D20(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1403E7710(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1403E7B80(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 16>* TreeLinksShort_140481D30(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 12>* TreeLinksShort_140481FC0(CUtlRBTree<u16, 12>*, u16);
extern "C" RBNode<u16, 20>* TreeLinksShort_14049D570(CUtlRBTree<u16, 20>*, u16);
extern "C" RBNode<u16, 20>* TreeLinksShort_14052E2C0(CUtlRBTree<u16, 20>*, u16);
extern "C" RBNode<u16, 72>* TreeLinksShort_14052EC30(CUtlRBTree<u16, 72>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_14052F460(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_140535740(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 32>* TreeLinksShort_140538300(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 20>* TreeLinksShort_14054C540(CUtlRBTree<u16, 20>*, u16);
extern "C" RBNode<u16, 16>* TreeLinksShort_14059DFF0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 16>* TreeLinksShort_1406B6CA0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 72>* TreeLinksShort_1406BAB90(CUtlRBTree<u16, 72>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_14070EDA0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1407B4060(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1407B6720(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1407B6AE0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 32>* TreeLinksShort_1407B6C50(CUtlRBTree<u16, 32>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_1407B7180(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_140C8E7D0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_140C8EC40(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_140C8EFA0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 16>* TreeLinksShort_140D280E0(CUtlRBTree<u16, 16>*, u16);
extern "C" RBNode<u16, 12>* TreeLinksShort_140E7E3D0(CUtlRBTree<u16, 12>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_140E7E7F0(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_140E7FE60(CUtlRBTree<u16, 24>*, u16);
extern "C" RBNode<u16, 12>* TreeLinksShort_140F40760(CUtlRBTree<u16, 12>*, u16);
extern "C" RBNode<u16, 24>* TreeLinksShort_14105B150(CUtlRBTree<u16, 24>*, u16);

extern "C" void Tree_RotateLeftShort_1401EAA50(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140227C00(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateLeftShort_1402282E0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateLeftShort_140228560(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateLeftShort_14026F750(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_14026F9F0(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateLeftShort_1402A79A0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1402CEFC0(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateLeftShort_1402CF4B0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1402CF750(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateLeftShort_140397EC0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1403B3220(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1403E7FF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1403E84E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1404827A0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateLeftShort_140482A20(CUtlRBTree<u16, 12>*, u16);
extern "C" void Tree_RotateLeftShort_14049D870(CUtlRBTree<u16, 20>*, u16);
extern "C" void Tree_RotateLeftShort_1405304F0(CUtlRBTree<u16, 20>*, u16);
extern "C" void Tree_RotateLeftShort_140530790(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateLeftShort_140530A30(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140535A40(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140538AF0(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateLeftShort_14054C840(CUtlRBTree<u16, 20>*, u16);
extern "C" void Tree_RotateLeftShort_14059E2E0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateLeftShort_1406BC0B0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateLeftShort_1406BC570(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateLeftShort_140711950(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1407B82E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1407B87D0(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateLeftShort_1407B8CA0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1407B96E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_1407B9980(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140C8FDF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140C918E0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140C91B80(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140D29BD0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateLeftShort_140E80110(CUtlRBTree<u16, 12>*, u16);
extern "C" void Tree_RotateLeftShort_140E803B0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140E80BA0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateLeftShort_140F42DC0(CUtlRBTree<u16, 12>*, u16);
extern "C" void Tree_RotateLeftShort_14105B450(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1401EABA0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140227D40(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateRightShort_140228420(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateRightShort_1402286A0(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateRightShort_14026F8A0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_14026FB40(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateRightShort_1402A7AF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1402CF110(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateRightShort_1402CF600(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1402CF890(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateRightShort_140398010(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1403B3370(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1403E8140(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1403E8630(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1404828E0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateRightShort_140482B70(CUtlRBTree<u16, 12>*, u16);
extern "C" void Tree_RotateRightShort_14049D9C0(CUtlRBTree<u16, 20>*, u16);
extern "C" void Tree_RotateRightShort_140530640(CUtlRBTree<u16, 20>*, u16);
extern "C" void Tree_RotateRightShort_1405308E0(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateRightShort_140530B80(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140535B90(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140538C30(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateRightShort_14054C990(CUtlRBTree<u16, 20>*, u16);
extern "C" void Tree_RotateRightShort_14059E420(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateRightShort_1406BC1F0(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateRightShort_1406BC6C0(CUtlRBTree<u16, 72>*, u16);
extern "C" void Tree_RotateRightShort_140711AA0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1407B8430(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1407B8910(CUtlRBTree<u16, 32>*, u16);
extern "C" void Tree_RotateRightShort_1407B8DF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1407B9830(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_1407B9AD0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140C8FF40(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140C91A30(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140C91CD0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140D29D10(CUtlRBTree<u16, 16>*, u16);
extern "C" void Tree_RotateRightShort_140E80260(CUtlRBTree<u16, 12>*, u16);
extern "C" void Tree_RotateRightShort_140E80500(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140E80CF0(CUtlRBTree<u16, 24>*, u16);
extern "C" void Tree_RotateRightShort_140F42F10(CUtlRBTree<u16, 12>*, u16);
extern "C" void Tree_RotateRightShort_14105B5A0(CUtlRBTree<u16, 24>*, u16);

// @decomp va=0x1401ea190 symbol=Tree_RemoveRebalanceShort_1401EA190 status=cleaned name=sub_1401ea190 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_1401EA190(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1401EA0E0, Tree_RotateLeftShort_1401EAA50, Tree_RotateRightShort_1401EABA0>(tree, elem);
}

// @decomp va=0x1403b2dd0 symbol=Tree_RemoveRebalanceShort_1403B2DD0 status=cleaned name=sub_1403b2dd0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_1403B2DD0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403B2D20, Tree_RotateLeftShort_1403B3220, Tree_RotateRightShort_1403B3370>(tree, elem);
}

// @decomp va=0x1403e77c0 symbol=Tree_RemoveRebalanceShort_1403E77C0 status=cleaned name=sub_1403e77c0 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_1403E77C0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403E7710, Tree_RotateLeftShort_1403E7FF0, Tree_RotateRightShort_1403E8140>(tree, elem);
}

// @decomp va=0x1403e7c30 symbol=Tree_RemoveRebalanceShort_1403E7C30 status=cleaned name=sub_1403e7c30 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_1403E7C30(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403E7B80, Tree_RotateLeftShort_1403E84E0, Tree_RotateRightShort_1403E8630>(tree, elem);
}

// @decomp va=0x14070ee50 symbol=Tree_RemoveRebalanceShort_14070EE50 status=cleaned name=sub_14070ee50 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_14070EE50(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14070EDA0, Tree_RotateLeftShort_140711950, Tree_RotateRightShort_140711AA0>(tree, elem);
}

// @decomp va=0x1407b7230 symbol=Tree_RemoveRebalanceShort_1407B7230 status=cleaned name=sub_1407b7230 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_1407B7230(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B7180, Tree_RotateLeftShort_1407B8CA0, Tree_RotateRightShort_1407B8DF0>(tree, elem);
}

// @decomp va=0x140c8e880 symbol=Tree_RemoveRebalanceShort_140C8E880 status=cleaned name=sub_140c8e880 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_140C8E880(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8E7D0, Tree_RotateLeftShort_140C8FDF0, Tree_RotateRightShort_140C8FF40>(tree, elem);
}

// @decomp va=0x140c90530 symbol=Tree_RemoveRebalanceShort_140C90530 status=cleaned name=sub_140c90530 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_140C90530(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8EC40, Tree_RotateLeftShort_140C918E0, Tree_RotateRightShort_140C91A30>(tree, elem);
}

// @decomp va=0x140c90b40 symbol=Tree_RemoveRebalanceShort_140C90B40 status=cleaned name=sub_140c90b40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RemoveRebalanceShort_140C90B40(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RemoveRebalance<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8EFA0, Tree_RotateLeftShort_140C91B80, Tree_RotateRightShort_140C91CD0>(tree, elem);
}

// @decomp va=0x1401eaba0 symbol=Tree_RotateRightShort_1401EABA0 status=cleaned name=sub_1401eaba0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1401EABA0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1401EA0E0>(tree, elem);
}

// @decomp va=0x14026f8a0 symbol=Tree_RotateRightShort_14026F8A0 status=cleaned name=sub_14026f8a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_14026F8A0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14026B9C0>(tree, elem);
}

// @decomp va=0x1402a7af0 symbol=Tree_RotateRightShort_1402A7AF0 status=cleaned name=sub_1402a7af0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1402A7AF0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1402A76A0>(tree, elem);
}

// @decomp va=0x1402cf600 symbol=Tree_RotateRightShort_1402CF600 status=cleaned name=sub_1402cf600 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1402CF600(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1402CE040>(tree, elem);
}

// @decomp va=0x140398010 symbol=Tree_RotateRightShort_140398010 status=cleaned name=sub_140398010 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140398010(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140397BC0>(tree, elem);
}

// @decomp va=0x1403b3370 symbol=Tree_RotateRightShort_1403B3370 status=cleaned name=sub_1403b3370 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1403B3370(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403B2D20>(tree, elem);
}

// @decomp va=0x1403e8140 symbol=Tree_RotateRightShort_1403E8140 status=cleaned name=sub_1403e8140 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1403E8140(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403E7710>(tree, elem);
}

// @decomp va=0x1403e8630 symbol=Tree_RotateRightShort_1403E8630 status=cleaned name=sub_1403e8630 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1403E8630(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403E7B80>(tree, elem);
}

// @decomp va=0x140530b80 symbol=Tree_RotateRightShort_140530B80 status=cleaned name=sub_140530b80 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140530B80(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14052F460>(tree, elem);
}

// @decomp va=0x140535b90 symbol=Tree_RotateRightShort_140535B90 status=cleaned name=sub_140535b90 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140535B90(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140535740>(tree, elem);
}

// @decomp va=0x140711aa0 symbol=Tree_RotateRightShort_140711AA0 status=cleaned name=sub_140711aa0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140711AA0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14070EDA0>(tree, elem);
}

// @decomp va=0x1407b8430 symbol=Tree_RotateRightShort_1407B8430 status=cleaned name=sub_1407b8430 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1407B8430(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B4060>(tree, elem);
}

// @decomp va=0x1407b8df0 symbol=Tree_RotateRightShort_1407B8DF0 status=cleaned name=sub_1407b8df0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1407B8DF0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B7180>(tree, elem);
}

// @decomp va=0x1407b9830 symbol=Tree_RotateRightShort_1407B9830 status=cleaned name=sub_1407b9830 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1407B9830(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B6720>(tree, elem);
}

// @decomp va=0x1407b9ad0 symbol=Tree_RotateRightShort_1407B9AD0 status=cleaned name=sub_1407b9ad0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1407B9AD0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B6AE0>(tree, elem);
}

// @decomp va=0x140c8ff40 symbol=Tree_RotateRightShort_140C8FF40 status=cleaned name=sub_140c8ff40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140C8FF40(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8E7D0>(tree, elem);
}

// @decomp va=0x140c91a30 symbol=Tree_RotateRightShort_140C91A30 status=cleaned name=sub_140c91a30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140C91A30(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8EC40>(tree, elem);
}

// @decomp va=0x140c91cd0 symbol=Tree_RotateRightShort_140C91CD0 status=cleaned name=sub_140c91cd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140C91CD0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8EFA0>(tree, elem);
}

// @decomp va=0x140e80500 symbol=Tree_RotateRightShort_140E80500 status=cleaned name=sub_140e80500 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140E80500(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140E7E7F0>(tree, elem);
}

// @decomp va=0x140e80cf0 symbol=Tree_RotateRightShort_140E80CF0 status=cleaned name=sub_140e80cf0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140E80CF0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140E7FE60>(tree, elem);
}

// @decomp va=0x14105b5a0 symbol=Tree_RotateRightShort_14105B5A0 status=cleaned name=sub_14105b5a0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_14105B5A0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14105B150>(tree, elem);
}

// @decomp va=0x1401eaa50 symbol=Tree_RotateLeftShort_1401EAA50 status=cleaned name=sub_1401eaa50 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1401EAA50(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1401EA0E0>(tree, elem);
}

// @decomp va=0x14026f750 symbol=Tree_RotateLeftShort_14026F750 status=cleaned name=sub_14026f750 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_14026F750(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14026B9C0>(tree, elem);
}

// @decomp va=0x1402a79a0 symbol=Tree_RotateLeftShort_1402A79A0 status=cleaned name=sub_1402a79a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1402A79A0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1402A76A0>(tree, elem);
}

// @decomp va=0x1402cf4b0 symbol=Tree_RotateLeftShort_1402CF4B0 status=cleaned name=sub_1402cf4b0 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1402CF4B0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1402CE040>(tree, elem);
}

// @decomp va=0x140397ec0 symbol=Tree_RotateLeftShort_140397EC0 status=cleaned name=sub_140397ec0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140397EC0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140397BC0>(tree, elem);
}

// @decomp va=0x1403b3220 symbol=Tree_RotateLeftShort_1403B3220 status=cleaned name=sub_1403b3220 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1403B3220(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403B2D20>(tree, elem);
}

// @decomp va=0x1403e7ff0 symbol=Tree_RotateLeftShort_1403E7FF0 status=cleaned name=sub_1403e7ff0 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1403E7FF0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403E7710>(tree, elem);
}

// @decomp va=0x1403e84e0 symbol=Tree_RotateLeftShort_1403E84E0 status=cleaned name=sub_1403e84e0 subsys=rendering
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1403E84E0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1403E7B80>(tree, elem);
}

// @decomp va=0x140530a30 symbol=Tree_RotateLeftShort_140530A30 status=cleaned name=sub_140530a30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140530A30(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14052F460>(tree, elem);
}

// @decomp va=0x140535a40 symbol=Tree_RotateLeftShort_140535A40 status=cleaned name=sub_140535a40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140535A40(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140535740>(tree, elem);
}

// @decomp va=0x140711950 symbol=Tree_RotateLeftShort_140711950 status=cleaned name=sub_140711950 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140711950(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14070EDA0>(tree, elem);
}

// @decomp va=0x1407b82e0 symbol=Tree_RotateLeftShort_1407B82E0 status=cleaned name=sub_1407b82e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1407B82E0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B4060>(tree, elem);
}

// @decomp va=0x1407b8ca0 symbol=Tree_RotateLeftShort_1407B8CA0 status=cleaned name=sub_1407b8ca0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1407B8CA0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B7180>(tree, elem);
}

// @decomp va=0x1407b96e0 symbol=Tree_RotateLeftShort_1407B96E0 status=cleaned name=sub_1407b96e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1407B96E0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B6720>(tree, elem);
}

// @decomp va=0x1407b9980 symbol=Tree_RotateLeftShort_1407B9980 status=cleaned name=sub_1407b9980 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1407B9980(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_1407B6AE0>(tree, elem);
}

// @decomp va=0x140c8fdf0 symbol=Tree_RotateLeftShort_140C8FDF0 status=cleaned name=sub_140c8fdf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140C8FDF0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8E7D0>(tree, elem);
}

// @decomp va=0x140c918e0 symbol=Tree_RotateLeftShort_140C918E0 status=cleaned name=sub_140c918e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140C918E0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8EC40>(tree, elem);
}

// @decomp va=0x140c91b80 symbol=Tree_RotateLeftShort_140C91B80 status=cleaned name=sub_140c91b80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140C91B80(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140C8EFA0>(tree, elem);
}

// @decomp va=0x140e803b0 symbol=Tree_RotateLeftShort_140E803B0 status=cleaned name=sub_140e803b0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140E803B0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140E7E7F0>(tree, elem);
}

// @decomp va=0x140e80ba0 symbol=Tree_RotateLeftShort_140E80BA0 status=cleaned name=sub_140e80ba0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140E80BA0(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_140E7FE60>(tree, elem);
}

// @decomp va=0x14105b450 symbol=Tree_RotateLeftShort_14105B450 status=cleaned name=sub_14105b450 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_14105B450(CUtlRBTree<u16, 24>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 24>, RBNode<u16, 24>, u16, TreeLinksShort_14105B150>(tree, elem);
}

// @decomp va=0x140227d40 symbol=Tree_RotateRightShort_140227D40 status=cleaned name=sub_140227d40 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140227D40(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_1402244B0>(tree, elem);
}

// @decomp va=0x140228420 symbol=Tree_RotateRightShort_140228420 status=cleaned name=sub_140228420 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140228420(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_140224800>(tree, elem);
}

// @decomp va=0x1404828e0 symbol=Tree_RotateRightShort_1404828E0 status=cleaned name=sub_1404828e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1404828E0(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_140481D30>(tree, elem);
}

// @decomp va=0x14059e420 symbol=Tree_RotateRightShort_14059E420 status=cleaned name=sub_14059e420 subsys=physics
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_14059E420(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_14059DFF0>(tree, elem);
}

// @decomp va=0x1406bc1f0 symbol=Tree_RotateRightShort_1406BC1F0 status=cleaned name=sub_1406bc1f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1406BC1F0(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_1406B6CA0>(tree, elem);
}

// @decomp va=0x140d29d10 symbol=Tree_RotateRightShort_140D29D10 status=cleaned name=sub_140d29d10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140D29D10(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_140D280E0>(tree, elem);
}

// @decomp va=0x140227c00 symbol=Tree_RotateLeftShort_140227C00 status=cleaned name=sub_140227c00 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140227C00(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_1402244B0>(tree, elem);
}

// @decomp va=0x1402282e0 symbol=Tree_RotateLeftShort_1402282E0 status=cleaned name=sub_1402282e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1402282E0(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_140224800>(tree, elem);
}

// @decomp va=0x1404827a0 symbol=Tree_RotateLeftShort_1404827A0 status=cleaned name=sub_1404827a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1404827A0(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_140481D30>(tree, elem);
}

// @decomp va=0x14059e2e0 symbol=Tree_RotateLeftShort_14059E2E0 status=cleaned name=sub_14059e2e0 subsys=physics
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_14059E2E0(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_14059DFF0>(tree, elem);
}

// @decomp va=0x1406bc0b0 symbol=Tree_RotateLeftShort_1406BC0B0 status=cleaned name=sub_1406bc0b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1406BC0B0(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_1406B6CA0>(tree, elem);
}

// @decomp va=0x140d29bd0 symbol=Tree_RotateLeftShort_140D29BD0 status=cleaned name=sub_140d29bd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140D29BD0(CUtlRBTree<u16, 16>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 16>, RBNode<u16, 16>, u16, TreeLinksShort_140D280E0>(tree, elem);
}

// @decomp va=0x14026fb40 symbol=Tree_RotateRightShort_14026FB40 status=cleaned name=sub_14026fb40 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_14026FB40(CUtlRBTree<u16, 72>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinksShort_14026BF70>(tree, elem);
}

// @decomp va=0x1402cf110 symbol=Tree_RotateRightShort_1402CF110 status=cleaned name=sub_1402cf110 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1402CF110(CUtlRBTree<u16, 72>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinksShort_1402CE560>(tree, elem);
}

// @decomp va=0x1405308e0 symbol=Tree_RotateRightShort_1405308E0 status=cleaned name=sub_1405308e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1405308E0(CUtlRBTree<u16, 72>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinksShort_14052EC30>(tree, elem);
}

// @decomp va=0x1406bc6c0 symbol=Tree_RotateRightShort_1406BC6C0 status=cleaned name=sub_1406bc6c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1406BC6C0(CUtlRBTree<u16, 72>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinksShort_1406BAB90>(tree, elem);
}

// @decomp va=0x14026f9f0 symbol=Tree_RotateLeftShort_14026F9F0 status=cleaned name=sub_14026f9f0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_14026F9F0(CUtlRBTree<u16, 72>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinksShort_14026BF70>(tree, elem);
}

// @decomp va=0x1402cefc0 symbol=Tree_RotateLeftShort_1402CEFC0 status=cleaned name=sub_1402cefc0 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1402CEFC0(CUtlRBTree<u16, 72>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinksShort_1402CE560>(tree, elem);
}

// @decomp va=0x140530790 symbol=Tree_RotateLeftShort_140530790 status=cleaned name=sub_140530790 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140530790(CUtlRBTree<u16, 72>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinksShort_14052EC30>(tree, elem);
}

// @decomp va=0x1406bc570 symbol=Tree_RotateLeftShort_1406BC570 status=cleaned name=sub_1406bc570 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1406BC570(CUtlRBTree<u16, 72>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 72>, RBNode<u16, 72>, u16, TreeLinksShort_1406BAB90>(tree, elem);
}

// @decomp va=0x1402286a0 symbol=Tree_RotateRightShort_1402286A0 status=cleaned name=sub_1402286a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1402286A0(CUtlRBTree<u16, 32>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinksShort_140225610>(tree, elem);
}

// @decomp va=0x1402cf890 symbol=Tree_RotateRightShort_1402CF890 status=cleaned name=sub_1402cf890 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1402CF890(CUtlRBTree<u16, 32>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinksShort_1402CE2B0>(tree, elem);
}

// @decomp va=0x140538c30 symbol=Tree_RotateRightShort_140538C30 status=cleaned name=sub_140538c30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140538C30(CUtlRBTree<u16, 32>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinksShort_140538300>(tree, elem);
}

// @decomp va=0x1407b8910 symbol=Tree_RotateRightShort_1407B8910 status=cleaned name=sub_1407b8910 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_1407B8910(CUtlRBTree<u16, 32>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinksShort_1407B6C50>(tree, elem);
}

// @decomp va=0x140228560 symbol=Tree_RotateLeftShort_140228560 status=cleaned name=sub_140228560 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140228560(CUtlRBTree<u16, 32>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinksShort_140225610>(tree, elem);
}

// @decomp va=0x1402cf750 symbol=Tree_RotateLeftShort_1402CF750 status=cleaned name=sub_1402cf750 subsys=network
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1402CF750(CUtlRBTree<u16, 32>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinksShort_1402CE2B0>(tree, elem);
}

// @decomp va=0x140538af0 symbol=Tree_RotateLeftShort_140538AF0 status=cleaned name=sub_140538af0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140538AF0(CUtlRBTree<u16, 32>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinksShort_140538300>(tree, elem);
}

// @decomp va=0x1407b87d0 symbol=Tree_RotateLeftShort_1407B87D0 status=cleaned name=sub_1407b87d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1407B87D0(CUtlRBTree<u16, 32>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 32>, RBNode<u16, 32>, u16, TreeLinksShort_1407B6C50>(tree, elem);
}

// @decomp va=0x140482b70 symbol=Tree_RotateRightShort_140482B70 status=cleaned name=sub_140482b70 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140482B70(CUtlRBTree<u16, 12>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16, TreeLinksShort_140481FC0>(tree, elem);
}

// @decomp va=0x140e80260 symbol=Tree_RotateRightShort_140E80260 status=cleaned name=sub_140e80260 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140E80260(CUtlRBTree<u16, 12>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16, TreeLinksShort_140E7E3D0>(tree, elem);
}

// @decomp va=0x140f42f10 symbol=Tree_RotateRightShort_140F42F10 status=cleaned name=sub_140f42f10 subsys=particles
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140F42F10(CUtlRBTree<u16, 12>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16, TreeLinksShort_140F40760>(tree, elem);
}

// @decomp va=0x14049d9c0 symbol=Tree_RotateRightShort_14049D9C0 status=cleaned name=sub_14049d9c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_14049D9C0(CUtlRBTree<u16, 20>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16, TreeLinksShort_14049D570>(tree, elem);
}

// @decomp va=0x140530640 symbol=Tree_RotateRightShort_140530640 status=cleaned name=sub_140530640 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_140530640(CUtlRBTree<u16, 20>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16, TreeLinksShort_14052E2C0>(tree, elem);
}

// @decomp va=0x14054c990 symbol=Tree_RotateRightShort_14054C990 status=cleaned name=sub_14054c990 subsys=physics
extern "C" DECOMP_NOINLINE void Tree_RotateRightShort_14054C990(CUtlRBTree<u16, 20>* tree, u16 elem)
{
    RotateRightShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16, TreeLinksShort_14054C540>(tree, elem);
}

// @decomp va=0x140482a20 symbol=Tree_RotateLeftShort_140482A20 status=cleaned name=sub_140482a20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140482A20(CUtlRBTree<u16, 12>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16, TreeLinksShort_140481FC0>(tree, elem);
}

// @decomp va=0x140e80110 symbol=Tree_RotateLeftShort_140E80110 status=cleaned name=sub_140e80110 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140E80110(CUtlRBTree<u16, 12>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16, TreeLinksShort_140E7E3D0>(tree, elem);
}

// @decomp va=0x140f42dc0 symbol=Tree_RotateLeftShort_140F42DC0 status=cleaned name=sub_140f42dc0 subsys=particles
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_140F42DC0(CUtlRBTree<u16, 12>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 12>, RBNode<u16, 12>, u16, TreeLinksShort_140F40760>(tree, elem);
}

// @decomp va=0x14049d870 symbol=Tree_RotateLeftShort_14049D870 status=cleaned name=sub_14049d870 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_14049D870(CUtlRBTree<u16, 20>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16, TreeLinksShort_14049D570>(tree, elem);
}

// @decomp va=0x1405304f0 symbol=Tree_RotateLeftShort_1405304F0 status=cleaned name=sub_1405304f0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_1405304F0(CUtlRBTree<u16, 20>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16, TreeLinksShort_14052E2C0>(tree, elem);
}

// @decomp va=0x14054c840 symbol=Tree_RotateLeftShort_14054C840 status=cleaned name=sub_14054c840 subsys=physics
extern "C" DECOMP_NOINLINE void Tree_RotateLeftShort_14054C840(CUtlRBTree<u16, 20>* tree, u16 elem)
{
    RotateLeftShort<CUtlRBTree<u16, 20>, RBNode<u16, 20>, u16, TreeLinksShort_14054C540>(tree, elem);
}
