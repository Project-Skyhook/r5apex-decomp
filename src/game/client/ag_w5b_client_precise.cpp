// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /GA
// @decomp-remove-flag /GT
// Source Engine client entities: precise floating-point panel reset helper.
#include "tier0/platform.h"

namespace AgW5bClientPrecise
{
struct IVTableObj
{
    void** vtbl;
};

struct GlobalVars
{
    u8  m_pad00[0x10];
    s32 m_nTick; // +0x10
};

struct ConVarRef
{
    u8    m_pad00[0x68];
    float m_flValue; // +0x68
};

struct PanelSubContainer
{
    u8          m_pad00[0x288];
    IVTableObj* m_pSub; // +0x288
};

struct Panel6f4
{
    void**             vtbl;
    u8                 m_pad08[0x2F0 - 0x08];
    s32                m_nState2F0; // +0x2F0
    u8                 m_pad2F4[0x320 - 0x2F4];
    PanelSubContainer* m_pSub320;   // +0x320
    IVTableObj*        m_pSub328;   // +0x328
};
} // namespace AgW5bClientPrecise

using namespace AgW5bClientPrecise;

extern "C"
{
    extern GlobalVars* g_pGlobalVars_14171f448;
    extern ConVarRef*  g_pConVar22c_1422c8558;
    extern float       g_flPanelTime_14d415108;
}

// @decomp va=0x1406f4250 symbol=Panel6f4_Reset_1406F4250 status=cleaned name=sub_1406f4250 subsys=client_entities
extern "C" DECOMP_NOINLINE void Panel6f4_Reset_1406F4250(Panel6f4* self)
{
    if (self->m_nState2F0 == 2)
        return;
    reinterpret_cast<void (*)(Panel6f4*, s32)>(self->vtbl[0x478 / 8])(self, 0);
    reinterpret_cast<void (*)(Panel6f4*, s32)>(self->vtbl[0x470 / 8])(self, 0);
    reinterpret_cast<void (*)(IVTableObj*, s32)>(self->m_pSub328->vtbl[0x850 / 8])(self->m_pSub328, 0);
    reinterpret_cast<void (*)(IVTableObj*, s32, bool, float)>(self->m_pSub328->vtbl[0x878 / 8])(
        self->m_pSub328, 0, true, g_pConVar22c_1422c8558->m_flValue);
    reinterpret_cast<void (*)(IVTableObj*)>(self->m_pSub328->vtbl[0x7F8 / 8])(self->m_pSub328);
    reinterpret_cast<void (*)(IVTableObj*)>(self->m_pSub328->vtbl[0x830 / 8])(self->m_pSub328);
    reinterpret_cast<void (*)(IVTableObj*, const char*)>(self->m_pSub320->m_pSub->vtbl[0x780 / 8])(
        self->m_pSub320->m_pSub, "");
    float cur = g_flPanelTime_14d415108;
    GlobalVars* gv = g_pGlobalVars_14171f448;
    self->m_nState2F0 = 0;
    float tick = *reinterpret_cast<float*>(&gv->m_nTick);
    g_flPanelTime_14d415108 = (cur >= tick) ? cur : tick;
}
