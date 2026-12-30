#include "tier1/utl_tree_ops.h"
#include <string.h>

// ============================================================================
// RPak / FileSystem / Localize / MaterialSystem CUtlRBTree Operations
// (subsys=files_and_rpak)
// ============================================================================

using RBNode32_20_Rp     = UtlTree::RBNode<int32, 0x20>;
using CUtlRBTree32_20_Rp = UtlTree::CUtlRBTree<int32, 0x20>;
using RBNodeU32_20_Rp     = UtlTree::RBNode<uint32, 0x20>;
using CUtlRBTreeU32_20_Rp = UtlTree::CUtlRBTree<uint32, 0x20>;
using RBNode32_40_Rp     = UtlTree::RBNode<int32, 0x40>;
using CUtlRBTree32_40_Rp = UtlTree::CUtlRBTree<int32, 0x40>;
using RBNode16_18_Rp     = UtlTree::RBNode<uint16, 0x18>;
using CUtlRBTree16_18_Rp = UtlTree::CUtlRBTree<uint16, 0x18>;

extern "C" RBNode32_20_Rp* TreeLinks_140363290(CUtlRBTree32_20_Rp*, int32);
extern "C" void RotateLeft_140363CD0(CUtlRBTree32_20_Rp*, int32);
extern "C" void RotateRight_140363DF0(CUtlRBTree32_20_Rp*, int32);

extern "C" RBNode32_20_Rp* TreeLinks_140363320(CUtlRBTree32_20_Rp*, int32);
extern "C" void RotateLeft_140363F10(CUtlRBTree32_20_Rp*, int32);
extern "C" void RotateRight_140364030(CUtlRBTree32_20_Rp*, int32);

extern "C" RBNode32_40_Rp* TreeLinks_140392C90(CUtlRBTree32_40_Rp*, int32);
extern "C" void RotateLeft_140393840(CUtlRBTree32_40_Rp*, int32);
extern "C" void RotateRight_140393960(CUtlRBTree32_40_Rp*, int32);

extern "C" RBNode32_20_Rp* TreeLinks_1403A6F60(CUtlRBTree32_20_Rp*, int32);
extern "C" void RotateLeft_1403A7660(CUtlRBTree32_20_Rp*, int32);
extern "C" void RotateRight_1403A7780(CUtlRBTree32_20_Rp*, int32);

extern "C" RBNodeU32_20_Rp* TreeLinks_1403A6D90(CUtlRBTreeU32_20_Rp*, uint32);
extern "C" void RotateLeft_1403A7420(CUtlRBTreeU32_20_Rp*, uint32);
extern "C" void RotateRight_1403A7540(CUtlRBTreeU32_20_Rp*, uint32);

extern "C" RBNode16_18_Rp* TreeLinks_1403B2D20(CUtlRBTree16_18_Rp* tree, uint16 elem);

// @decomp va=0x140363630 symbol=CUtlRBTree32_20_InsertRebalance_A status=cleaned name=CUtlRBTree32_20_InsertRebalance_A subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_A(CUtlRBTree32_20_Rp* self, int32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_Rp, RBNode32_20_Rp, int32,
        TreeLinks_140363290, RotateLeft_140363CD0, RotateRight_140363DF0>(self, elem);
}

// @decomp va=0x140363850 symbol=CUtlRBTree32_20_InsertRebalance_B status=cleaned name=CUtlRBTree32_20_InsertRebalance_B subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_B(CUtlRBTree32_20_Rp* self, int32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_Rp, RBNode32_20_Rp, int32,
        TreeLinks_140363320, RotateLeft_140363F10, RotateRight_140364030>(self, elem);
}

// @decomp va=0x1403931e0 symbol=CUtlRBTree32_40_InsertRebalance_Zip status=cleaned name=CUtlRBTree32_40_InsertRebalance_Zip subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTree32_40_InsertRebalance_Zip(CUtlRBTree32_40_Rp* self, int32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_40_Rp, RBNode32_40_Rp, int32,
        TreeLinks_140392C90, RotateLeft_140393840, RotateRight_140393960>(self, elem);
}

// @decomp va=0x1403a7200 symbol=CUtlRBTree32_20_InsertRebalance_LocA status=cleaned name=CUtlRBTree32_20_InsertRebalance_LocA subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_LocA(CUtlRBTree32_20_Rp* self, int32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTree32_20_Rp, RBNode32_20_Rp, int32,
        TreeLinks_1403A6F60, RotateLeft_1403A7660, RotateRight_1403A7780>(self, elem);
}

// @decomp va=0x1403a6ff0 symbol=CUtlRBTreeU32_20_InsertRebalance_LocB status=cleaned name=CUtlRBTreeU32_20_InsertRebalance_LocB subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTreeU32_20_InsertRebalance_LocB(CUtlRBTreeU32_20_Rp* self, uint32 elem)
{
    UtlTree::InsertRebalance<CUtlRBTreeU32_20_Rp, RBNodeU32_20_Rp, uint32,
        TreeLinks_1403A6D90, RotateLeft_1403A7420, RotateRight_1403A7540>(self, elem);
}

// @decomp va=0x1403929e0 symbol=CZip_RBTree_NextInorder status=cleaned name=CZip_RBTree_NextInorder subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CZip_RBTree_NextInorder(CUtlRBTree32_40_Rp* pTree, int32 nIdx)
{
    int32 right = TreeLinks_140392C90(pTree, nIdx)->m_Right;
    RBNode32_40_Rp* pNode = TreeLinks_140392C90(pTree, nIdx);
    if (right != -1)
    {
        int32 cur = pNode->m_Right;
        while (TreeLinks_140392C90(pTree, cur)->m_Left != -1)
            cur = TreeLinks_140392C90(pTree, cur)->m_Left;
        return cur;
    }
    int32 parent = pNode->m_Parent;
    while (TreeLinks_140392C90(pTree, TreeLinks_140392C90(pTree, nIdx)->m_Parent)->m_Right == nIdx)
    {
        nIdx = parent;
        if (parent == -1)
            break;
        parent = TreeLinks_140392C90(pTree, parent)->m_Parent;
    }
    return parent;
}

// @decomp va=0x1403ba1a0 symbol=CMaterialSystem_NextMaterial status=cleaned name=CMaterialSystem::vfunc_106 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterialSystem_NextMaterial(uint8* self, uint16 nIdx)
{
    CUtlRBTree16_18_Rp* pTree = (CUtlRBTree16_18_Rp*)(self + 0x3D0);
    uint16 right = TreeLinks_1403B2D20(pTree, nIdx)->m_Right;
    RBNode16_18_Rp* pNode = TreeLinks_1403B2D20(pTree, nIdx);
    if (right != 0xFFFF)
    {
        uint16 cur = pNode->m_Right;
        while (TreeLinks_1403B2D20(pTree, cur)->m_Left != 0xFFFF)
            cur = TreeLinks_1403B2D20(pTree, cur)->m_Left;
        return cur;
    }
    uint16 parent = pNode->m_Parent;
    while (TreeLinks_1403B2D20(pTree, TreeLinks_1403B2D20(pTree, nIdx)->m_Parent)->m_Right == nIdx)
    {
        nIdx = parent;
        if (parent == 0xFFFF)
            break;
        parent = TreeLinks_1403B2D20(pTree, parent)->m_Parent;
    }
    return parent;
}
