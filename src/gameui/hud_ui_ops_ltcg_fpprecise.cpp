// @decomp-ltcg
// @decomp-flags /fp:precise
// HUD element progress bar speed and range setters.

#include <math.h>
#include "tier0/platform.h"

namespace AgS4bHudProgress
{

struct PanelBase
{
    void** vtable;
    void OnThink()
    {
        typedef void (*Fn)(PanelBase*);
        (*(Fn*)((u8*)vtable + 0x28))(this);
    }
    const char* GetName()
    {
        typedef const char* (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    bool IsProgressBar()
    {
        typedef bool (*Fn)(PanelBase*);
        return (*(Fn*)((u8*)vtable + 0x630))(this);
    }
    u8    pad_008[0x2D8];
    float m_flProgTarget; // +0x2E0
    float m_flProgRate;   // +0x2E4
    float m_flProgStart;  // +0x2E8
    float m_flProgEnd;    // +0x2EC
};

struct HudElementWrap
{
    u8         pad_00[0x28];
    PanelBase* m_pPanel; // +0x28
};

struct CGlobalVarsBase
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

extern "C"
{
    extern CGlobalVarsBase* g_pGlobals;
    void Warning_Msg(const char* fmt, ...);
}

// @decomp va=0x14097fa60 symbol=HudElement_ProgressBar_SetSpeed status=cleaned name=HudElement::ProgressBar_SetSpeed subsys=hud_and_rui
extern "C" void HudElement_ProgressBar_SetSpeed(HudElementWrap* self, float target, float rate)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        Warning_Msg("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    PanelBase* panel = self->m_pPanel;
    panel->m_flProgTarget = target;
    panel->m_flProgRate = rate;
    if (rate == 0.0f)
    {
        panel->m_flProgStart = 0.0f;
        panel->m_flProgEnd = 0.0f;
    }
    else
    {
        panel->m_flProgStart = g_pGlobals->curtime;
        panel->m_flProgEnd = g_pGlobals->curtime + 1.0f / static_cast<float>(fabs(static_cast<double>(rate)));
    }
    panel->OnThink();
}

// @decomp va=0x14097fb70 symbol=HudElement_ProgressBar_SetRange status=cleaned name=HudElement::ProgressBar_SetRange subsys=hud_and_rui
extern "C" void HudElement_ProgressBar_SetRange(HudElementWrap* self, float startVal, float endVal, float duration)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        Warning_Msg("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }

    PanelBase* panel = self->m_pPanel;
    if (duration <= 0.0f)
    {
        panel->m_flProgTarget = endVal;
        panel->m_flProgRate = 0.0f;
        panel->m_flProgStart = 0.0f;
        panel->m_flProgEnd = 0.0f;
        panel->OnThink();
    }
    else
    {
        panel->m_flProgTarget = startVal;
        panel->m_flProgRate = (endVal - startVal) / duration;
        float now = g_pGlobals->curtime;
        panel->m_flProgStart = now;
        panel->m_flProgEnd = now + duration;
    }
}

} // namespace AgS4bHudProgress
