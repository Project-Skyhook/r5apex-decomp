// @decomp-flags /fp:fast
// Propagate dirty nodes before allocating the scratch lists.
#include "tier0/platform.h"
#include <malloc.h>
#include <intrin.h>

namespace
{
struct ParentNode
{
    uint8_t pad_0000[0x14];
    int32_t m_nItems;
    uint8_t pad_0018[0x20];
    struct ListNode* m_pDirtyHead; // 0x38
    int32_t m_nDirtyCount;         // 0x40
    int32_t m_nSecondaryCount;
    int32_t m_nUpdateDepth;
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

// Keep the recursive traversal local so the caller can retain its list iterators.
static DECOMP_NOINLINE void DirtyNodePropagate_140AA6540(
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
            DirtyNodePropagate_140AA6540(child);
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


struct Work
{
    ParentNode* root;
};
struct Scratch;
extern "C" Scratch g_Scratch_1693F3570;
extern "C" void** g_Dirty_1693F3580;
extern "C" void** g_Items_1693F3588;
extern "C" void** g_Secondary_1693F3590;
extern "C" int* g_Sorted_1693F3598;
extern "C" int* g_Flags_1693F35A0;
extern "C" int* g_Queue_1693F35A8;
extern "C" int g_Result_1693EF4B8;
extern "C" int PrepareScratch_140A857B0(ParentNode*, Scratch*);
extern "C" void ProcessScratch_140A85DE0(Work*);
}

// @decomp va=0x140a85c00 symbol=ProcessDirtyScratch_140A85C00 status=cleaned name=ProcessDirtyScratch subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProcessDirtyScratch_140A85C00(Work* self)
{
    ++self->root->m_nUpdateDepth;
    for (auto* node = self->root->m_pDirtyHead; node; node = node->m_pPrevDirty)
    {
        for (auto* link = node->m_pChildren; link; link = link->m_pNext)
        {
            auto* child = link->m_pChild;
            if (child && (child->m_flags & 4) && !(_mm_cvtsi128_si32(_mm_cvtsi32_si128(child->m_flags)) & 0x20))
                DirtyNodePropagate_140AA6540(child);
        }
    }
    --self->root->m_nUpdateDepth;
    ++self->root->m_nUpdateDepth;
    unsigned bytes0;
    _addcarry_u32(0, (self->root->m_nDirtyCount * 8 + 15) & ~15u, 0, &bytes0);
    auto** dirty = static_cast<void**>(_alloca(static_cast<int>(bytes0)));
    g_Items_1693F3588 = nullptr;
    g_Dirty_1693F3580 = dirty;
    if (self->root->m_nItems > 0)
    {
        unsigned bytes1;
        _addcarry_u32(0, (self->root->m_nItems * 8 + 15) & ~15u, 0, &bytes1);
        u64 count1;
        _addcarry_u64(0, 0, static_cast<int>(bytes1), &count1);
        g_Items_1693F3588 = static_cast<void**>(_alloca(count1));
    }
    g_Secondary_1693F3590 = nullptr;
    if (self->root->m_nSecondaryCount > 0)
    {
        unsigned bytes2;
        _addcarry_u32(0, (self->root->m_nSecondaryCount * 8 + 15) & ~15u, 0, &bytes2);
        u64 count2;
        _addcarry_u64(0, 0, static_cast<int>(bytes2), &count2);
        g_Secondary_1693F3590 = static_cast<void**>(_alloca(count2));
    }
    const size_t bytes = static_cast<size_t>(self->root->m_nDirtyCount * 4 + 15) & ~size_t(15);
    g_Sorted_1693F3598 = static_cast<int*>(_alloca(bytes));
    g_Flags_1693F35A0 = static_cast<int*>(_alloca(bytes));
    g_Queue_1693F35A8 = static_cast<int*>(_alloca(bytes));
    g_Result_1693EF4B8 = PrepareScratch_140A857B0(self->root, &g_Scratch_1693F3570);
    ProcessScratch_140A85DE0(self);
}
