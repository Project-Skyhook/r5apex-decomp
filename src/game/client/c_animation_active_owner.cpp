// @decomp-flags /fp:precise
#include "game/client/entity_handle_lookup.h"

extern "C" u8* g_GlobalVars_14171F448;         // 0x14171f448

// @decomp va=0x1407dca10 symbol=Anim_GetOwnerIfActive status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void* Anim_GetOwnerIfActive(u8* ent)
{
    using IsActive = bool (*)(u8*);
    if (ent[0x4e0])
        goto none;
    if ((*reinterpret_cast<IsActive**>(ent))[0x620 / 8](ent) && ent[0x2490])
    {
        float t = *reinterpret_cast<float*>(ent + 0x2008);
        if (t >= 0.0f)
        {
            const auto* globals = g_GlobalVars_14171F448;
            _ReadBarrier();
            const float end = t + *reinterpret_cast<float*>(ent + 0x24d0);
            const float now = *reinterpret_cast<const float*>(globals + 0x10);
            if (now >= end) goto none;
        }
    }
    {
        const u32 handle = *reinterpret_cast<u32*>(ent + 0x43c);
        if (handle != 0xffffffffu)
        {
            const u16 idx = static_cast<u16>(handle);
            const u32 serial = handle >> 16;
            auto* slots = ClientHandles::g_ClientEntList_141F33F58;
            if (slots[idx].serial == serial)
            {
                void* value = slots[idx].entity;
                if (value) return value;
            }
        }
    }
none:
    return nullptr;
}
