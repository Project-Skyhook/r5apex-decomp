#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Zero-branch vgui panel, property, and image forwarding helpers
// ---------------------------------------------------------------------------

namespace W13ZB
{

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0;
    virtual void SetPos(u64 vpanel, int x, int y) = 0;               // +0x010
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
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
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0;
    virtual void SetVisible(u64 vpanel, bool state) = 0;             // +0x1e8
    virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void MakePopup(u64 vpanel, bool showInTaskbar, bool disabled, bool parent, bool modal, bool topMost) = 0; // +0x200
};

struct ISurfaceDraw
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void DrawSetTextPos(int x, int y) = 0;                   // +0x0d0
};

struct IChildWidget
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void Vf020(void* a, void* b, void* c, void* d) = 0;      // +0x020
    virtual void vf028() = 0;
    virtual void Vf030(void* a) = 0;                                 // +0x030
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0;
    virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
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
    virtual void SetScrollPos(int pos) = 0;                          // +0x778
    virtual int  GetScrollPos() = 0;                                 // +0x780
    virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0;
    virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0;
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0;
    virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0;
    virtual void vf8d8() = 0;
    virtual void SetItemCount(int count) = 0;                        // +0x8e0
};

struct PanelBase
{
    virtual u64 GetVPanel() = 0;                                     // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0;
    virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void SetVisibleFlag(bool state) = 0;                     // +0x128
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0; // +0x240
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
    virtual void vf698() = 0;
    virtual void Vf6a0(u64 vpanel, int flag) = 0;                    // +0x6a0
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0;
    virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0;
    virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0;
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0;
    virtual void vf7c8() = 0;
    virtual void GetText(int a, char* buf, int bufSize, void* d) = 0; // +0x7d0
};

struct PanelWithChild : PanelBase
{
    u8            pad_008[0x90];
    u32           m_b0 : 1;          // +0x98
    u32           m_pad1 : 5;
    u32           m_b6 : 1;
    u32           m_pad7 : 25;
    u8            pad_09c[0x1e4];
    IChildWidget* m_p280;            // +0x280
    u8            pad_288[0x114];
    u8            m_flags39c;        // +0x39c
    u8            pad_39d[0x3d3];
    IChildWidget* m_p770;            // +0x770
};

struct PropDesc
{
    const char* m_pszName;           // +0x00
    u8          pad_08[0x10];
    const char* m_pszDefault;        // +0x18
    u8          pad_20[0x08];
    void*     (*m_pfnGetPtr)(void*); // +0x28
};

struct ImagePosObj
{
    u8  pad_00[0x08];
    int m_nX;
    int m_nY;
};

} // namespace W13ZB

using namespace W13ZB;

extern "C"
{
    extern IPanelVGui* g_pVGuiPanel_w13zb;
    extern ISurfaceDraw* g_pVGuiSurface_w13zb;
    extern char g_szSharedTextBuf_w13zb[512];

    int  w13zb_kv_get_int(void* kv, const char* key, int defVal);
    int  w13zb_atoi(const char* s);
    void w13zb_base_9f1e0(PanelWithChild* self);
    void w13zb_base_9c990(PanelWithChild* self, int count);
    void w13zb_base_9f980(PanelWithChild* self, void* a);
}

// @decomp va=0x1404c82d0 symbol=W13ZB_Panel_MakePopupEx status=matched name=sub_1404c82d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_Panel_MakePopupEx(PanelBase* self, bool showInTaskbar, bool disabled)
{
    IPanelVGui* p = g_pVGuiPanel_w13zb;
    p->MakePopup(self->GetVPanel(), false, showInTaskbar, disabled, true, true);
}

// @decomp va=0x1404c37e0 symbol=W13ZB_Panel_SetPos status=matched name=sub_1404c37e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_Panel_SetPos(PanelBase* self, int x, int y)
{
    IPanelVGui* p = g_pVGuiPanel_w13zb;
    p->SetPos(self->GetVPanel(), x, y);
}

// @decomp va=0x1404a7870 symbol=W13ZB_Frame_Hide status=matched name=shared_vfunc_4a7870 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_Frame_Hide(PanelWithChild* self)
{
    IPanelVGui* p = g_pVGuiPanel_w13zb;
    p->SetVisible(self->GetVPanel(), false);
    self->m_flags39c &= 0xf7;
}

// @decomp va=0x14049f1e0 symbol=W13ZB_Panel_UpdateAndLayout status=matched name=shared_vfunc_49f1e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_Panel_UpdateAndLayout(PanelWithChild* self, void* a, void* b, void* c, void* d)
{
    self->m_p280->Vf020(a, b, c, d);
    w13zb_base_9f1e0(self);
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1404ce5b0 symbol=W13ZB_IntProp_SetData status=matched name=CIntProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_IntProp_SetData(void* self, void* obj, void* kv, PropDesc* desc)
{
    int* pVal = reinterpret_cast<int*>(desc->m_pfnGetPtr(obj));
    *pVal = w13zb_kv_get_int(kv, desc->m_pszName, 0);
}

// @decomp va=0x14049c990 symbol=W13ZB_NavCombo_Vf279 status=matched name=CBuildModeNavCombo::vfunc_279 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_NavCombo_Vf279(PanelWithChild* self, int count)
{
    w13zb_base_9c990(self, count);
    self->m_p770->SetItemCount(count);
}

// @decomp va=0x14049f980 symbol=W13ZB_Panel_ForwardVf030 status=matched name=shared_vfunc_49f980 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_Panel_ForwardVf030(PanelWithChild* self, void* a)
{
    w13zb_base_9f980(self, a);
    self->m_p280->Vf030(a);
}

// @decomp va=0x1404c8580 symbol=W13ZB_Panel_Vf6a0Zero status=matched name=shared_vfunc_4c8580 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_Panel_Vf6a0Zero(PanelBase* self)
{
    self->Vf6a0(self->GetVPanel(), 0);
}

// @decomp va=0x1404ce5f0 symbol=W13ZB_IntProp_InitFromDefault status=matched name=CIntProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_IntProp_InitFromDefault(void* self, void* obj, PropDesc* desc)
{
    int* pVal = reinterpret_cast<int*>(desc->m_pfnGetPtr(obj));
    *pVal = w13zb_atoi(desc->m_pszDefault);
}

// @decomp va=0x1404a0340 symbol=W13ZB_Panel_GetSharedText status=matched name=shared_vfunc_4a0340 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* W13ZB_Panel_GetSharedText(PanelBase* self, int a, void* d)
{
    self->GetText(a, g_szSharedTextBuf_w13zb, 511, d);
    return g_szSharedTextBuf_w13zb;
}

// @decomp va=0x1404a8dd0 symbol=W13ZB_Image_DrawSetTextPos status=matched name=vgui::Image::DrawSetTextPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W13ZB_Image_DrawSetTextPos(ImagePosObj* self, int x, int y)
{
    g_pVGuiSurface_w13zb->DrawSetTextPos(x + self->m_nX, y + self->m_nY);
}
