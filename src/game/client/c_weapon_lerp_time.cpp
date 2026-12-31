// @decomp-flags /fp:precise
#include "game/client/entity_handle_lookup.h"

namespace
{
struct ClientWep
{
    byte pad0[0x1300];
    u32 m_hOwner;
    byte pad1[0x1888 - 0x1304];
    float m_f1888, m_f188c;
    byte pad2[8];
    bool m_b1898;
    byte pad3[3];
    float m_f189c;
};
extern "C"
{
    float Sub_140865D90(void*);
    bool Sub_140A59370(void*);
    float Sub_140A593E0(void*);
}
}

// @decomp va=0x140a58fb0 size=211 symbol=ClientWep_GetLerpTime_140A58FB0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ClientWep_GetLerpTime_140A58FB0(ClientWep* __restrict self)
{
    float rate;
    u32 h = self->m_hOwner;
    u32 copiedSlot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(h));
    if (h != 0xFFFFFFFFu)
    {
        u16 idx = u16(h);
        const ClientHandles::Entry* p = &ClientHandles::g_ClientEntList_141F33F58[idx];
        if (p->serial == (copiedSlot >> 16) && p->entity)
        {
            void* owner = p->entity;
            void* player = reinterpret_cast<void*(*)(void*)>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner);
            if (player)
            {
                if (self->m_b1898)
                {
                    float t = Sub_140865D90(player);
                    rate = self->m_f1888 + (self->m_f188c - self->m_f1888) * t;
                    goto calculateTime;
                }
                if (Sub_140A59370(self))
                {
                    float t = Sub_140A593E0(self);
                    rate = self->m_f1888 + (self->m_f188c - self->m_f1888) * t;
                    goto calculateTime;
                }
            }
        }
    }
    rate = self->m_f1888;
calculateTime:
    float inv = 0.0f;
    if (rate != 0.0f)
        inv = 1.0f / rate;
    return inv + self->m_f189c;
}
