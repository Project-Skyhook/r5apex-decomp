// Particle-side tiny integer helpers.

#include "tier0/platform.h"
#include <intrin.h>

struct CEdictFlags_PT
{
    u8 pad00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobals_PT
{
    u8 pad00[0x78];
    CEdictFlags_PT* m_pEdicts; // +0x78
};

extern "C" CGlobals_PT* g_pGlobals_PT;
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);

static FORCEINLINE void MarkChanged_PT(u8* ent)
{
    s16 idx = *reinterpret_cast<s16*>(ent + 0x58);
    if (idx != -1)
        _InterlockedOr16(&g_pGlobals_PT->m_pEdicts->m_Flags[idx], 0x200);
}

struct TreeNode_PT
{
    u8 pad00[0x18];
    s32 parent; // +0x18
    s32 left;   // +0x1c
    s32 right;  // +0x20
    u32 pad24;
}; // size 0x28 = 40B

struct Tree_PT
{
    u8 pad00[0x18];
    TreeNode_PT* nodes; // +0x18
};

// Performs a left rotation at node index x in an indexed binary search tree, updating *root when needed.
// @decomp va=0x140f7a630 symbol=Tree_RotateLeft_f7a630 status=cleaned name=CRBTree::RotateLeft subsys=particles
extern "C" DECOMP_NOINLINE void Tree_RotateLeft_f7a630(Tree_PT* self, s32 x, s32* root)
{
    TreeNode_PT* nodes = self->nodes;
    s32 y = nodes[x].right;
    if (!y)
        return;
    s32 yl = nodes[y].left;
    nodes[x].right = yl;
    if (yl)
        self->nodes[yl].parent = x;
    nodes[y].parent = nodes[x].parent;
    if (nodes[x].parent > 0)
    {
        if (x == self->nodes[nodes[x].parent].left)
            self->nodes[nodes[x].parent].left = y;
        else
            self->nodes[nodes[x].parent].right = y;
    }
    else
    {
        *root = y;
    }
    nodes[y].left = x;
    nodes[x].parent = y;
}

// Performs a right rotation at node index x in an indexed binary search tree, updating *root when needed.
// @decomp va=0x140f7a6e0 symbol=Tree_RotateRight_f7a6e0 status=cleaned name=CRBTree::RotateRight subsys=particles
extern "C" DECOMP_NOINLINE void Tree_RotateRight_f7a6e0(Tree_PT* self, s32 x, s32* root)
{
    TreeNode_PT* nodes = self->nodes;
    s32 y = nodes[x].left;
    if (!y)
        return;
    s32 yr = nodes[y].right;
    nodes[x].left = yr;
    if (yr)
        self->nodes[yr].parent = x;
    nodes[y].parent = nodes[x].parent;
    if (nodes[x].parent > 0)
    {
        if (x == self->nodes[nodes[x].parent].right)
            self->nodes[nodes[x].parent].right = y;
        else
            self->nodes[nodes[x].parent].left = y;
    }
    else
    {
        *root = y;
    }
    nodes[y].right = x;
    nodes[x].parent = y;
}

struct LinkNode_PT
{
    u64 data;
    u16 prev; // +0x08
    u16 next; // +0x0a
    u32 pad;
}; // size 0x10

extern "C" LinkNode_PT* g_pNodes_bcb2e0;
extern "C" u16 g_nCap_bcb2e0;
extern "C" u16 g_nMaxUsed_bcb2e0;
extern "C" u16 g_nHead_bcb2e0;
extern "C" u16 g_nTail_bcb2e0;
extern "C" u16 g_nCount_bcb2e0;

struct TeamFlags_PT
{
    u8 pad00[0x8028];
    u64 m_Bits[2]; // +0x8028
};

extern "C" TeamFlags_PT g_TeamFlags_bb6760;
extern "C" u8* g_pWorldEnt_bb6760;
extern "C" const char g_szTeamErr_bb6760[];

struct AttrDesc_PT
{
    s32 m_nOffset; // +0x00
    s32 m_nStride; // +0x04
};

extern "C" AttrDesc_PT g_AttrDesc_b8ab40;
