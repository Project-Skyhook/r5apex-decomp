// @decomp-flags /fp:fast
// Source Engine: Intrusive dirty-node propagation across linked hierarchy nodes.
#include "tier0/platform.h"

namespace
{
struct ParentNode
{
    uint8_t pad_0000[0x38];
    struct ListNode* m_pDirtyHead; // 0x38
    int32_t m_nDirtyCount;         // 0x40
};

struct ChildLink
{
    uint8_t pad_0000[0x8];
    struct ListNode* m_pChild;     // 0x8
    ChildLink* m_pNext;            // 0x10
};

struct ItemOwner
{
    uint8_t pad_0000[0x2e98];
    struct AttachedItem* m_pListHead; // 0x2e98
};

struct AttachedItem
{
    uint8_t pad_0000[0x20];
    AttachedItem* m_pNext;         // 0x20
    AttachedItem** m_ppPrevNext;   // 0x28
    ItemOwner* m_pOwner;           // 0x30
    uint32_t m_flags;              // 0x38
};

struct ListNode
{
    ParentNode* m_pParent;         // 0x00
    uint8_t pad_0008[0x20];
    ListNode* m_pNextDirty;        // 0x28
    uint8_t pad_0030[0x8];
    ListNode* m_pSubHead;          // 0x38
    uint32_t m_flags;              // 0x40
    uint8_t pad_0044[0x4];
    ChildLink* m_pChildren;        // 0x48
    uint8_t pad_0050[0x70];
    ListNode* m_pPrevDirty;        // 0xc0
    uint8_t pad_00c8[0x8];
    AttachedItem** m_ppItems;      // 0xd0
    uint32_t m_nItems;             // 0xd8
};
} // namespace

// @decomp va=0x140aa6540 symbol=Combat_DirtyNodePropagate_140AA6540 status=cleaned name=Combat_DirtyNodePropagate subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Combat_DirtyNodePropagate_140AA6540(
    ListNode* self)
{
    ListNode* head = self->m_pParent->m_pDirtyHead;
    if (!head)
    {
        self->m_pParent->m_pDirtyHead = self;
        self->m_pPrevDirty = nullptr;
        self->m_pNextDirty = nullptr;
    }
    else
    {
        self->m_pPrevDirty = head;
        head->m_pNextDirty = self;
        self->m_pNextDirty = nullptr;
        self->m_pParent->m_pDirtyHead = self;
    }

    self->m_flags &= ~4u;
    ++self->m_pParent->m_nDirtyCount;
    self->m_pSubHead = nullptr;

    for (ChildLink* link = self->m_pChildren; link != nullptr; link = link->m_pNext)
    {
        ListNode* child = link->m_pChild;
        if (child && (child->m_flags & 4u))
            Combat_DirtyNodePropagate_140AA6540(child);
    }

    for (uint32_t i = 0; i < self->m_nItems; ++i)
    {
        AttachedItem* item = self->m_ppItems[i];
        ItemOwner* owner = item->m_pOwner;
        if (owner && !(item->m_flags & 0x40u))
        {
            if (item->m_pNext)
                item->m_pNext->m_ppPrevNext = item->m_ppPrevNext;
            *item->m_ppPrevNext = item->m_pNext;

            AttachedItem** listHead = &owner->m_pListHead;
            item->m_pNext = *listHead;
            item->m_ppPrevNext = listHead;
            if (*listHead)
                (*listHead)->m_ppPrevNext = &item->m_pNext;
            *listHead = item;
        }
        item->m_flags |= 0x40u;
    }
}
