#include <intrin.h>
#include <cstring>
#include "tier0/platform.h"

namespace {
struct HudMenu
{
    u8 m_pad00[0x2E8];
    s32 m_nFieldE8;  // +0x2E8
    u8 m_pad2EC[0x04];
    void* m_pFieldF0;// +0x2F0
    bool m_bFlagF8;    // +0x2F8
    u8 m_pad2F9[0x03];
    s32 m_nFieldFC;  // +0x2FC
    u8 m_pad300[0x04];
    s32 m_nField04;  // +0x304
    u8 m_pad308[0x04];
    bool m_bFlag0C;    // +0x30C
};

extern "C" void HudMenu_HookCmd_1408ACA20(HudMenu*, const char*, void*);
extern "C" void HudMenu_OnShow_140724060(void* message);
extern "C" u8 g_bMenuShown_14D46CBE0;

}

// @decomp va=0x1407247d0 symbol=CHudMenu_vfunc2_1407247D0 status=cleaned name=CHudMenu::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHudMenu_vfunc2_1407247D0(HudMenu* self)
{
    HudMenu_HookCmd_1408ACA20(self, "ShowMenu", reinterpret_cast<void*>(HudMenu_OnShow_140724060));
    self->m_bFlag0C = 0;
    self->m_bFlagF8 = 0;
    self->m_nFieldFC = 0;
    _WriteBarrier();
    self->m_nFieldE8 = 0;
    self->m_pFieldF0 = nullptr;
    g_bMenuShown_14D46CBE0 = 0;
    self->m_nField04 = 0;
}
