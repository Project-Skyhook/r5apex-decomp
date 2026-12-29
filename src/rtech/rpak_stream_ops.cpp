#include "tier0/platform.h"
#include <string.h>

// ============================================================================
// RPak / FileSystem / Localize / MaterialSystem CUtlRBTree Operations
// (subsys=files_and_rpak)
// ============================================================================

template <typename IdxT, size_t NodeSize>
struct RBNode_Rp
{
    IdxT  m_Left;
    IdxT  m_Right;
    IdxT  m_Parent;
    IdxT  m_Tag;
    uint8 m_pad[NodeSize - 4 * sizeof(IdxT)];
};

template <typename IdxT, size_t NodeSize>
struct CUtlRBTree_Rp
{
    bool (*m_LessFunc)(const void*, const void*); // +0x00
    RBNode_Rp<IdxT, NodeSize>* m_pElements;       // +0x08
    int32                      m_nNumAllocated;   // +0x10
    uint8                      m_pad14[0x0C];
    IdxT                       m_Root;            // +0x20
    IdxT                       m_NumElements;     // +0x24
    IdxT                       m_FirstFree;       // +0x28
    IdxT                       m_LastAlloc;       // +0x2C
};

using RBNode32_20_Rp     = RBNode_Rp<int32, 0x20>;
using CUtlRBTree32_20_Rp = CUtlRBTree_Rp<int32, 0x20>;
using RBNodeU32_20_Rp     = RBNode_Rp<uint32, 0x20>;
using CUtlRBTreeU32_20_Rp = CUtlRBTree_Rp<uint32, 0x20>;
using RBNode32_40_Rp     = RBNode_Rp<int32, 0x40>;
using CUtlRBTree32_40_Rp = CUtlRBTree_Rp<int32, 0x40>;
using RBNode16_18_Rp     = RBNode_Rp<uint16, 0x18>;
using CUtlRBTree16_18_Rp = CUtlRBTree_Rp<uint16, 0x18>;

extern "C" RBNode32_20_Rp* RBTree32_20_Links_Rp(CUtlRBTree32_20_Rp* tree, int32 elem);
extern "C" void RBTree32_20_RotateLeft_Rp(CUtlRBTree32_20_Rp* tree, int32 elem);
extern "C" void RBTree32_20_RotateRight_Rp(CUtlRBTree32_20_Rp* tree, int32 elem);

extern "C" RBNodeU32_20_Rp* RBTreeU32_20_Links_Rp(CUtlRBTreeU32_20_Rp* tree, uint32 elem);
extern "C" void RBTreeU32_20_RotateLeft_Rp(CUtlRBTreeU32_20_Rp* tree, uint32 elem);
extern "C" void RBTreeU32_20_RotateRight_Rp(CUtlRBTreeU32_20_Rp* tree, uint32 elem);

extern "C" RBNode32_40_Rp* RBTree32_40_Links_Rp(CUtlRBTree32_40_Rp* tree, int32 elem);
extern "C" void RBTree32_40_RotateLeft_Rp(CUtlRBTree32_40_Rp* tree, int32 elem);
extern "C" void RBTree32_40_RotateRight_Rp(CUtlRBTree32_40_Rp* tree, int32 elem);

extern "C" RBNode16_18_Rp* RBTree16_18_Links_Rp(CUtlRBTree16_18_Rp* tree, uint16 elem);
extern "C" void RBTree16_18_RotateLeft_Rp(CUtlRBTree16_18_Rp* tree, uint16 elem);
extern "C" void RBTree16_18_RotateRight_Rp(CUtlRBTree16_18_Rp* tree, uint16 elem);

// ============================================================================
// Verified Exact Matches (Preserved — 7 functions, 3,064B)
// ============================================================================

template <typename TreeT, typename NodeT, typename IdxT,
    NodeT* (*LinksFn)(TreeT*, IdxT),
    void (*RotL)(TreeT*, IdxT),
    void (*RotR)(TreeT*, IdxT)>
static DECOMP_FORCEINLINE void RBTree_InsertRebalance_Impl(TreeT* self, IdxT elem)
{
    while (elem != self->m_Root && LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = LinksFn(self, elem)->m_Parent;
        IdxT grandparent = LinksFn(self, parent)->m_Parent;
        IdxT gpLeft = LinksFn(self, LinksFn(self, parent)->m_Parent)->m_Left;
        NodeT* gpNode = LinksFn(self, grandparent);
        if (gpLeft == parent)
        {
            IdxT uncle = gpNode->m_Right;
            if (LinksFn(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotL(self, elem);
                    parent = LinksFn(self, elem)->m_Parent;
                    grandparent = LinksFn(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotR(self, grandparent);
            }
        }
        else
        {
            IdxT uncle = gpNode->m_Left;
            if (LinksFn(self, uncle)->m_Tag == 0)
            {
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[uncle].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotR(self, elem);
                    parent = LinksFn(self, elem)->m_Parent;
                    grandparent = LinksFn(self, parent)->m_Parent;
                }
                self->m_pElements[parent].m_Tag = 1;
                self->m_pElements[grandparent].m_Tag = 0;
                RotL(self, grandparent);
            }
        }
    }
    self->m_pElements[self->m_Root].m_Tag = 1;
}

// @decomp va=0x140363630 symbol=CUtlRBTree32_20_InsertRebalance_A status=cleaned name=CUtlRBTree32_20_InsertRebalance_A subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_A(CUtlRBTree32_20_Rp* self, int32 elem)
{
    RBTree_InsertRebalance_Impl<CUtlRBTree32_20_Rp, RBNode32_20_Rp, int32, RBTree32_20_Links_Rp, RBTree32_20_RotateLeft_Rp, RBTree32_20_RotateRight_Rp>(self, elem);
}

// @decomp va=0x140363850 symbol=CUtlRBTree32_20_InsertRebalance_B status=cleaned name=CUtlRBTree32_20_InsertRebalance_B subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_B(CUtlRBTree32_20_Rp* self, int32 elem)
{
    RBTree_InsertRebalance_Impl<CUtlRBTree32_20_Rp, RBNode32_20_Rp, int32, RBTree32_20_Links_Rp, RBTree32_20_RotateLeft_Rp, RBTree32_20_RotateRight_Rp>(self, elem);
}

// @decomp va=0x1403931e0 symbol=CUtlRBTree32_40_InsertRebalance_Zip status=cleaned name=CUtlRBTree32_40_InsertRebalance_Zip subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTree32_40_InsertRebalance_Zip(CUtlRBTree32_40_Rp* self, int32 elem)
{
    RBTree_InsertRebalance_Impl<CUtlRBTree32_40_Rp, RBNode32_40_Rp, int32, RBTree32_40_Links_Rp, RBTree32_40_RotateLeft_Rp, RBTree32_40_RotateRight_Rp>(self, elem);
}

// @decomp va=0x1403a7200 symbol=CUtlRBTree32_20_InsertRebalance_LocA status=cleaned name=CUtlRBTree32_20_InsertRebalance_LocA subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_LocA(CUtlRBTree32_20_Rp* self, int32 elem)
{
    RBTree_InsertRebalance_Impl<CUtlRBTree32_20_Rp, RBNode32_20_Rp, int32, RBTree32_20_Links_Rp, RBTree32_20_RotateLeft_Rp, RBTree32_20_RotateRight_Rp>(self, elem);
}

// @decomp va=0x1403a6ff0 symbol=CUtlRBTreeU32_20_InsertRebalance_LocB status=cleaned name=CUtlRBTreeU32_20_InsertRebalance_LocB subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CUtlRBTreeU32_20_InsertRebalance_LocB(CUtlRBTreeU32_20_Rp* self, uint32 elem)
{
    RBTree_InsertRebalance_Impl<CUtlRBTreeU32_20_Rp, RBNodeU32_20_Rp, uint32, RBTreeU32_20_Links_Rp, RBTreeU32_20_RotateLeft_Rp, RBTreeU32_20_RotateRight_Rp>(self, elem);
}

// @decomp va=0x1403929e0 symbol=CZip_RBTree_NextInorder status=cleaned name=CZip_RBTree_NextInorder subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CZip_RBTree_NextInorder(CUtlRBTree32_40_Rp* pTree, int32 nIdx)
{
    int32 right = RBTree32_40_Links_Rp(pTree, nIdx)->m_Right;
    RBNode32_40_Rp* pNode = RBTree32_40_Links_Rp(pTree, nIdx);
    if (right != -1)
    {
        int32 cur = pNode->m_Right;
        while (RBTree32_40_Links_Rp(pTree, cur)->m_Left != -1)
            cur = RBTree32_40_Links_Rp(pTree, cur)->m_Left;
        return cur;
    }
    int32 parent = pNode->m_Parent;
    while (RBTree32_40_Links_Rp(pTree, RBTree32_40_Links_Rp(pTree, nIdx)->m_Parent)->m_Right == nIdx)
    {
        nIdx = parent;
        if (parent == -1)
            break;
        parent = RBTree32_40_Links_Rp(pTree, parent)->m_Parent;
    }
    return parent;
}

// @decomp va=0x1403ba1a0 symbol=CMaterialSystem_NextMaterial status=cleaned name=CMaterialSystem::vfunc_106 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterialSystem_NextMaterial(uint8* self, uint16 nIdx)
{
    CUtlRBTree16_18_Rp* pTree = (CUtlRBTree16_18_Rp*)(self + 0x3D0);
    uint16 right = RBTree16_18_Links_Rp(pTree, nIdx)->m_Right;
    RBNode16_18_Rp* pNode = RBTree16_18_Links_Rp(pTree, nIdx);
    if (right != 0xFFFF)
    {
        uint16 cur = pNode->m_Right;
        while (RBTree16_18_Links_Rp(pTree, cur)->m_Left != 0xFFFF)
            cur = RBTree16_18_Links_Rp(pTree, cur)->m_Left;
        return cur;
    }
    uint16 parent = pNode->m_Parent;
    while (RBTree16_18_Links_Rp(pTree, RBTree16_18_Links_Rp(pTree, nIdx)->m_Parent)->m_Right == nIdx)
    {
        nIdx = parent;
        if (parent == 0xFFFF)
            break;
        parent = RBTree16_18_Links_Rp(pTree, parent)->m_Parent;
    }
    return parent;
}
