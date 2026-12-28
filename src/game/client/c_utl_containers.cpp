#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client CUtlRBTree template instantiations (client_entities)
// ---------------------------------------------------------------------------

template <typename IdxT, size_t NodeSize>
struct RBNode_CL
{
    IdxT  m_Left;
    IdxT  m_Right;
    IdxT  m_Parent;
    IdxT  m_Tag;
    u8    m_pad[NodeSize - 4 * sizeof(IdxT)];
};

template <typename IdxT, size_t NodeSize>
struct CUtlRBTree_CL
{
    bool (*m_LessFunc)(const void*, const void*); // +0x00
    RBNode_CL<IdxT, NodeSize>* m_pElements;       // +0x08
    s32                        m_nNumAllocated;   // +0x10
    u8                         m_pad14[0x0C];
    IdxT                       m_Root;            // +0x20
    IdxT                       m_NumElements;     // +0x24
    IdxT                       m_FirstFree;       // +0x28
    IdxT                       m_LastAlloc;       // +0x2C
};

using RBNode32_20_CL     = RBNode_CL<s32, 0x20>;
using CUtlRBTree32_20_CL = CUtlRBTree_CL<s32, 0x20>;
using RBNode32_38_CL     = RBNode_CL<s32, 0x38>;
using CUtlRBTree32_38_CL = CUtlRBTree_CL<s32, 0x38>;

extern "C" {
RBNode32_20_CL* RBTree32_20_Links_CL(CUtlRBTree32_20_CL* tree, s32 elem);
void RBTree32_20_RotateLeft_CL(CUtlRBTree32_20_CL* tree, s32 elem);
void RBTree32_20_RotateRight_CL(CUtlRBTree32_20_CL* tree, s32 elem);

RBNode32_38_CL* RBTree32_38_Links_CL(CUtlRBTree32_38_CL* tree, s32 elem);
void RBTree32_38_RotateLeft_CL(CUtlRBTree32_38_CL* tree, s32 elem);
void RBTree32_38_RotateRight_CL(CUtlRBTree32_38_CL* tree, s32 elem);

extern void* g_RegTargets_CL[12];
extern void* g_RegValues_CL[12];
void RegisterClientTableEntry_CL(void* pTarget, void* pVal);
}

template <typename TreeT, typename NodeT, typename IdxT,
    NodeT* (*LinksFn)(TreeT*, IdxT),
    void (*RotL)(TreeT*, IdxT),
    void (*RotR)(TreeT*, IdxT)>
static FORCEINLINE void RBTree_InsertRebalance_CL(TreeT* self, IdxT elem)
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

extern "C" {

// @decomp va=0x1406bc330 symbol=CUtlRBTree32_38_InsertRebalance_6bc330 status=cleaned name=sub_1406bc330 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_38_InsertRebalance_6bc330(CUtlRBTree32_38_CL* self, s32 elem)
{
    RBTree_InsertRebalance_CL<CUtlRBTree32_38_CL, RBNode32_38_CL, s32, RBTree32_38_Links_CL, RBTree32_38_RotateLeft_CL, RBTree32_38_RotateRight_CL>(self, elem);
}

// @decomp va=0x140712340 symbol=CUtlRBTree32_20_InsertRebalance_712340 status=cleaned name=sub_140712340 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_712340(CUtlRBTree32_20_CL* self, s32 elem)
{
    RBTree_InsertRebalance_CL<CUtlRBTree32_20_CL, RBNode32_20_CL, s32, RBTree32_20_Links_CL, RBTree32_20_RotateLeft_CL, RBTree32_20_RotateRight_CL>(self, elem);
}

// @decomp va=0x140712cc0 symbol=CUtlRBTree32_20_InsertRebalance_712cc0 status=cleaned name=sub_140712cc0 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_712cc0(CUtlRBTree32_20_CL* self, s32 elem)
{
    RBTree_InsertRebalance_CL<CUtlRBTree32_20_CL, RBNode32_20_CL, s32, RBTree32_20_Links_CL, RBTree32_20_RotateLeft_CL, RBTree32_20_RotateRight_CL>(self, elem);
}

// @decomp va=0x1407130d0 symbol=CUtlRBTree32_20_InsertRebalance_7130d0 status=cleaned name=sub_1407130d0 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_7130d0(CUtlRBTree32_20_CL* self, s32 elem)
{
    RBTree_InsertRebalance_CL<CUtlRBTree32_20_CL, RBNode32_20_CL, s32, RBTree32_20_Links_CL, RBTree32_20_RotateLeft_CL, RBTree32_20_RotateRight_CL>(self, elem);
}

// @decomp va=0x1407132f0 symbol=CUtlRBTree32_20_InsertRebalance_7132f0 status=cleaned name=sub_1407132f0 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_7132f0(CUtlRBTree32_20_CL* self, s32 elem)
{
    RBTree_InsertRebalance_CL<CUtlRBTree32_20_CL, RBNode32_20_CL, s32, RBTree32_20_Links_CL, RBTree32_20_RotateLeft_CL, RBTree32_20_RotateRight_CL>(self, elem);
}

// @decomp va=0x140713700 symbol=CUtlRBTree32_20_InsertRebalance_713700 status=cleaned name=sub_140713700 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_713700(CUtlRBTree32_20_CL* self, s32 elem)
{
    RBTree_InsertRebalance_CL<CUtlRBTree32_20_CL, RBNode32_20_CL, s32, RBTree32_20_Links_CL, RBTree32_20_RotateLeft_CL, RBTree32_20_RotateRight_CL>(self, elem);
}

// @decomp va=0x140713b60 symbol=CUtlRBTree32_20_InsertRebalance_713b60 status=cleaned name=sub_140713b60 subsys=client_entities
DECOMP_NOINLINE void CUtlRBTree32_20_InsertRebalance_713b60(CUtlRBTree32_20_CL* self, s32 elem)
{
    RBTree_InsertRebalance_CL<CUtlRBTree32_20_CL, RBNode32_20_CL, s32, RBTree32_20_Links_CL, RBTree32_20_RotateLeft_CL, RBTree32_20_RotateRight_CL>(self, elem);
}

// @decomp va=0x14073b5d0 symbol=ClientTable_RegisterAll_73b5d0 status=cleaned name=sub_14073b5d0 subsys=client_entities
DECOMP_NOINLINE void ClientTable_RegisterAll_73b5d0()
{
    RegisterClientTableEntry_CL(&g_RegTargets_CL[0], &g_RegValues_CL[0]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[1], &g_RegValues_CL[1]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[2], &g_RegValues_CL[2]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[3], &g_RegValues_CL[3]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[4], &g_RegValues_CL[4]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[5], &g_RegValues_CL[5]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[6], &g_RegValues_CL[6]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[7], &g_RegValues_CL[7]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[8], &g_RegValues_CL[8]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[9], &g_RegValues_CL[9]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[10], &g_RegValues_CL[10]);
    RegisterClientTableEntry_CL(&g_RegTargets_CL[11], &g_RegValues_CL[11]);
}

}
