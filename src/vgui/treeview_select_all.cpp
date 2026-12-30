#include "vgui/panel_action_messages.h"
#include "vgui/panel_dispatch.h"

namespace
{
struct TreeSelectionMessage : KeyValues
{
    FORCEINLINE explicit TreeSelectionMessage(s32 itemIndex) : KeyValues("TreeViewItemSelected")
    {
        if (auto* key = KeyValues_FindKey_1404744E0(this, "itemIndex", true))
        {
            memcpy(&key->m_pPeer, &itemIndex, sizeof(itemIndex));
            *reinterpret_cast<u8*>(&key->info) = 2;
        }
    }
};

struct TreeLinkNode
{
    void* m_pItem; // +0x00
    u8    pad_08[0x04];
    s32   m_nNext; // +0x0C
}; // size 0x10

struct TreeObj : public VirtualObj
{
    u8            pad_008[0x278];
    TreeLinkNode* m_pNodes;   // +0x280
    u8            pad_288[0x10];
    s32           m_nHead;    // +0x298
    u8            pad_29C[0x54];
    UtlVecPtr     m_Selected; // +0x2F0
};

static FORCEINLINE s32 SelectedIndex(TreeObj* tree)
{
    auto** methods = PanelDispatch::Receiver(tree)->vtbl;
    return reinterpret_cast<s32 (*)(TreeObj*)>(methods[0x780 / 8])(tree);
}
}

// @decomp va=0x14050a2e0 symbol=CVGuiTree_vfunc_254 status=cleaned name=CVGuiTree::vfunc_254 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGuiTree_vfunc_254(TreeObj* self)
{
    self->m_Selected.m_Size = 0;
    _ReadBarrier();
    for (s32 i = self->m_nHead; i != -1; )
    {
        auto* slot = &self->m_pNodes[i];
        s32 idx = self->m_Selected.m_Size;
        UtlVecPtr_AddToTail_14029F440(&self->m_Selected);
        self->m_Selected.m_pMemory[idx] = reinterpret_cast<u64>(slot->m_pItem);
        i = self->m_pNodes[i].m_nNext;
    }

    auto* message = new TreeSelectionMessage(SelectedIndex(self));
    reinterpret_cast<void (*)(TreeObj*, KeyValues*)>(self->vtbl[0x1c0 / 8])(self, message);
    reinterpret_cast<void (*)(TreeObj*, bool, bool)>(self->vtbl[0x240 / 8])(self, false, false);
}
