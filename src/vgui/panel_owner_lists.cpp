#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ListOwner
{
    u8 pad00[0xB8];
    struct ListNode* m_pHeadA; // +0xB8
    struct ListNode* m_pHeadB; // +0xC0
    s32 m_nCountA;             // +0xC8
};
struct ListNode
{
    u8 pad00[0x28];
    ListOwner* m_pOwner;       // +0x28
    u8 pad30[0x78];
    ListNode* m_pPrev;         // +0xA8
    ListNode* m_pNext;         // +0xB0
    u8 padB8[0x14];
    u8 m_bInA;                 // +0xCC
    u8 m_bInB;                 // +0xCD
};

template<bool listA>
static FORCEINLINE void Unlink(ListNode* self)
{
    ListNode* prev = self->m_pPrev;
    ListOwner* ownerInput = self->m_pOwner;
    u64 ownerBits;
    _addcarry_u64(0, reinterpret_cast<u64>(ownerInput), 0, &ownerBits);
    ListOwner* owner = reinterpret_cast<ListOwner*>(ownerBits);
    ListNode* next = self->m_pNext;
    if (prev)
        prev->m_pNext = next;
    else if (listA)
        owner->m_pHeadA = next;
    else
        owner->m_pHeadB = next;
    if (self->m_pNext)
        self->m_pNext->m_pPrev = self->m_pPrev;
    self->m_pPrev = nullptr;
    self->m_pNext = nullptr;
}
}

// @decomp va=0x14052c230 symbol=UnlinkFromListA_14052C230 status=cleaned name=UnlinkFromListA subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UnlinkFromListA_14052C230(ListNode* self)
{
    Unlink<true>(self);
    --self->m_pOwner->m_nCountA;
    self->m_bInA = 0;
}

// @decomp va=0x14052c2a0 symbol=UnlinkFromListB_14052C2A0 status=cleaned name=UnlinkFromListB subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UnlinkFromListB_14052C2A0(ListNode* self)
{
    Unlink<false>(self);
    self->m_bInB = 0;
}
