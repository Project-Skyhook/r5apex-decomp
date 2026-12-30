#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template <typename T>
struct UtlLLSlot
{
    T* m_Element;   // +0x00
    s32 m_Previous; // +0x08
    s32 m_Next;     // +0x0C
};

template <typename T>
struct UtlLL
{
    UtlLLSlot<T>* m_pMemory; // +0x00
    s32 m_nAllocationCount;  // +0x08
    u8 pad0c[0x20];
    s32 m_MaxElement;        // +0x2C

    bool IsInMemory(s32 elem) const
    {
        return (m_pMemory[elem].m_Previous != elem) || (m_pMemory[elem].m_Next == elem);
    }
    bool IsValidIndex(s32 elem) const
    {
        return ((u32)elem < (u32)m_nAllocationCount) && (elem <= m_MaxElement) && IsInMemory(elem);
    }
    T* Element(s32 elem) const
    {
        return m_pMemory[elem].m_Element;
    }
};

struct TreeItemNode
{
    u8 pad00[0xE0];
    s32 m_nFgColor;   // +0xE0
    s32 m_nBgColor;   // +0xE4
    u8 padE8[0x1D8];
    u8* m_pSub;       // +0x2C0
};

struct VGuiTree
{
    u8 pad00[0x280];
    UtlLL<TreeItemNode> m_Items; // +0x280
};

struct TreeNodeRef
{
    u8 pad00[0x280];
    s32 m_nItemID;    // +0x280
    u8 pad284[0x5C];
    VGuiTree* m_pTree;// +0x2E0
};

}

// @decomp va=0x1405058a0 symbol=TreeNodeRef_GetItem_1405058A0 status=cleaned name=TreeNodeRef_GetItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE TreeItemNode* TreeNodeRef_GetItem_1405058A0(TreeNodeRef* self)
{
    VGuiTree* tree = self->m_pTree;
    s32 itemIDInput = self->m_nItemID;
    unsigned itemIDBits;
    _addcarry_u32(0, static_cast<unsigned>(itemIDInput), 0, &itemIDBits);
    s32 itemID = static_cast<s32>(itemIDBits);
    if (tree->m_Items.IsValidIndex(itemID))
        return tree->m_Items.Element(itemID);
    return nullptr;
}
