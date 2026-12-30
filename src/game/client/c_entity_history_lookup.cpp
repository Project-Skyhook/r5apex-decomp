#include <intrin.h>
#include "tier0/platform.h"

namespace EntityHistory
{
struct RingEntry
{
    u8 m_bValid; // +0x00
    u8 m_pad01[0x03];
    s32 m_nTick; // +0x04
    u8 m_pad08[0x08];
};

struct RingBuf
{
    RingEntry m_entries[0x2EE]; // +0x0000
    u8 m_bEnabled;              // +0x2EE0
    u8 m_pad2EE1[0x0F];
    s32 m_nHead;                // +0x2EF0
    s32 m_nCount;               // +0x2EF4
};

struct RingOwner
{
    u8 m_pad00[0x8A8];
    RingBuf* m_pBuf; // +0x8A8
};

}

// @decomp va=0x140622160 symbol=RingBuf_FindTick_140622160 status=cleaned name=FindTick subsys=client_entities
extern "C" DECOMP_NOINLINE EntityHistory::RingEntry* RingBuf_FindTick_140622160(EntityHistory::RingOwner* owner, s32 tick)
{
    EntityHistory::RingBuf* buf = owner->m_pBuf;
    if (!buf->m_bEnabled)
        return nullptr;
    s32 count = buf->m_nCount;
    s32 head = buf->m_nHead;
    for (s32 i = 0; i < count; ++i)
    {
        s32 idx = static_cast<u32>(i + head) % 0x2EEu;
        EntityHistory::RingEntry* entry = &buf->m_entries[idx];
        if (buf->m_entries[idx].m_nTick == tick)
            return entry;
        if (entry->m_nTick > tick)
            break;
    }
    return nullptr;
}
