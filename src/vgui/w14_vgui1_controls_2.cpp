#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI MenuItem, ListPanel, GuiMessageBox, BuildModeDialog, and Panel border helpers
// ---------------------------------------------------------------------------

namespace W14Ctrl2
{

struct IKeyValuesSystem
{
    virtual void vf000() = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0;   // +0x08
    virtual void FreeKeyValuesMemory(void* pMem) = 0;   // +0x10
};

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void GetSize(u64 vpanel, int& w, int& h) = 0;                                   // +0x60
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void SetInset(u64 vpanel, int left, int top, int right, int bottom) = 0;        // +0xb8
};

struct ILocalize
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual const wchar_t* Find(const char* tokenName) = 0;                                 // +0x58
};

struct IBorder
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void GetInset(int& left, int& top, int& right, int& bottom) = 0;                // +0x28
    virtual void vf030() = 0;
    virtual const char* GetName() = 0;                                                      // +0x38
    virtual void vf040() = 0;
    virtual int GetBackgroundType() = 0;                                                    // +0x48
};

struct GenericVObj
{
    virtual u64 GetVPanel() = 0;                                                            // +0x00
    virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void* Vf018() = 0;                                                              // +0x18
    virtual void vf020() = 0;
    virtual void OnTextChanged() = 0;                                                       // +0x28
    virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void Vf040() = 0;                                                               // +0x40
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0;
    virtual const char* GetText() = 0;                                                      // +0xc8
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual GenericVObj* GetParent() = 0;                                                   // +0x170
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void SetEnabled(bool state) = 0;                                                // +0x1f0
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reload) = 0;                         // +0x240
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void SetPaintBackgroundType(int type) = 0;                                      // +0x280
};

struct BigVObj : GenericVObj
{
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void Repaint() = 0;                                                             // +0x458
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual int GetScrollVal() = 0;                                                         // +0x780
    virtual void vf788() = 0;
    virtual void PostActionSignal(void* msg, void* sender, void* extra) = 0;                // +0x790
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void SetColorOrFlags(u16 v) = 0;                                                // +0x800
    virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0;
    virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual u16 SetTextW(const wchar_t* text) = 0;                                          // +0x880
    virtual u16 SetTextA(const char* text) = 0;                                             // +0x888
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0;
    virtual void SetArmed(bool state) = 0;                                                  // +0x8c8
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0; virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0;
    virtual void vf910() = 0; virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0; virtual void vf948() = 0;
    virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0;
    virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0; virtual void vf988() = 0;
    virtual void vf990() = 0;
    virtual void ApplyDialogData(void* data) = 0;                                           // +0x998
    virtual float GetItemsPerPage() = 0;                                                    // +0x9a0
    virtual void* CreateTempKV() = 0;                                                       // +0x9a8
};

struct MenuParent : BigVObj
{
    u8 pad_008[0x348];
    u8 m_flags350; // +0x350
};

struct LabelObj : BigVObj
{
    u8    pad_008[0x280];
    void* m_pTextImage; // +0x288
    u8    pad_290[0x069];
    u8    m_b2f9;       // +0x2f9
    u8    m_b2fa;       // +0x2fa
    u8    m_b2fb;       // +0x2fb
    u8    m_b2fc;       // +0x2fc
};

struct ListPanelCol
{
    LabelObj* pHeader; // +0x00
    u8        pad_08[0x70];
};
static_assert(sizeof(ListPanelCol) == 0x78, "ListPanelCol must be 0x78");

struct ListPanelObj : BigVObj
{
    u8            pad_008[0x280];
    ListPanelCol* m_pCols;          // +0x288
    u8            pad_290[0x040];
    u8*           m_pColMap;        // +0x2d0
    u8            pad_2d8[0x070];
    int           m_nItemCount;     // +0x348
    u8            pad_34c[0x02c];
    BigVObj*      m_pVBar;          // +0x378
    u8            pad_380[0x008];
    int           m_nHeaderHeight;  // +0x388
    int           m_nRowHeight;     // +0x38c
};

struct IColHeaderFn
{
    virtual void vf000() = 0;
    virtual void SetText(const char* text) = 0; // +0x08
    u8  pad_008[0x2c];
    int m_n34;  // +0x34
    u8  m_f38;  // +0x38
};

struct GuiMessageBoxObj : BigVObj
{
    u8        pad_008[0x3b0];
    LabelObj* m_pLabel; // +0x3b8
};

struct NavComboObj : BigVObj
{
    u8       pad_008[0x768];
    BigVObj* m_pMenu; // +0x770
};

struct BuildModeDialogObj : BigVObj
{
    u8           pad_008[0x3c0];
    GenericVObj* m_pNameEntry; // +0x3c8
    GenericVObj* m_pCtrlList;  // +0x3d0
    u8           pad_3d8[0x020];
    GenericVObj* m_pBtn3f8;    // +0x3f8
    u8           pad_400[0x038];
    void*        m_pKV438;     // +0x438
    void*        m_pKV440;     // +0x440
    char         m_szName[0xfe];// +0x448
    bool         m_b546;       // +0x546
};

struct PanelWithBorder : GenericVObj
{
    u8       pad_008[0x088];
    IBorder* m_pBorder; // +0x090
    u8       pad_098[0x0a0];
    u16      m_hSym138; // +0x138
};

} // namespace W14Ctrl2

using namespace W14Ctrl2;

extern "C"
{
    extern IPanelVGui* g_pVGuiPanel_w14c2;
    extern ILocalize* g_pLocalize_w14c2;
    extern u8 g_KVSystem_w14c2[];

    void w14c2_Menu_RemoveItem(GenericVObj* menu, BigVObj* item);
    void w14c2_Menu_Invalidate(GenericVObj* menu);
    void w14c2_SetTextVars(void* pTextImg, const char* text, const char** args, int count);
    IColHeaderFn* w14c2_GetColHeaderFn(LabelObj* header);
    void* w14c2_KV_InitMsg(void* mem, const char* name, const char* key, void* val);
    void w14c2_KV_DeleteThis(void* kv);
    void w14c2_strncpy(char* dst, const char* src, size_t maxLen);
    void w14c2_CopyBorderName(u16* pSym, const char* name);
}

static __forceinline void SetLabelText(LabelObj* pLabel, const char* text)
{
    w14c2_SetTextVars(pLabel->m_pTextImage, text, nullptr, 0);
    u16 res;
    if (text[0] == '#')
        res = pLabel->SetTextW(g_pLocalize_w14c2->Find(text));
    else
        res = pLabel->SetTextA(text);
    pLabel->SetColorOrFlags(res);
    pLabel->m_b2fa = pLabel->m_b2f9;
    pLabel->m_b2fc = pLabel->m_b2fb;
    pLabel->InvalidateLayout(false, false);
    pLabel->OnTextChanged();
}

// @decomp va=0x1404bd200 symbol=W14C2_MenuItem_ArmItem status=matched name=vgui::MenuItem::vfunc_321 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14C2_MenuItem_ArmItem(BigVObj* self)
{
    w14c2_Menu_RemoveItem(self->GetParent(), self);
    self->SetArmed(true);
    MenuParent* parent = reinterpret_cast<MenuParent*>(self->GetParent());
    if (parent)
    {
        parent->m_flags350 |= 4;
        w14c2_Menu_Invalidate(parent);
        parent->Repaint();
    }
    self->OnTextChanged();
}

// @decomp va=0x1404b5480 symbol=W14C2_ListPanel_GetItemsPerPage status=matched name=vgui::ListPanel::vfunc_308 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE float W14C2_ListPanel_GetItemsPerPage(ListPanelObj* self)
{
    int h, w;
    IPanelVGui* p = g_pVGuiPanel_w14c2;
    p->GetSize(self->GetVPanel(), w, h);
    return (float)(h - self->m_nHeaderHeight - 1) / (float)self->m_nRowHeight;
}

// @decomp va=0x1404c8c00 symbol=W14C2_Panel_GetSizeNoBorder status=matched name=shared_vfunc_4c8c00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14C2_Panel_GetSizeNoBorder(PanelWithBorder* self, int& w, int& h)
{
    IPanelVGui* p = g_pVGuiPanel_w14c2;
    p->GetSize(self->GetVPanel(), w, h);
    if (self->m_pBorder)
    {
        int left, top, right, bottom;
        self->m_pBorder->GetInset(left, top, right, bottom);
        w -= left + right;
        h -= top + bottom;
    }
}

