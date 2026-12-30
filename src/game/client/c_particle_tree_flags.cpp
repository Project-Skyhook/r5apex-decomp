// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct FlagTreeNode
{
    u8 m_pad00[0xE4];
    u32 m_fFlags;                // +0xE4
    u8 m_padE8[0x80];
    FlagTreeNode* m_pNext;       // +0x168
    u8 m_pad170[0x30];
    FlagTreeNode* m_pFirstChild; // +0x1A0
    u8 m_pad1A8[0x738];
    u8 m_bFlag8E0;               // +0x8E0
};

struct FlagTreeEntry
{
    u8 m_pad00[0x20];
    FlagTreeNode* m_pNode; // +0x20
};

struct FlagTreeList
{
    u8 m_pad00[0x10];
    FlagTreeEntry* m_pEntries; // +0x10
    u8 m_pad18[0x10];
    s32 m_nCount;              // +0x28
};

static DECOMP_NOINLINE void FlagTree_SetBits_140736880(FlagTreeNode* node, u32 bits)
{
    node->m_fFlags |= bits;
    for (FlagTreeNode* child = node->m_pFirstChild; child; child = child->m_pNext)
        FlagTree_SetBits_140736880(child, bits);
}
}

// @decomp va=0x140904850 symbol=SetActiveTreeFlags_140904850 status=cleaned name=SetActiveTreeFlags subsys=client_entities
extern "C" DECOMP_NOINLINE void SetActiveTreeFlags_140904850(FlagTreeList* list)
{
    for (int i = list->m_nCount - 1; i >= 0; --i)
    {
        FlagTreeNode* node = list->m_pEntries[i].m_pNode;
        if (node->m_bFlag8E0)
        {
            node->m_fFlags |= 2u;
            for (auto* child = node->m_pFirstChild; child; child = child->m_pNext)
                FlagTree_SetBits_140736880(child, 2);
        }
    }
}

namespace
{
extern "C" void FlagTree_ClearBits_1407368D0(FlagTreeNode*, u32);
extern "C" void SetParticlePaused_140B19220(FlagTreeNode*, bool);
extern "C" void Client_PropagateEntityFlag(FlagTreeNode*, bool);
}

// @decomp va=0x140736920 symbol=ApplyParticleFlag_140736920 status=cleaned name=ApplyParticleFlag subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyParticleFlag_140736920(FlagTreeNode* node, u32 flag, bool state, u32 bits)
{
    byte& flags = reinterpret_cast<byte*>(node)[0x7a0];
    switch (flag)
    {
    case 1:
        Client_PropagateEntityFlag(node, state);
        break;
    case 2:
        flags &= ~4u;
        flags |= byte(state << 2);
        break;
    case 4:
        if (state)
            flags |= 0x20;
        break;
    case 8:
        SetParticlePaused_140B19220(node, state);
        break;
    case 0x100:
        node->m_bFlag8E0 = state;
        break;
    case 0x200:
        node->m_fFlags |= bits;
        for (auto* child = node->m_pFirstChild; child; child = child->m_pNext)
            FlagTree_SetBits_140736880(child, bits);
        break;
    case 0x400:
        FlagTree_ClearBits_1407368D0(node, bits);
        break;
    case 0x800:
        flags &= ~3u;
        flags |= byte(bits & 1);
        flags |= byte(((bits >> 1) & 1) << 1);
        break;
    }
}
