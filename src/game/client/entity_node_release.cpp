#include "tier0/pointer_bits.h"

namespace
{
struct EntStatePair
{
    u8 m_pad00[0x18];
    u8* m_pFirst;  // +0x18
    u8 m_pad20[0x08];
    u8* m_pSecond; // +0x28
};

struct EntOwner
{
    u8 m_pad00[0x4428];
    void* m_pList; // +0x4428
    u8 m_pad4430[0x08];
    s32 m_nCount;  // +0x4438
};

struct EntNode
{
    u8 m_pad00[0x58];
    EntStatePair* m_pState; // +0x58
    EntOwner* m_pOwner;     // +0x60
};

extern "C" void EntList_Remove_141055B50(void* list, EntNode* node);
extern "C" void EntState_Release_1407918B0(void* state);
}

// @decomp va=0x1407a8160 symbol=EntNode_ReleaseAndRemove_1407A8160 status=cleaned name=sub_1407a8160 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 EntNode_ReleaseAndRemove_1407A8160(EntNode* self)
{
    EntState_Release_1407918B0(PointerOps::ThroughCarry(self->m_pState)->m_pFirst + 0x40);
    EntOwner* owner = self->m_pOwner;
    if (!owner->m_nCount)
        return 0;
    EntList_Remove_141055B50(owner->m_pList, self);
    return -1;
}
