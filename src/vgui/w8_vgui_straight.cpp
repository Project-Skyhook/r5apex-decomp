#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Straight-line VGUI FrameButton, RadioImage, and animation color helpers
// ---------------------------------------------------------------------------

namespace W8VguiStraight
{

struct Color32
{
    u8 _color[4];
    Color32() {}
    Color32(u8 r, u8 g, u8 b, u8 a)
    {
        _color[0] = r; _color[1] = g; _color[2] = b; _color[3] = a;
    }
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
    virtual void vf008() = 0;
    virtual IBorder* GetBorder(const char* name) = 0;             // +0x10
    virtual u32 GetFont(const char* name, bool prop) = 0;         // +0x18
};

struct PanelBase
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual Color32 GetSchemeColorDef(const char* name, Color32 def, IScheme* pScheme) = 0; // +0x2e0
    virtual Color32 GetSchemeColor(const char* name, IScheme* pScheme) = 0;                 // +0x2e8
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0;
    virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0;
    virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0;
    virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0;
    virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0;
    virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0;
    virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0;
    virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0;
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0; virtual void vf668() = 0;
    virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0;
    virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0;
    virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0;
    virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0;
    virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0;
    virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0; virtual void vf788() = 0;
    virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0;
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0; virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0;
    virtual void vf910() = 0; virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0; virtual void vf948() = 0;
    virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0;
    virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0; virtual void vf988() = 0;
    virtual void vf990() = 0; virtual void vf998() = 0; virtual void vf9a0() = 0; virtual void vf9a8() = 0;
    virtual void vf9b0() = 0; virtual void vf9b8() = 0; virtual void vf9c0() = 0; virtual void vf9c8() = 0;
    virtual void vf9d0() = 0; virtual void vf9d8() = 0; virtual void vf9e0() = 0; virtual void vf9e8() = 0;
    virtual void vf9f0() = 0; virtual void vf9f8() = 0; virtual void vfa00() = 0;
    virtual void SetDepressed(bool b) = 0;                                                  // +0xa08
};

struct FrameButtonObj : PanelBase
{
    u8       pad_008[0x460];
    IBorder* m_pBorderDef;      // +0x468
    IBorder* m_pBorderDep;      // +0x470
    IBorder* m_pBorderDisabled; // +0x478
    Color32  m_fgColor;         // +0x480
    Color32  m_bgColor;         // +0x484
    Color32  m_disFg;           // +0x488
    Color32  m_disBg;           // +0x48c
    bool     m_bEnabled;        // +0x490
};

struct RadioImageObj
{
    u8         pad_00[0x20];
    PanelBase* m_pParent;   // +0x20
    Color32    m_border1;   // +0x28
    Color32    m_border2;   // +0x2c
    Color32    m_checkCol;  // +0x30
    Color32    m_bgCol;     // +0x34
    u32        m_hFont;     // +0x38
};

struct AnimCmdColor
{
    u16   unk;       // +0x00
    u16   sym;       // +0x02
    float vals[4];   // +0x04..+0x13
    int   interp;    // +0x14
    float interpArg; // +0x18
    float delay;     // +0x1c
    float duration;  // +0x20
    u32   pad_24;
    u32   pad_28;
};

} // namespace W8VguiStraight

using namespace W8VguiStraight;

extern "C"
{
    extern u8 g_AnimSymMap_w8vs[];

    void w8vs_button_apply_scheme(PanelBase* self, IScheme* pScheme);
    u16* w8vs_sym_lookup(void* map, const char** name);
    void w8vs_anim_cancel(void* anim, void* panel, u16 sym, u16 flags);
    void w8vs_anim_submit(void* anim, void* panel, int type, AnimCmdColor* cmd);
}

// @decomp va=0x1404a3260 symbol=W8_FrameButton_ApplyScheme status=cleaned name=vgui::FrameButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_FrameButton_ApplyScheme(FrameButtonObj* self, IScheme* pScheme)
{
    w8vs_button_apply_scheme(self, pScheme);
    self->m_fgColor = self->GetSchemeColor("FrameTitleButton.FgColor", pScheme);
    self->m_bgColor = self->GetSchemeColor("FrameTitleButton.BgColor", pScheme);
    self->m_disFg = self->GetSchemeColor("FrameTitleButton.DisabledFgColor", pScheme);
    self->m_disBg = self->GetSchemeColor("FrameTitleButton.DisabledBgColor", pScheme);
    self->m_pBorderDef = pScheme->GetBorder("TitleButtonBorder");
    self->m_pBorderDep = pScheme->GetBorder("TitleButtonDepressedBorder");
    self->m_pBorderDisabled = pScheme->GetBorder("TitleButtonDisabledBorder");
    self->SetDepressed(self->m_bEnabled);
}

// @decomp va=0x1404d8bd0 symbol=W8_RadioImage_ApplyScheme status=cleaned name=vgui::RadioImage::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_RadioImage_ApplyScheme(RadioImageObj* self, IScheme* pScheme, bool bProp)
{
    self->m_bgCol = self->m_pParent->GetSchemeColorDef("CheckButton.BgColor", Color32(150, 150, 150, 0), pScheme);
    self->m_border1 = self->m_pParent->GetSchemeColorDef("CheckButton.Border1", Color32(20, 20, 20, 0), pScheme);
    self->m_border2 = self->m_pParent->GetSchemeColorDef("CheckButton.Border2", Color32(90, 90, 90, 0), pScheme);
    self->m_checkCol = self->m_pParent->GetSchemeColorDef("CheckButton.Check", Color32(20, 20, 20, 0), pScheme);
    self->m_hFont = pScheme->GetFont("Marlett", bProp);
}

