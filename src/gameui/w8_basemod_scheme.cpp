#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// BaseModUI SliderControl scheme settings and hybrid button state helpers
// ---------------------------------------------------------------------------

namespace BaseModUI_Scheme
{

struct Color32
{
    u8 _color[4];
    Color32() {}
    Color32& operator=(const Color32& o)
    {
        *reinterpret_cast<u32*>(_color) = *reinterpret_cast<const u32*>(o._color);
        return *this;
    }
};

struct IBorder;

struct IScheme
{
    virtual void vf000() = 0;
    virtual const char* GetResourceString(const char* name) = 0;         // +0x08
    virtual IBorder* GetBorder(const char* name) = 0;                    // +0x10
    virtual u32 GetFont(const char* name, bool prop) = 0;                // +0x18
    virtual void vf020() = 0;
    virtual Color32 GetColor(const char* name, Color32 defColor) = 0;    // +0x28
};

struct ISchemeManager
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual int GetProportionalScaledValue(int normalizedValue) = 0;     // +0x58
};

struct IVGuiPanel
{
    void** vtbl;
    void SetCursorPriority(void* vp, int prio)
    {
        reinterpret_cast<void(*)(void*, void*, int)>(vtbl[0x1c8 / 8])(this, vp, prio);
    }
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                                       // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0; virtual void vf020() = 0;
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual bool IsEnabled() = 0;                                        // +0x1f8
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32 c) = 0;                              // +0x210
    virtual void SetFgColor(Color32 c) = 0;                              // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void SetBorder(IBorder* b) = 0;                              // +0x250
    void SetChildState(int idx, bool b)
    {
        reinterpret_cast<void(*)(void*, int, bool)>((*reinterpret_cast<void***>(this))[0x9a8 / 8])(this, idx, b);
    }
};

struct BaseModSliderControl : PanelBase
{
    u8         pad_008[0x2e0];
    PanelBase* m_pProgressBar;   // +0x2e8
    PanelBase* m_pMarkPanel;     // +0x2f0
    Color32    m_markColor;      // +0x2f8
    Color32    m_markFocusColor; // +0x2fc
    Color32    m_fgColor;        // +0x300
    Color32    m_fgFocusColor;   // +0x304
    Color32    m_bgColor;        // +0x308
    Color32    m_bgFocusColor;   // +0x30c
    u8         pad_310[0x054];
    int        m_nInsetX;        // +0x364
};

struct BaseModHybridButton : PanelBase
{
    u8 pad_008[0x480];
    u8 m_bPressed; // +0x488
};

} // namespace BaseModUI_Scheme

using namespace BaseModUI_Scheme;

extern "C"
{
    extern ISchemeManager* g_pSchemeManager_bm;
    extern IVGuiPanel* g_pVGuiPanel_bm;

    void Panel_ApplySchemeSettings_bm(PanelBase* self, IScheme* pScheme);
    int ParseInt_bm(const char* s);
}

// Updates child visual states (enabled/disabled/pressed) on BaseModHybridButton.
// @decomp va=0x140949070 symbol=BaseModHybridButton_UpdateState status=cleaned name=BaseModHybridButton::UpdateState subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BaseModHybridButton_UpdateState(BaseModHybridButton* self)
{
    self->m_bPressed = 0;
    if (self->IsEnabled())
    {
        self->SetChildState(1, true);
        self->SetChildState(3, false);
        self->SetChildState(2, false);
    }
    else
    {
        self->SetChildState(1, false);
        self->SetChildState(3, false);
        self->SetChildState(2, true);
    }
}
