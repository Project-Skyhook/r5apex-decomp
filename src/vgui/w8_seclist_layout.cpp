#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// vgui::SectionedListPanel::PerformLayout
// ---------------------------------------------------------------------------

namespace W8SecList
{

struct IVGuiPanel
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void SetPos(void* vpanel, int x, int y) = 0;         // +0x10
    virtual void GetPos(void* vpanel, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0;
    virtual void SetSize(void* vpanel, int w, int h) = 0;        // +0x58
    virtual void GetSize(void* vpanel, int& w, int& h) = 0;      // +0x60
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                               // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void MoveToFront() = 0;                              // +0x028
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0;
    virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetVisible(bool bVisible) = 0;                  // +0x130
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void MoveToFrontBar() = 0;                           // +0x208
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void Repaint(int a, int b) = 0;                      // +0x240
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0;
    virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0;
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0;
    virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0;
    virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0;
    virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0;
    virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0;
    virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0;
    virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0;
    virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0;
    virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0;
    virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0;
    virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0;
    virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0;
    virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0;
    virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0;
    virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0;
    virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0;
    virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0;
    virtual void vf770() = 0;
    virtual void SetValue(int val) = 0;                          // +0x778
    virtual void vf780() = 0;
    virtual void SetRange(int minVal, int maxVal) = 0;           // +0x788
    virtual void vf790() = 0;
    virtual void SetRangeWindow(int window) = 0;                 // +0x798

    void GetPosViaVGui(int& x, int& y);
    void SetPosViaVGui(int x, int y);
    void GetSizeViaVGui(int& w, int& h);
    void SetSizeViaVGui(int w, int h);
    void GetPosDiscard() { int x, y; GetPosViaVGui(x, y); }
    int GetWide() { int w, h; GetSizeViaVGui(w, h); return w; }
};

struct SectionedListObj : PanelBase
{
    u8         pad_008[0x350];
    int        m_nContentHeight; // +0x358
    u32        pad_35c;
    PanelBase* m_pScrollBar;     // +0x360
    u8         pad_368[0x009];
    u8         m_bNeedsRebuild;  // +0x371
    u8         m_bVerticalBar;   // +0x372
};

} // namespace W8SecList

using namespace W8SecList;

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_w8sl;
    void w8sl_rebuild(SectionedListObj* self);
    void w8sl_panel_perform_layout(PanelBase* self);
    void w8sl_layout_rows(SectionedListObj* self, int* pOutHeight);
}

inline void PanelBase::GetPosViaVGui(int& x, int& y)
{
    IVGuiPanel* pVGui = g_pVGuiPanel_w8sl;
    pVGui->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetPosViaVGui(int x, int y)
{
    IVGuiPanel* pVGui = g_pVGuiPanel_w8sl;
    pVGui->SetPos(GetVPanel(), x, y);
}

inline void PanelBase::GetSizeViaVGui(int& w, int& h)
{
    IVGuiPanel* pVGui = g_pVGuiPanel_w8sl;
    pVGui->GetSize(GetVPanel(), w, h);
}

inline void PanelBase::SetSizeViaVGui(int w, int h)
{
    IVGuiPanel* pVGui = g_pVGuiPanel_w8sl;
    pVGui->SetSize(GetVPanel(), w, h);
}

// @decomp va=0x1404e8920 symbol=W8_SectionedListPanel_PerformLayout status=cleaned name=vgui::SectionedListPanel::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_SectionedListPanel_PerformLayout(SectionedListObj* self)
{
    if (self->m_bNeedsRebuild)
    {
        w8sl_rebuild(self);
        self->m_bNeedsRebuild = 0;
    }
    w8sl_panel_perform_layout(self);
    w8sl_layout_rows(self, &self->m_nContentHeight);

    int x, y;
    self->GetPosViaVGui(x, y);
    int w, h;
    self->GetSizeViaVGui(w, h);

    if (self->m_nContentHeight > h && self->m_bVerticalBar)
    {
        self->m_pScrollBar->SetVisible(true);
        self->m_pScrollBar->MoveToFrontBar();
        int sw1, sh1;
        self->m_pScrollBar->GetSizeViaVGui(sw1, sh1);
        self->m_pScrollBar->SetPosViaVGui(w - sw1 - 2, 0);
        int sw2, sh2;
        self->m_pScrollBar->GetSizeViaVGui(sw2, sh2);
        self->m_pScrollBar->SetSizeViaVGui(sw2, h - 2);
        self->m_pScrollBar->SetRangeWindow(h);
        self->m_pScrollBar->SetRange(0, self->m_nContentHeight);
        self->m_pScrollBar->Repaint(0, 0);
        self->m_pScrollBar->MoveToFront();
        w8sl_layout_rows(self, &self->m_nContentHeight);
    }
    else
    {
        self->m_pScrollBar->SetValue(0);
        self->m_pScrollBar->SetVisible(false);
    }
}
