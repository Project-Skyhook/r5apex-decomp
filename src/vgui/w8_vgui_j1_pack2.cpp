#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI slider, rich text, button state, and surface helper methods
// ---------------------------------------------------------------------------

namespace W8VguiJ1B
{

struct ISurface
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0;
    virtual void DrawSetColorInt(u32 color) = 0;             // +0x68
    virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // +0x80
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void DrawSetTexture(int id) = 0;                 // +0x158
    virtual void vf160() = 0;
    virtual void DrawTexturedRect(int x0, int y0, int x1, int y1) = 0; // +0x168
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0;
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
    virtual void SetTopLevelFocus(void* vp, bool b) = 0;     // +0x380
};

struct IInput
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0;
    virtual bool IsInternal() = 0;                           // +0x50
    virtual void vf058() = 0; virtual void vf060() = 0; virtual void vf068() = 0;
    virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void UpdateCursor(void* vp) = 0;                 // +0xa0
};

struct IBorder
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void Paint(int x0, int y0, int x1, int y1) = 0;  // +0x10
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                           // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void MoveToFront() = 0;                          // +0x028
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
    virtual void vf120() = 0;
    virtual void SetKeyBoardInputEnabled(int b) = 0;         // +0x128
    virtual void vf130() = 0;
    virtual bool IsVisible() = 0;                            // +0x138
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0;
    virtual void PostActionSignal(void* msg) = 0;            // +0x1c0
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual bool IsSelected() = 0;                           // +0x1f8
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void Repaint(int a, int b) = 0;                  // +0x240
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
    virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0;
    virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0;
    virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0;
    virtual void GetTrackRect(int& x, int& y, int& w, int& h) = 0; // +0x828
    virtual void GetRangeVal(int val, float& outPos) = 0;    // +0x830
    virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual bool IsClickable() = 0;                          // +0x8b0
    virtual void vf8b8() = 0; virtual void vf8c0() = 0;
    virtual void SetArmed(bool b) = 0;                       // +0x8c8
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0;
    virtual void vf8e8() = 0; virtual void vf8f0() = 0; virtual void vf8f8() = 0;
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0;
    virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0;
    virtual int GetCursorIndex(int x) = 0;                   // +0x948
    virtual void vf950() = 0;
    virtual void OnScrollReset() = 0;                        // +0x958
    virtual void vf960() = 0; virtual void vf968() = 0; virtual void vf970() = 0;
    virtual void vf978() = 0; virtual void vf980() = 0; virtual void vf988() = 0;
    virtual void vf990() = 0; virtual void vf998() = 0; virtual void vf9a0() = 0;
    virtual void SetHighlight(int idx, bool b) = 0;          // +0x9a8
};

struct SliderObj : PanelBase
{
    u8       pad_008[0x274];
    int      m_nNobStart;   // +0x27c
    int      m_nNobEnd;     // +0x280
    u8       pad_284[0x010];
    int      m_nRange[2];   // +0x294
    int      m_nRangeAlt[2];// +0x29c
    int      m_nValue;      // +0x2a4
    u8       pad_2a8[0x010];
    IBorder* m_pBorder;     // +0x2b8
    float    m_flNobSize;   // +0x2c0
    u8       pad_2c4[0x018];
    u32      m_bgColor;     // +0x2dc
    u8       pad_2e0[0x010];
    u8       m_flags;       // +0x2f0
};

struct PanelFlagObj : PanelBase
{
    u8  pad_008[0x090];
    u32 m_b1 : 1;
    u32 m_bPad : 5;
    u32 m_b40 : 1;
    u32 m_bRest : 25; // +0x098
};

struct ClickEntry
{
    int m_nStart; // +0x00
    int m_nEnd;   // +0x04
    u8  pad_08[0x14];
};

struct RichTextObj : PanelBase
{
    u8          pad_008[0x0d8];
    u32         m_fgColor;      // +0x0e0
    u8          pad_0e4[0x19c];
    PanelBase*  m_pScrollBar;   // +0x280
    u8          pad_288[0x048];
    ClickEntry* m_pClickEntries;// +0x2d0
    u8          pad_2d8[0x020];
    u8          m_bDirty;       // +0x2f8
    u8          pad_2f9[0x013];
    int         m_nSelLen;      // +0x30c
    u8          pad_310[0x040];
    u8          m_bFlag350;     // +0x350
    u8          pad_351[0x027];
    int         m_nCursorPos;   // +0x378
    u8          pad_37c[0x024];
    u8          m_bFlag3a0;     // +0x3a0
    u8          pad_3a1[0x00b];
    int         m_nSelStart;    // +0x3ac
    int         m_nSelEnd;      // +0x3b0
    u8          m_bFlag3b4;     // +0x3b4
    u8          pad_3b5[0x003];
    int         m_nClickIdx;    // +0x3b8
};

struct CheckBtnObj : PanelBase
{
    u8 pad_008[0x46c];
    u8 m_bSendAction; // +0x474
};

struct IKeyValuesSys
{
    void** vtbl;
    void* AllocKeyValuesMemory(int size)
    {
        return reinterpret_cast<void*(*)(void*, int)>(vtbl[0x08 / 8])(this, size);
    }
};

struct ImageIconObj : PanelBase
{
    u8  pad_008[0x20c];
    int m_nTextureId; // +0x214
};

} // namespace W8VguiJ1B

using namespace W8VguiJ1B;

extern "C"
{
    extern ISurface* g_pSurface_w8j1b;
    extern IInput* g_pInput_w8j1b;
    extern IKeyValuesSys g_KeyValuesSys_w8j1b;

    void w8j1b_panel_paint_bg(PanelBase* self);
    int w8j1b_find_click_entry(RichTextObj* self, int x);
    void w8j1b_panel_repaint_bg(PanelBase* self);
    void* w8j1b_kv_init_int(void* mem, const char* name, const char* key, int val);
    void w8j1b_check_set_selected(CheckBtnObj* self, bool b);
}

// @decomp va=0x1404ed950 symbol=W8_Slider_PaintBg status=cleaned name=vgui::Slider::PaintBackground subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Slider_PaintBg(SliderObj* self)
{
    w8j1b_panel_paint_bg(self);
    int x, y, w, h;
    self->GetTrackRect(x, y, w, h);
    g_pSurface_w8j1b->DrawSetColorInt(self->m_bgColor);
    g_pSurface_w8j1b->DrawFilledRect(x, y, x + w, y + h);
    if (self->m_pBorder)
        self->m_pBorder->Paint(x, y, x + w, y + h);
}

// @decomp va=0x140498500 symbol=W8_Button_ClearArmed status=cleaned name=vgui::Button::ClearArmed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Button_ClearArmed(PanelBase* self)
{
    self->SetArmed(false);
    self->Repaint(0, 0);
    self->MoveToFront();
    if (self->IsSelected())
    {
        self->SetHighlight(1, true);
        self->SetHighlight(3, false);
        self->SetHighlight(2, false);
    }
    else
    {
        self->SetHighlight(1, false);
        self->SetHighlight(3, false);
        self->SetHighlight(2, true);
    }
}

// @decomp va=0x1404daf90 symbol=W8_RichText_InvalidateText status=cleaned name=vgui::RichTextCommon::InvalidateText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_RichText_InvalidateText(RichTextObj* self)
{
    self->Repaint(0, 0);
    self->m_bDirty = 1;
    self->OnScrollReset();
    self->Repaint(0, 0);
    if (self->m_pScrollBar->IsVisible())
    {
        PanelBase* pSB = self->m_pScrollBar;
        w8j1b_panel_repaint_bg(pSB);
        ISurface* pS = g_pSurface_w8j1b;
        pS->SetTopLevelFocus(pSB->GetVPanel(), true);
    }
}

// @decomp va=0x1404d01f0 symbol=W8_ImageIcon_Paint status=cleaned name=vgui::ImageIcon::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_ImageIcon_Paint(ImageIconObj* self, int x, int y, int w, int h, u32 color, float alphaScale)
{
    if (self->m_nTextureId == -1)
        return;
    u8* pColor = reinterpret_cast<u8*>(&color);
    pColor[3] = static_cast<u8>(static_cast<float>(pColor[3]) * alphaScale);
    g_pSurface_w8j1b->DrawSetColorInt(color);
    g_pSurface_w8j1b->DrawSetTexture(self->m_nTextureId);
    g_pSurface_w8j1b->DrawTexturedRect(x, y, x + w, y + h);
}
