#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
struct MessageSlot
{
    void* pNext;
    u64 pad08;
    u64 pad10;
    void* pBuf;
    u64 pad20;
    u64 pad28;
};
static_assert(sizeof(MessageSlot) == 0x30, "Slot size");

struct MessagePanel
{
    void** vtbl;
    u8 pad08[0x278];
    MessageSlot m_slots[0x400];
    void* m_pTailC280;
    MessageSlot* m_pFreeC288;
};

}

// @decomp va=0x14074e360 size=199 status=cleaned subsys=client_entities symbol=ResetSlots_74e360
extern "C" DECOMP_NOINLINE void ResetSlots_74e360(MessagePanel* self)
{
    self->m_pTailC280 = nullptr;
    for (s32 i = 0; i < 0x3FF; ++i)
    {
        void* buf = self->m_slots[i].pBuf;
        if (buf)
        {
            MemAlloc_Get()->FreeImpl(buf);
            self->m_slots[i].pBuf = nullptr;
        }
        self->m_slots[i].pNext = &self->m_slots[i + 1];
    }
    self->m_slots[0x3FF].pNext = nullptr;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &address);
    self = reinterpret_cast<MessagePanel*>(address);

    self->m_pFreeC288 = &self->m_slots[0];
    using Fn = void (__fastcall*)(MessagePanel*, s32);
    reinterpret_cast<Fn>(self->vtbl[0x130 / 8])(self, 0);
}
