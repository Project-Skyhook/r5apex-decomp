// @decomp-flags /fp:precise /Ob2
// Update the shared particle event and dispatch it to the recipient filter.
#include "tier0/platform.h"
#include <intrin.h>

#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity
{
    u8 pad_00[0x08];
    u32 m_hSelf;
};

struct EventState
{
    u8 pad_00[0x18];
    s32 m_nVal18;           // +0x18 (0x14234b6e8)
    union { u32 m_hEntity; struct { u16 index; u16 serial; }; };          // +0x1c (0x14234b6ec)
    s32 m_nVal20;           // +0x20 (0x14234b6f0)
    s32 m_nVal24;           // +0x24 (0x14234b6f4)
    s32 m_nVal28;           // +0x28 (0x14234b6f8)
    s32 m_nVal2C;           // +0x2c (0x14234b6fc)
};

extern "C" u8 g_Event_14234B6D0[];
extern "C" u8 CClientMgr_CheckAndSend(void*, s32, s32, s32);
extern "C" void Dispatch_140D0C790(u8* state, void* filter);

static FORCEINLINE EventState& CurrentEvent()
{
    return *reinterpret_cast<EventState*>(g_Event_14234B6D0);
}

static FORCEINLINE void SetIfChanged(s32& dst, s32 val)
{
    if (dst != val)
        dst = val;
}

}

// @decomp va=0x140b81690 symbol=ParticleState_Update_140B81690 status=cleaned name=ParticleState_Update subsys=particles
extern "C" DECOMP_NOINLINE void ParticleState_Update_140B81690(Entity* self, s32 val1, s32 val2, s32 val3, void* filter)
{
    if (!CClientMgr_CheckAndSend(self, val1, val2, val3))
        return;
    SetIfChanged(CurrentEvent().m_nVal18, val1);
    u32 curHandle = CurrentEvent().m_hEntity;
    void* current;
    if (curHandle != ~0u)
    {
        u64 index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(curHandle & 0xffffu));
        auto* entries = ServerHandles::g_EntInfoList_14241F1A8;
        auto* slot = entries + index;
        _ReadWriteBarrier();
        if (slot->serial == CurrentEvent().serial)
            current = slot->entity;
        else
            current = nullptr;
    }
    else
        current = nullptr;
    if (current != self)
        CurrentEvent().m_hEntity = self ? self->m_hSelf : 0xFFFFFFFFu;
    CurrentEvent().m_nVal2C = 0;
    SetIfChanged(CurrentEvent().m_nVal20, val2);
    SetIfChanged(CurrentEvent().m_nVal24, val3);
    SetIfChanged(CurrentEvent().m_nVal28, 11);
    Dispatch_140D0C790(g_Event_14234B6D0, filter);
}
