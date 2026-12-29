#include "tier0/platform.h"
#include <stdarg.h>

// ---------------------------------------------------------------------------
// Source Engine HUD elements, client script HUD bindings, and BaseModUI helpers
// ---------------------------------------------------------------------------

struct Color32Hud
{
    u8 r, g, b, a;
};

class IHudPanel
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void InvalidateLayoutSimple() = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual const char* GetName() = 0; // +0xc0
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0;
    virtual bool IsVisible() = 0; // +0x138
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void* GetParentPanel() = 0; // +0x170
    virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32Hud clr) = 0; // +0x210
    virtual void SetFgColor(Color32Hud clr) = 0; // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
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
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
    virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void SetVisibleFlag(bool bVis) = 0; // +0x470
    virtual void vf478() = 0;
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
    virtual void vf5e0() = 0;
    virtual void OnSliderCursorEntered(void* pChild) = 0; // +0x5e8
    virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0;
    virtual bool IsLabel() = 0;          // +0x608
    virtual bool IsButton() = 0;         // +0x610
    virtual void vf618() = 0; virtual void vf620() = 0;
    virtual bool IsImagePanel() = 0;     // +0x628
    virtual bool IsProgressBar() = 0;    // +0x630
    virtual bool IsList() = 0;           // +0x638
    virtual void vf640() = 0;
    virtual bool IsTextEntry() = 0;      // +0x648
    virtual void vf650() = 0; virtual void vf658() = 0;
    virtual bool IsGridButtonList() = 0; // +0x660
    virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0;
    virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0;
    virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0;
    virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0;
    virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0;
    virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void SetImage(const char* pszImage) = 0; // +0x778
    virtual void vf780() = 0; virtual void vf788() = 0;
    virtual Color32Hud GetDrawColor() = 0; // +0x790
    virtual void SetDrawColor(Color32Hud clr) = 0;   // +0x798
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void OnLoadingComplete() = 0; // +0x838
    virtual void vf840() = 0;
    virtual void ClearSelection(int idx) = 0; // +0x848
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual bool SelectPlayerRow868(u16 idx, int a, bool b, bool c, bool d) = 0; // +0x868
    virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0;
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void SetSelected(bool bSelected) = 0; // +0x8f0
    virtual bool IsSelected() = 0;                // +0x8f8
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0;
    virtual bool IsCapturingKey() = 0;            // +0x918
    virtual void vf920() = 0; virtual void vf928() = 0; virtual void vf930() = 0; virtual void vf938() = 0;
    virtual void vf940() = 0; virtual void vf948() = 0; virtual void vf950() = 0; virtual void vf958() = 0;
    virtual void vf960() = 0; virtual void vf968() = 0; virtual void vf970() = 0; virtual void vf978() = 0;
    virtual void vf980() = 0; virtual void vf988() = 0; virtual void vf990() = 0; virtual void vf998() = 0;
    virtual void vf9a0() = 0;
    virtual void SetButtonState9a8(int state, bool bVal) = 0; // +0x9a8
};

struct IScrollBarHud
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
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
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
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
    virtual void vf5e0() = 0;
    virtual void OnSliderCursorEntered(void* pChild) = 0; // +0x5e8
    virtual void vf5f0() = 0; virtual void vf5f8() = 0;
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
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void SetValue(int nVal) = 0; // +0x778
    virtual int GetValue() = 0;          // +0x780
};

struct ISurfaceScreenHud
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0;
    virtual void GetScreenSize(int& w, int& h) = 0; // +0x1a8
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void SetCursorAlwaysVisible(bool bVal) = 0; // +0x250
};

struct LabelTextInfo
{
    u8 m_pad00[0x48];
    int m_nTextWidth; // +0x48
};

struct HudPanelData : public IHudPanel
{
    u8 m_pad08[0x134];
    int m_nBaseX;            // +0x13c
    int m_nBaseY;            // +0x140
    int m_nBaseW;            // +0x144
    int m_nBaseH;            // +0x148
    u8 m_pad14c[0x13c];
    LabelTextInfo* m_pTextInfo; // +0x288
    u8 m_pad290[0x1c];
    int m_nProgressMode;     // +0x2ac
    int m_pad2b0;
    float m_flProgress;      // +0x2b4
    int m_pad2b8;
    int m_nProgressStyle;    // +0x2bc
    u8 m_pad2c0[0x20];
    float m_flBarFloat;      // +0x2e0
    u32 m_dwBarZero[3];      // +0x2e4
    u8 m_pad2f0[0x10];
    u16 m_nListCount;        // +0x300
    u8 m_pad302[0x8e];
    void* m_pActiveListItem; // +0x390
    u8 m_pad398[0xc8];
    u32 m_nButtonBits;       // +0x460
};

struct HudScriptVMWrap
{
    u8 m_pad00[0x38];
    int m_nContextType;      // +0x38
};

struct HudScriptOwner
{
    void* m_pRootPanel;      // +0x00
    u8 m_pad08[0xfa18];
    HudScriptVMWrap* m_pVM;  // +0xfa20
    int m_nOwnerSlot;        // +0xfa28
};

struct CClientScriptHudElement
{
    u8 m_pad00[0x28];
    HudPanelData* m_pPanel;          // +0x28
    void* m_pScriptHandle;           // +0x30
    HudScriptOwner* m_pOwner;        // +0x38
    CClientScriptHudElement* m_pParentElem; // +0x40
    CClientScriptHudElement* m_pFirstChild; // +0x48
    CClientScriptHudElement* m_pPrevSibling;// +0x50
    CClientScriptHudElement* m_pNextSibling;// +0x58
    char m_szName[0x48];             // +0x60
    u32 m_nAnimFlags;                // +0xa8
    u32 m_nAnimState;                // +0xac
    u8 m_padB0[0x18];
    float m_flAnimC8;                // +0xc8
    float m_flAnimCC;                // +0xcc
    float m_flAnimD0;                // +0xd0
    float m_flAnimD4;                // +0xd4
    u8 m_padD8[0x08];
    float m_flAnimE0;                // +0xe0
    float m_flAnimE4;                // +0xe4
    float m_flAnimE8;                // +0xe8
    float m_flAnimEC;                // +0xec
    u8 m_padF0[0x20];
    float m_vecWorldPos[3];          // +0x110
    bool m_bHasWorldPos;             // +0x11c
    u8 m_pad11d[0x17];
    u8 m_PinData[0x10];              // +0x134
};

struct HudPanelSlotOwner
{
    u8 m_pad00[0x150];
    CClientScriptHudElement* m_pElements[4]; // +0x150
};

struct KeyboardBindingsPanelState : public IHudPanel
{
    u8 m_pad08[0x3e8];
    IHudPanel* m_pListPanel; // +0x3f0
};

struct VideoOptionsPanelState
{
    u8 m_pad00[0x2d8];
    char m_szControlSettingsFile[128]; // +0x2d8
};

struct PlayerListPanelState
{
    u8 m_pad00[0x398];
    IScrollBarHud* m_pScrollBar; // +0x398
};

struct HudSchemeMgr
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void* GetScheme(void) = 0; // +0x58
};

struct HudTableRet
{
    u64 m_q0;
    u32 m_d8;
    u32 m_dc;
};

struct HudTargetObj
{
    u8 m_pad00[0x08];
    int m_nId; // +0x08
};

struct HudTargetHolder
{
    u8 m_pad00[0x2f44];
    int m_nTargetId; // +0x2f44
};

struct ConVarFloatHud
{
    u8 m_pad00[0x68];
    float m_flValue; // +0x68
    int m_nValue;    // +0x6c
};

struct HudSpinnerPanel
{
    u8 m_pad00[0x770];
    float m_flProgress;        // +0x770
    u8 m_pad774[0x24];
    int m_nMaxSteps;           // +0x798
    u8 m_pad79c[0x10];
    int m_nCurrentStep;        // +0x7ac
};

struct HudOverlayFlagHolder
{
    u8 m_pad00[0x14];
    u8 m_nFlags; // +0x14
};

struct IHudOverlayQuery
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual HudOverlayFlagHolder* GetFlags() = 0; // +0x180
};

struct HudOverlayMgrState
{
    u8 m_pad00[0x3f8];
    void* m_pStatePanel; // +0x3f8
    u8 m_pad400[0x3a5];
    bool m_bLocked;      // +0x7a5
};

struct HudEntryCopy
{
    void* m_pBuf;     // +0x00
    s64 m_nAlloc;     // +0x08
    s64 m_nGrow;      // +0x10
    s64 m_nLen;       // +0x18
    u32 m_dw[8];      // +0x20..0x3c
    u8 m_bFlag;       // +0x40
};

struct IDisplayModeQuery
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual int GetRawMode() = 0; // +0x78
};

struct IKeyBindCaptureMgr
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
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
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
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
    virtual void vf5e0() = 0;
    virtual void OnSliderCursorEntered(void* pChild) = 0; // +0x5e8
    virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0;
    virtual void EndKeyCapture() = 0;               // +0x608
    virtual bool PollCapturedKey(int* pKeyOut) = 0; // +0x610
};

struct HudEntityIdObj
{
    u8 m_pad00[0x38];
    u32 m_nSoundEntId; // +0x38
};

struct BaseModRootMgr
{
    u8 m_pad00[0x2d8];
    void* m_pActiveDialog; // +0x2d8
    u8 m_pad2e0[0x126];
    bool m_bLoadingFlag;   // +0x406
};

struct BaseModFocusPanel
{
    u8 m_pad00[0x484];
    bool m_bFocusA; // +0x484
    bool m_bFocusB; // +0x485
};

struct HudAnimCtrl
{
    u8 m_pad00[0x2e4];
    u16 m_symColor; // +0x2e4
    u16 m_pad2e6;
    u16 m_symX;     // +0x2e8
    u16 m_symY;     // +0x2ea
    u16 m_symW;     // +0x2ec
    u16 m_symH;     // +0x2ee
};

struct HudTableIntVal
{
    int m_nVal;
    u32 m_pad04;
    u32 m_pad08;
    u32 m_nType;
};

struct SQValHud
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        u64 m_qVal;
        int m_nInt;
        float m_flVal;
    };
};

struct SQVMHud
{
    u8 m_pad00[0x54];
    int m_nStackBase;    // +0x54
    SQValHud* m_pStack;  // +0x58
    u8 m_pad60[0x18];
    int m_nTop;          // +0x78
};

extern bool g_bHudOverlayFlagA;
extern bool g_bHudOverlayFlagB;
extern HudOverlayMgrState* g_pHudOverlayMgr;
extern HudSchemeMgr* g_pHudSchemeMgr;
extern const char g_szSoundErrFmt[];
extern const char g_szStopSoundErrEnt[];
extern const char g_szStopSoundErrNull[];
extern u8 g_HudTargetMgr[];
extern u8 g_HudTableA[];
extern u8 g_HudTableB[];
extern u8 g_HudTableC[];
extern u8 g_HudTableD[];
extern u8 g_HudTableE[];
extern u8 g_HudTableF[];
extern ConVarFloatHud* g_pCvarSpinnerForce;
extern IHudOverlayQuery* g_pHudOverlayQuery;
extern IDisplayModeQuery* g_pDisplayModeQuery;
extern int g_nCachedDisplayMode;
extern IKeyBindCaptureMgr* g_pKeyBindCaptureMgr;
extern void** g_pPlacementHelperElems;
extern int g_nPlacementHelperCount;
extern ISurfaceScreenHud* g_pVGuiSurfaceHud;
extern u8 g_HudElementClassHud[];
extern u32 g_nSoundCmdType;
extern u32 g_nSoundCmdEntId;
extern BaseModRootMgr* g_pBaseModRootMgr;
extern BaseModRootMgr* g_pBaseModSingleton;
extern IHudPanel* g_pBaseModBgPanel;
extern bool g_bLoadingScreenActive;
extern u8 g_RttiBaseDialog[];
extern u8 g_RttiTargetDialog[];
extern u8* g_pClientModeViewport;

extern void KeyboardBindings_Refresh(void* pSelf);
extern void Hud_ScriptError(const char* pszFmt, ...);
extern u64 Hud_EmitSoundInternal(int nEnt, void* pPos, const char* pszSound);
extern void HudOverlay_ResetA(void* pMgr);
extern void HudOverlay_ResetB(void* pMgr);
extern void TextEntry_SelectAll(void* pPanel, bool bSelect);
extern HudAnimCtrl* Hud_GetUIScheme();
extern void Hud_ApplyScheme(void* pScheme, void* pPanel, void* pArg);
extern void Panel_GetSettingsHud(void* pSelf, void* pKV);
extern void* KeyValues_FindKeyHud(void* pKV, const char* pszKey, bool bCreate);
extern void KeyValues_SetStringHud(void* pKV, const char* pszVal);
extern void HudScript_CreateTable(void* pVM, HudTableRet* pOut, bool bFlag);
extern void HudScript_PopulatePinTable(void* pVM, HudTableRet* pOut, void* pPinData);
extern void HudScript_PopulatePairTable(void* pVM, HudTableRet* pOut, int a, int b);
extern void HudTarget_Update(void* pMgr, void* pHolder, void* pTarget, int nArg);
extern void HudTable_ResetA(void* pTable);
extern void HudTable_ResetB(void* pTable);
extern void HudTable_FinishReset();
extern void GridButtonList_InitButtons(void* pPanel, int nCount, int a, int b);
extern int V_vsnprintfHud(char* pDest, s64 nLen, const char* pszFmt, va_list args);
extern void HudElem_RegisterForAnim(void* pOwner, void* pElem);
extern void HudString_CopyFrom(void* pDst, void* pSrc, s64 nLen);
extern CClientScriptHudElement* HudScript_FindElementForPanel(void* pOwner, void* pPanel);
extern void Panel_OnThinkBaseHud(void* pSelf);
extern bool KeyboardBindings_OnKeyCaptured(void* pSelf, int nKey);
extern void BaseEntity_OnDestroyHud(void* pSelf);
extern void HudStatePanel_SetStateExt(void* pPanel, int nState);
extern void HudSpinner_TickExt(HudSpinnerPanel* pSelf);
extern CClientScriptHudElement* Hud_CastElement(void* pObj1, void* pObj2, void* pClass);
extern const char* Entity_GetDebugNameHud(void* pEnt);
extern void CSOM_AddEventToQueueHud(const char* pszSound);
extern void CSOM_FlushQueueHud(int nMode);
extern void* DynamicCastHud(void* pObj, int nOffset, void* pSrcType, void* pDstType, int bRef);
extern void BaseModUI_ClearActiveFocus(void* pPanel);
extern void LoadingProgress_FinishExt(void* pSelf);
extern void HudScript_PushArrayVal(void* pVM, u64 tableVal, HudTableIntVal* pVal);
extern void* Panel_FindChildByNameHud(void* pRoot, const char* pszName, bool bRecurse);
extern void HudElem_BindPanelExt(CClientScriptHudElement* pElem, void* pPanel);
extern void HudElem_SetPosExt(CClientScriptHudElement* pElem, int x, int y);
extern void HudElem_SetSizeExt(CClientScriptHudElement* pElem, int w, int h);
extern void HudAnim_CancelProperty(HudAnimCtrl* pAnim, void* pPanel, u16 sym, u16 nTag);
extern void HudElem_AnimSetter0(void* pSelf, int a, float b, int c);
extern void HudElem_AnimSetter1(void* pSelf, int a, float b, int c);
extern void HudElem_AnimSetter2(void* pSelf, int a, float b, int c);
extern void HudElem_AnimSetter3(void* pSelf, int a, float b, int c);

extern "C" {

// @decomp va=0x14099f980 symbol=KeyboardBindingsPanel_OnShow status=cleaned name=KeyboardBindingsPanel::vfunc_264 subsys=hud_and_rui
void KeyboardBindingsPanel_OnShow(KeyboardBindingsPanelState* self)
{
    KeyboardBindings_Refresh(self);
    if (self->IsVisible())
    {
        self->m_pListPanel->ClearSelection(0);
    }
}

// @decomp va=0x1409a7470 symbol=Hud_EmitSoundAtPositionForLocalPlayer status=cleaned name=Hud_EmitSoundAtPositionForLocalPlayer subsys=hud_and_rui
u64 Hud_EmitSoundAtPositionForLocalPlayer(void* pPos, const char* pszSound)
{
    if (pszSound[0] == '\0')
    {
        Hud_ScriptError(g_szSoundErrFmt, "EmitSoundAtPositionForLocalPlayer");
        return 0x11cb22cb33cb4402ull;
    }
    return Hud_EmitSoundInternal(0, pPos, pszSound);
}

// @decomp va=0x1409a9c60 symbol=HudOverlay_ResetPendingFlags status=cleaned name=HudOverlay_ResetPendingFlags subsys=hud_and_rui
void HudOverlay_ResetPendingFlags()
{
    if (g_bHudOverlayFlagA)
    {
        HudOverlay_ResetA(g_pHudOverlayMgr);
        g_bHudOverlayFlagA = false;
    }
    if (g_bHudOverlayFlagB)
    {
        HudOverlay_ResetB(g_pHudOverlayMgr);
        g_bHudOverlayFlagB = false;
    }
}

// @decomp va=0x140987980 symbol=HudElem_SelectAllText status=cleaned name=HudElem_SelectAllText subsys=hud_and_rui
void HudElem_SelectAllText(CClientScriptHudElement* self)
{
    if (!self->m_pPanel->IsTextEntry())
    {
        Hud_ScriptError("No text entry element with name '%s'.", self->m_pPanel->GetName());
        return;
    }
    TextEntry_SelectAll(self->m_pPanel, true);
}

// @decomp va=0x140984880 symbol=HudElem_GetListItemCount status=cleaned name=HudElem_GetListItemCount subsys=hud_and_rui
int HudElem_GetListItemCount(CClientScriptHudElement* self)
{
    if (!self->m_pPanel->IsList())
    {
        Hud_ScriptError("Hud element is not a list. (%s)", self->m_pPanel->GetName());
        return 0;
    }
    return self->m_pPanel->m_nListCount;
}

// @decomp va=0x140982d00 symbol=HudElem_GetTextWidth status=cleaned name=HudElem_GetTextWidth subsys=hud_and_rui
int HudElem_GetTextWidth(CClientScriptHudElement* self)
{
    if (!self->m_pPanel->IsLabel())
    {
        Hud_ScriptError("GetTextWidth() - Not valid on non-label element '%s'.", self->m_pPanel->GetName());
        return 0;
    }
    return self->m_pPanel->m_pTextInfo->m_nTextWidth;
}

// @decomp va=0x1409868f0 symbol=HudElem_ApplySchemeSettings status=cleaned name=HudElem_ApplySchemeSettings subsys=hud_and_rui
void HudElem_ApplySchemeSettings(CClientScriptHudElement* self, void* pArg)
{
    HudPanelData* pPanel = self->m_pPanel;
    void* pScheme;
    if (self->m_pOwner->m_pVM->m_nContextType == 2)
        pScheme = Hud_GetUIScheme();
    else
        pScheme = g_pHudSchemeMgr->GetScheme();
    Hud_ApplyScheme(pScheme, pPanel, pArg);
}

// @decomp va=0x1409798a0 symbol=VideoOptionsPanel_GetSettings status=cleaned name=VideoOptionsPanel::vfunc_96 subsys=hud_and_rui
void VideoOptionsPanel_GetSettings(VideoOptionsPanelState* self, void* pKV)
{
    Panel_GetSettingsHud(self, pKV);
    if (self->m_szControlSettingsFile[0] != '\0')
    {
        void* pKey = KeyValues_FindKeyHud(pKV, "controlSettingsFile", true);
        if (pKey)
            KeyValues_SetStringHud(pKey, self->m_szControlSettingsFile);
    }
}

// @decomp va=0x1409844f0 symbol=HudElem_IsButtonFlag6 status=cleaned name=HudElem_IsButtonFlag6 subsys=hud_and_rui
bool HudElem_IsButtonFlag6(CClientScriptHudElement* self)
{
    if (!self->m_pPanel->IsButton())
    {
        Hud_ScriptError("Hud element is not a button. (%s)", self->m_pPanel->GetName());
        return false;
    }
    return (self->m_pPanel->m_nButtonBits >> 6) & 1;
}

// @decomp va=0x140984580 symbol=HudElem_IsButtonFlag5 status=cleaned name=HudElem_IsButtonFlag5 subsys=hud_and_rui
bool HudElem_IsButtonFlag5(CClientScriptHudElement* self)
{
    if (!self->m_pPanel->IsButton())
    {
        Hud_ScriptError("Hud element is not a button. (%s)", self->m_pPanel->GetName());
        return false;
    }
    return (self->m_pPanel->m_nButtonBits >> 5) & 1;
}

// @decomp va=0x140981f70 symbol=HudElem_GetPinTable status=cleaned name=HudElem_GetPinTable subsys=hud_and_rui
HudTableRet* HudElem_GetPinTable(CClientScriptHudElement* self, HudTableRet* pOut)
{
    pOut->m_dc = 0;
    pOut->m_q0 = 0;
    HudScript_CreateTable(self->m_pOwner->m_pVM, pOut, true);
    HudScript_PopulatePinTable(self->m_pOwner->m_pVM, pOut, self->m_PinData);
    return pOut;
}

// @decomp va=0x14099ea50 symbol=HudTargetHolder_SetTarget status=cleaned name=HudTargetHolder_SetTarget subsys=hud_and_rui
void HudTargetHolder_SetTarget(HudTargetHolder* self, HudTargetObj* pTarget, int nArg)
{
    HudTarget_Update(g_HudTargetMgr, self, pTarget, nArg);
    if (pTarget)
        self->m_nTargetId = pTarget->m_nId;
    else
        self->m_nTargetId = -1;
}

// @decomp va=0x1409a6890 symbol=HudTables_ResetAll status=cleaned name=HudTables_ResetAll subsys=hud_and_rui
void HudTables_ResetAll()
{
    HudTable_ResetA(g_HudTableA);
    HudTable_ResetA(g_HudTableB);
    HudTable_ResetA(g_HudTableC);
    HudTable_ResetB(g_HudTableD);
    HudTable_ResetB(g_HudTableE);
    HudTable_ResetB(g_HudTableF);
    HudTable_FinishReset();
}

// @decomp va=0x1409804a0 symbol=HudElem_SetProgressBarValue status=cleaned name=HudElem_SetProgressBarValue subsys=hud_and_rui
void HudElem_SetProgressBarValue(CClientScriptHudElement* self, float flVal)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        Hud_ScriptError("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    self->m_pPanel->m_flProgress = flVal;
}

// @decomp va=0x140987c30 symbol=HudElem_InitGridButtons status=cleaned name=HudElem_InitGridButtons subsys=hud_and_rui
void HudElem_InitGridButtons(CClientScriptHudElement* self, int nCount)
{
    if (!self->m_pPanel->IsGridButtonList())
    {
        Hud_ScriptError("No GridButtonListPanel element with name '%s'.", self->m_pPanel->GetName());
        return;
    }
    GridButtonList_InitButtons(self->m_pPanel, nCount, 0, 0);
}

// @decomp va=0x140944260 symbol=CPlayerList_OnMouseWheeled status=cleaned name=CPlayerList::vfunc_113 subsys=hud_and_rui
void CPlayerList_OnMouseWheeled(PlayerListPanelState* self, int delta)
{
    int val = self->m_pScrollBar->GetValue();
    val -= delta * 24;
    self->m_pScrollBar->SetValue(val);
}

// @decomp va=0x140980400 symbol=HudElem_SetProgressBarMode status=cleaned name=HudElem_SetProgressBarMode subsys=hud_and_rui
void HudElem_SetProgressBarMode(CClientScriptHudElement* self, u32 nMode)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        Hud_ScriptError("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    self->m_pPanel->m_nProgressMode = (nMode < 4) ? (int)nMode : 0;
}

// @decomp va=0x140980540 symbol=HudElem_SetProgressBarStyle status=cleaned name=HudElem_SetProgressBarStyle subsys=hud_and_rui
void HudElem_SetProgressBarStyle(CClientScriptHudElement* self, u32 nStyle)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        Hud_ScriptError("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    self->m_pPanel->m_nProgressStyle = (nStyle < 3) ? (int)nStyle : 0;
}

// @decomp va=0x1409a4030 symbol=HudEntry_CopyAssign status=cleaned name=HudEntry_CopyAssign subsys=hud_and_rui
HudEntryCopy* HudEntry_CopyAssign(HudEntryCopy* self, const HudEntryCopy* pOther)
{
    HudString_CopyFrom(self, pOther->m_pBuf, pOther->m_nLen);
    self->m_dw[0] = pOther->m_dw[0];
    self->m_dw[1] = pOther->m_dw[1];
    self->m_dw[2] = pOther->m_dw[2];
    self->m_dw[3] = pOther->m_dw[3];
    self->m_dw[4] = pOther->m_dw[4];
    self->m_dw[5] = pOther->m_dw[5];
    self->m_dw[6] = pOther->m_dw[6];
    self->m_dw[7] = pOther->m_dw[7];
    self->m_bFlag = pOther->m_bFlag;
    return self;
}

// @decomp va=0x140984a20 symbol=HudElem_GetListActiveItem status=cleaned name=HudElem_GetListActiveItem subsys=hud_and_rui
void* HudElem_GetListActiveItem(CClientScriptHudElement* self)
{
    if (!self->m_pPanel->IsList())
    {
        Hud_ScriptError("Hud element is not a list. (%s)", self->m_pPanel->GetName());
        return nullptr;
    }
    void* pItem = self->m_pPanel->m_pActiveListItem;
    if (!pItem)
        return nullptr;
    CClientScriptHudElement* pElem = HudScript_FindElementForPanel(self->m_pOwner, pItem);
    if (!pElem)
        return nullptr;
    return pElem->m_pScriptHandle;
}

// @decomp va=0x1409a24f0 symbol=KeyboardBindingsPanel_OnThink status=cleaned name=KeyboardBindingsPanel::vfunc_106 subsys=hud_and_rui
void KeyboardBindingsPanel_OnThink(KeyboardBindingsPanelState* self)
{
    Panel_OnThinkBaseHud(self);
    if (self->m_pListPanel->IsCapturingKey())
    {
        int nKey = -1;
        if (g_pKeyBindCaptureMgr->PollCapturedKey(&nKey))
        {
            if (!KeyboardBindings_OnKeyCaptured(self, nKey))
            {
                g_pKeyBindCaptureMgr->EndKeyCapture();
            }
        }
    }
}

// --- Fixes + New Clean Batch ---

// @decomp va=0x140983fd0 symbol=HudElem_SetWorldPos status=cleaned name=HudElem_SetWorldPos subsys=hud_and_rui
void HudElem_SetWorldPos(CClientScriptHudElement* self, const float* pPos)
{
    self->m_vecWorldPos[0] = pPos[0];
    self->m_vecWorldPos[1] = pPos[1];
    self->m_vecWorldPos[2] = pPos[2];
    u32 flags = self->m_nAnimFlags;
    self->m_bHasWorldPos = true;
    if (!flags)
    {
        HudElem_RegisterForAnim(self->m_pOwner, self);
        flags = self->m_nAnimFlags;
    }
    self->m_nAnimState = 0;
    self->m_nAnimFlags = flags | 1;
}

// @decomp va=0x1409a9cb0 symbol=HudOverlay_UpdateStateFromFlag status=cleaned name=HudOverlay_UpdateStateFromFlag subsys=hud_and_rui
void HudOverlay_UpdateStateFromFlag()
{
    HudOverlayMgrState* pMgr = g_pHudOverlayMgr;
    if (!pMgr->m_bLocked)
    {
        u8 flags = g_pHudOverlayQuery->GetFlags()->m_nFlags;
        if (!(flags & 1))
        {
            HudStatePanel_SetStateExt(pMgr->m_pStatePanel, 0);
        }
        else
        {
            HudStatePanel_SetStateExt(pMgr->m_pStatePanel, (flags & 2) ? 2 : 1);
        }
    }
}

// @decomp va=0x1409a3900 symbol=Hud_GetRemappedDisplayMode status=cleaned name=Hud_GetRemappedDisplayMode subsys=hud_and_rui
int Hud_GetRemappedDisplayMode()
{
    switch (g_pDisplayModeQuery->GetRawMode())
    {
    case 0:
        return g_nCachedDisplayMode;
    case 1:
        g_nCachedDisplayMode = 2;
        return 2;
    case 2:
        g_nCachedDisplayMode = 3;
        return 3;
    case 3:
        g_nCachedDisplayMode = 1;
        return 1;
    default:
        return g_nCachedDisplayMode;
    }
}

// @decomp va=0x14097ac30 symbol=HudOwner_GetScreenSizeTable status=cleaned name=HudOwner_GetScreenSizeTable subsys=hud_and_rui
HudTableRet* HudOwner_GetScreenSizeTable(HudScriptOwner* self, HudTableRet* pOut)
{
    int w, h;
    g_pVGuiSurfaceHud->GetScreenSize(w, h);
    pOut->m_dc = 0;
    pOut->m_q0 = 0;
    HudScript_CreateTable(self->m_pVM, pOut, true);
    HudScript_PopulatePairTable(self->m_pVM, pOut, w, h);
    return pOut;
}

// @decomp va=0x1409a7690 symbol=Hud_StopSoundOnEntityForLocalPlayer status=cleaned name=Hud_StopSoundOnEntityForLocalPlayer subsys=hud_and_rui
void Hud_StopSoundOnEntityForLocalPlayer(HudEntityIdObj* pEnt, const char* pszSound)
{
    if (pszSound[0] == '\0')
    {
        if (pEnt)
            Hud_ScriptError(g_szStopSoundErrEnt, "StopSoundOnEntityForLocalPlayer", Entity_GetDebugNameHud(pEnt));
        else
            Hud_ScriptError(g_szStopSoundErrNull, "StopSoundOnEntityForLocalPlayer");
        return;
    }
    g_nSoundCmdType = 3;
    g_nSoundCmdEntId = pEnt->m_nSoundEntId;
    CSOM_AddEventToQueueHud(pszSound);
    CSOM_FlushQueueHud(2);
}

// @decomp va=0x140980850 symbol=HudElem_SetAnimParam4 status=cleaned name=HudElem_SetAnimParam4 subsys=hud_and_rui
void HudElem_SetAnimParam4(CClientScriptHudElement* self, float a, float b, float c, float d)
{
    u32 flags = self->m_nAnimFlags;
    self->m_flAnimE4 = d;
    self->m_flAnimC8 = a;
    self->m_flAnimCC = b;
    self->m_flAnimE0 = c;
    if (b > 0.0f)
    {
        if (!flags)
        {
            HudElem_RegisterForAnim(self->m_pOwner, self);
            flags = self->m_nAnimFlags;
        }
        self->m_nAnimFlags = flags | 4;
    }
    else
    {
        self->m_nAnimFlags = flags & ~4u;
    }
}

// @decomp va=0x140980910 symbol=HudElem_SetAnimParam8 status=cleaned name=HudElem_SetAnimParam8 subsys=hud_and_rui
void HudElem_SetAnimParam8(CClientScriptHudElement* self, float a, float b, float c, float d)
{
    u32 flags = self->m_nAnimFlags;
    self->m_flAnimEC = d;
    self->m_flAnimD0 = a;
    self->m_flAnimD4 = b;
    self->m_flAnimE8 = c;
    if (b > 0.0f)
    {
        if (!flags)
        {
            HudElem_RegisterForAnim(self->m_pOwner, self);
            flags = self->m_nAnimFlags;
        }
        self->m_nAnimFlags = flags | 8;
    }
    else
    {
        self->m_nAnimFlags = flags & ~8u;
    }
}

// 4 x 155B Squirrel HudElem Anim Setter Thunks (620B)
static __forceinline void HudSq_GetIntArg(const SQValHud* pObj, int* pOut)
{
    if (pObj->m_nType & 0x04000000u)
    {
        if (pObj->m_nType == 0x05000004u)
            *pOut = (int)pObj->m_flVal;
        else
            *pOut = pObj->m_nInt;
    }
}

static __forceinline void HudSq_GetFloatArg(const SQValHud* pObj, float* pOut)
{
    if (pObj->m_nType & 0x04000000u)
    {
        if (pObj->m_nType == 0x05000002u)
            *pOut = (float)pObj->m_nInt;
        else
            *pOut = pObj->m_flVal;
    }
}

// @decomp va=0x140985660 symbol=HudSq_AnimSetter0 status=cleaned name=HudSq_AnimSetter0 subsys=hud_and_rui
int HudSq_AnimSetter0(void* self, SQVMHud* pVM)
{
    SQValHud* pStack = pVM->m_pStack;
    int a;
    float b;
    int c = 0;
    HudSq_GetIntArg(&pStack[1], &a);
    HudSq_GetFloatArg(&pStack[2], &b);
    if (pVM->m_nTop - pVM->m_nStackBase >= 4)
        HudSq_GetIntArg(&pStack[3], &c);
    HudElem_AnimSetter0(self, a, b, c);
    return 0;
}

// @decomp va=0x140985780 symbol=HudSq_AnimSetter1 status=cleaned name=HudSq_AnimSetter1 subsys=hud_and_rui
int HudSq_AnimSetter1(void* self, SQVMHud* pVM)
{
    SQValHud* pStack = pVM->m_pStack;
    int a;
    float b;
    int c = 0;
    HudSq_GetIntArg(&pStack[1], &a);
    HudSq_GetFloatArg(&pStack[2], &b);
    if (pVM->m_nTop - pVM->m_nStackBase >= 4)
        HudSq_GetIntArg(&pStack[3], &c);
    HudElem_AnimSetter1(self, a, b, c);
    return 0;
}

// @decomp va=0x1409858a0 symbol=HudSq_AnimSetter2 status=cleaned name=HudSq_AnimSetter2 subsys=hud_and_rui
int HudSq_AnimSetter2(void* self, SQVMHud* pVM)
{
    SQValHud* pStack = pVM->m_pStack;
    int a;
    float b;
    int c = 0;
    HudSq_GetIntArg(&pStack[1], &a);
    HudSq_GetFloatArg(&pStack[2], &b);
    if (pVM->m_nTop - pVM->m_nStackBase >= 4)
        HudSq_GetIntArg(&pStack[3], &c);
    HudElem_AnimSetter2(self, a, b, c);
    return 0;
}

// @decomp va=0x1409859c0 symbol=HudSq_AnimSetter3 status=cleaned name=HudSq_AnimSetter3 subsys=hud_and_rui
int HudSq_AnimSetter3(void* self, SQVMHud* pVM)
{
    SQValHud* pStack = pVM->m_pStack;
    int a;
    float b;
    int c = 0;
    HudSq_GetIntArg(&pStack[1], &a);
    HudSq_GetFloatArg(&pStack[2], &b);
    if (pVM->m_nTop - pVM->m_nStackBase >= 4)
        HudSq_GetIntArg(&pStack[3], &c);
    HudElem_AnimSetter3(self, a, b, c);
    return 0;
}

} // extern "C"

// ===========================================================================
// Wave 4 Batch 2: HUD Script Elements, Cockpit Proxies, Audio/SOM, BaseModUI
// ===========================================================================

struct IIPanelHud2
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void GetPos(void* vpanel, int& x, int& y) = 0; // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0;
    virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetSize(void* vpanel, int& w, int& h) = 0; // +0x60
    virtual void vf68() = 0;
    virtual float GetPanelFloat70(void* vpanel) = 0; // +0x70
    virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0;
    virtual void GetAbsPos(void* vpanel, int& x, int& y) = 0; // +0x98
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0;
    virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void MoveToFront(void* vpanel) = 0; // +0x140
};

struct IInputHud2
{
    virtual void vf00() = 0; virtual void vf08() = 0;
    virtual void SetMouseCapture(void* vpanel) = 0; // +0x10
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void GetCursorPos(int& x, int& y) = 0; // +0x40
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0;
    virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0;
    virtual void* GetMouseCapture() = 0; // +0x218
};

struct ICockpitMatHud2
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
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
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0;
    virtual void SetFloatParam3b8(u16 sym, float val) = 0; // +0x3b8
    virtual void SetVec2Param3c0(u16 sym, const float* pair) = 0; // +0x3c0
};

struct IPortalPushEntHud2
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void ThinkStep40() = 0; // +0x40
    virtual void ThinkStep48() = 0; // +0x48
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0;
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void SetNextClientThink(float flTime) = 0; // +0x3a0
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0;
    virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0;
    virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0;
    virtual u8* GetAnimState550() = 0; // +0x550
};

struct GlobalVarsHud2
{
    u8    m_pad00[0x10];
    float m_flCurTime; // +0x10
};

struct EntInfoHud2
{
    u8* m_pEntity; // +0x00
    u32 m_nSerial; // +0x08
    u8  m_pad0c[0x14];
}; // sizeof == 0x20

struct EntFlagSlotHud2
{
    u32 m_nFlags;
    u32 m_pad[3];
}; // sizeof == 0x10

struct WavHeaderHud2
{
    u32 m_dwRiff;          // +0x00
    u32 m_dwFileSize;      // +0x04
    u32 m_dwWave;          // +0x08
    u32 m_dwFmt;           // +0x0c
    u32 m_dwFmtLen;        // +0x10
    u32 m_dwFmtAndCh;      // +0x14
    u32 m_dwSampleRate;    // +0x18
    u32 m_dwByteRate;      // +0x1c
    u32 m_dwAlignAndBits;  // +0x20
    u32 m_dwData;          // +0x24
    u32 m_dwDataSize;      // +0x28
};

struct HudLogEntryHud2
{
    u8 m_data[0xb8];
};

struct SomNodeHud2
{
    u32 m_nNext; // +0x00
    u32 m_pad04;
    u64 m_uHash; // +0x08
    u8  m_pad10[0x20];
}; // sizeof == 0x30

struct SomHashEntryHud2
{
    u32 m_d0;    // +0x00
    u16 m_nNext; // +0x04
    u16 m_w6;
    u32 m_d8;
    u32 m_nKey;  // +0x0c
    u8  m_pad10[0x38];
}; // sizeof == 0x48

struct SomAudioGainSlotHud2
{
    float m_flGainA; // +0x00
    float m_flGainB; // +0x04
    u8    m_pad08[0x44];
}; // sizeof == 0x4c

struct HudFloat8CmdHud2
{
    void (*m_pfn)(void*, float, float, float, float, float, float, float, float); // +0x00
    void* m_pObj;  // +0x08
    float m_f[8];  // +0x10..0x2c
};

struct HudAnimMgrHud2
{
    u8  m_pad00[0x2e4];
    u16 m_wColorSym; // +0x2e4
    u16 m_wBgSym;    // +0x2e6
    u16 m_wXSym;     // +0x2e8
    u16 m_wYSym;     // +0x2ea
    u16 m_wWSym;     // +0x2ec
    u16 m_wHSym;     // +0x2ee
};

struct SqArgObjHud2
{
    void* m_pVal;
    u32   m_nPad;
    u32   m_nType;
};

struct SqSharedStateHud2
{
    u8    m_pad00[0x4428];
    void* m_pErrObj;  // +0x4428
    u8    m_pad4430[0x08];
    int   m_nErrFlag; // +0x4438
};

struct SqVMMinHud2
{
    u8                 m_pad00[0x60];
    SqSharedStateHud2* m_pShared; // +0x60
};

struct UtlStringHud2
{
    char* m_pMemory;     // +0x00
    s64   m_nAllocCount; // +0x08
    s64   m_nGrowSize;   // +0x10
    s64   m_nLength;     // +0x18
};

extern IIPanelHud2* g_pIPanelHud2;
extern IInputHud2* g_pInputHud2;
extern ISurfaceScreenHud* g_pSurfaceHud2;
extern HudSchemeMgr* g_pSchemeMgrHud2;
extern GlobalVarsHud2* g_pGlobalsHud2;
extern ConVarFloatHud* g_pPushIntervalCvarHud2;
extern ConVarFloatHud* g_pAudioRateCvarHud2;
extern u8* g_pDefaultHudRootHud2;
extern void* g_CockpitProxyVtblHud2;
extern EntFlagSlotHud2 g_EntFlagSlotsHud2[];
extern EntInfoHud2 g_EntInfoListHud2[];
extern u32 g_LocalViewEntHandleHud2;
extern int g_HudLogWriteIdxHud2;
extern int g_HudLogIdsHud2[1024];
extern HudLogEntryHud2 g_HudLogEntriesHud2[1024];
extern u32 g_SomBucketsHud2[4096];
extern SomNodeHud2* g_pSomNodesHud2;
extern void* g_pSomFoundEventHud2;
extern u8 g_SomStateBlobHud2[];
extern u32 g_SomChannelCountHud2;
extern u32 g_SomCurTickHud2;
extern u32 g_SomLastTickHud2;
extern u64 g_SomPollIndexHud2;
extern u32 g_SomPollSlotsHud2[8];
extern void* g_pSomDeviceHud2;
extern u8* g_pBaseModSingletonHud2;
extern void* g_TypeInfoBaseHud2;
extern void* g_TypeInfoDerivedHud2;
extern u8* g_pLoadingMgrHud2;
extern IHudPanel* g_pLoadingOtherHud2;
extern bool g_bLoadingFlagHud2;
extern int g_SqRegStateHud2;
extern u32 g_SqRegChecksumHud2;
extern u32 g_SqRegSavedChecksumHud2;
extern u64 g_SqRegListHeadHud2;
extern u32 g_SqRegSalt1Hud2;
extern u32 g_SqRegSalt2Hud2;
extern u32 g_SoundEmitTypeHud2;
extern u32 g_SoundEmitEntIdHud2;
extern float g_SoundEmitSeekHud2;

extern "C" __declspec(dllimport) int __stdcall Som_PollSlotHud2(void* ctx, u32 slot);
extern "C" __declspec(dllimport) void __stdcall Sleep(u32 ms);
extern "C" __declspec(dllimport) u32 __stdcall Som_NextSlotHud2(void* ctx);

extern CClientScriptHudElement* HudScript_FindElemHud2(void* owner, void* root, const char* name);
extern void HudError_Hud2(const char* fmt, ...);
extern void HudOpDelete_Hud2(void* p, u64 sz);
extern void PortalPush_BaseOnDataChangedHud2(void* self, int updateType);
extern void TitanCockpit_BaseEnterHud2(void* self);
extern void TitanCockpit_SetAnimFlagHud2(void* self, u16 idx, bool bFlag);
extern void* HudElem_AllocBindingHud2(void* vm, void* handler);
extern void UtlString_GrowHud2(UtlStringHud2* str, s64 delta);
extern void SliderControl_BaseEnterHud2(void* self, void* arg);
extern float HudProgressBar_CalcTimeHud2(void* self);
extern bool HudAudio_FilterHelperHud2(int a, int b);
extern void HudElem_InitSqArrayHud2(void* vm, HudTableRet* out, bool bFlag);
extern void HudElem_PushIntPairHud2(void* vm, HudTableRet* out, int a, int b);
extern double Plat_FloatTimeHud2();
extern void HudElem_CallSqBindingHud2(void* vm, void* fn, SqArgObjHud2* args, int nArgs, void* r5, void* r6);
extern void GenericConf_BaseThink1Hud2(void* self);
extern void GenericConf_BaseThink2Hud2(void* self);
extern void* Hud_RTDynamicCastHud2(void* ptr, int vfDelta, void* srcType, void* dstType, int isRef);
extern void BaseMod_ClearActiveHud2(int slot);
extern void LoadingProgress_FinishHelperHud2(void* self);
extern void HudElem_SetPosHud2(void* self, int x, int y);
extern void HudElem_SetSizeHud2(void* self, int w, int h);
extern HudAnimMgrHud2* Hud_GetAnimMgrHud2();
extern void Hud_StopAnimHud2(HudAnimMgrHud2* mgr, void* panel, u16 sym, u32 flags);
extern void HudElem_SetColorDirectHud2(void* self, Color32Hud clr);
extern void HudScriptRoot_DestroyElemHud2(void* owner, void* elem);
extern void HudScriptRoot_PurgeVecHud2(void* vec);
extern void Hud_RunAnimHud2(void* mgr, void* root, const char* name);
extern void HudElem_UnrefBindingHud2(void* table, void* binding);
extern void Sq_HandleErrorHud2(void* errObj, void* vm);
extern bool Sq_GetEntityHud2(void* vm, void** pOut);
extern void Sq_PushStringHud2(void* vm, const char* psz, int len);
extern const char* HudElem_GetStringPropHud2(void* ent);
extern const char* HudAudio_GetEntNameHud2(void* ent);
extern void CSOM_AddEventToQueueHud2(const char* name);
extern u64 HudAudio_DispatchEventHud2(int a);

struct IHudPanelMed2
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void ResetFocus78(int a) = 0; // +0x78
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0;
    virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual bool IsEnabled140() = 0; // +0x140
};

extern void* g_pHudOverlayObj2;
extern u8* g_pHudGlobalRoot2;
extern const char g_szHudStateCheck2[];
extern int Hud_CheckStr1411add80(const char* s);
extern void Hud_StateFnA(void* pObj);
extern void Hud_StateFnB(void* pObj);
extern void FS_CloseAsyncFileHud2(int hFile);
extern void HudElem_ApplyColor140982840(void* self, u32 clr);

extern "C" {

// @decomp va=0x140981850 symbol=HudElem_ApplyColorAndStopAnimHud2 status=cleaned name=HudElem_ApplyColorAndStopAnimHud2 subsys=hud_and_rui
void HudElem_ApplyColorAndStopAnimHud2(u8* self)
{
    HudElem_ApplyColor140982840(self, *(u32*)(self + 0x134));
    void* pPanel = *(void**)(self + 0x28);
    HudAnimMgrHud2* pMgr = Hud_GetAnimMgrHud2();
    Hud_StopAnimHud2(pMgr, pPanel, *(u16*)((u8*)pMgr + 0x2e4), 0xffffu);
}

// @decomp va=0x14095bc80 symbol=HudState_DispatchHud2 status=cleaned name=HudState_DispatchHud2 subsys=hud_and_rui
void HudState_DispatchHud2(u8* self)
{
    if (*(int*)(self + 4) == 1 && Hud_CheckStr1411add80(g_szHudStateCheck2) == 0)
    {
        Hud_StateFnA(g_pHudOverlayObj2);
        return;
    }
    Hud_StateFnB(g_pHudOverlayObj2);
}

// @decomp va=0x140958b40 symbol=HudAsyncReader_CloseHud2 status=cleaned name=HudAsyncReader_CloseHud2 subsys=hud_and_rui
void HudAsyncReader_CloseHud2(u8* self)
{
    *(u64*)(self + 0x00) = 0;
    self[0x08] = 0;
    FS_CloseAsyncFileHud2(*(int*)(self + 0x48));
    *(int*)(self + 0x48) = -1;
    *(u64*)(self + 0x50) = 0;
    *(u64*)(self + 0x60) = 0;
}

// @decomp va=0x1409871b0 symbol=HudElem_ResetFocusIfEnabledHud2 status=cleaned name=HudElem_ResetFocusIfEnabledHud2 subsys=hud_and_rui
bool HudElem_ResetFocusIfEnabledHud2(u8* self)
{
    if (!(*(IHudPanelMed2**)(self + 0x28))->IsEnabled140())
        return false;
    (*(IHudPanelMed2**)(self + 0x28))->ResetFocus78(0);
    return true;
}

} // extern "C"

extern "C" {

#pragma float_control(precise, on, push)
// @decomp va=0x140969640 symbol=CockpitLights_SetIntensityHud2 status=cleaned name=CockpitLights_SetIntensityHud2 subsys=hud_and_rui
void CockpitLights_SetIntensityHud2(u8* self, float flVal)
{
    if (0.0f > flVal || flVal > 1.0f)
    {
        HudError_Hud2("Self illum scale (%f) needs to be between 0 and 1.\n", (double)flVal);
        return;
    }
    (*(ICockpitMatHud2**)(self + 0x20))->SetFloatParam3b8(*(u16*)(self + 8), flVal);
}
#pragma float_control(pop)

// @decomp va=0x14095b420 symbol=SOM_FindEventByHashHud2 status=cleaned name=SOM_FindEventByHashHud2 subsys=hud_and_rui
void SOM_FindEventByHashHud2(u64 hash)
{
    SomNodeHud2* pNodes = g_pSomNodesHud2;
    u32 idx = g_SomBucketsHud2[hash & 0xfffu];
    SomNodeHud2* pNode = &pNodes[idx];
    while (pNode->m_uHash != hash)
    {
        u32 next = pNode->m_nNext;
        if (!next)
        {
            g_pSomFoundEventHud2 = (void*)2;
            return;
        }
        pNode = &pNodes[next];
    }
    g_pSomFoundEventHud2 = &pNode->m_uHash;
}

// @decomp va=0x140944fe0 symbol=BaseModUI_ClearActivePanelHud2 status=cleaned name=BaseModUI_ClearActivePanelHud2 subsys=hud_and_rui
void BaseModUI_ClearActivePanelHud2(u8* self)
{
    if (g_pBaseModSingletonHud2)
    {
        void* pActive = Hud_RTDynamicCastHud2(*(void**)(g_pBaseModSingletonHud2 + 0x2d8), 0, &g_TypeInfoBaseHud2, &g_TypeInfoDerivedHud2, 0);
        if (pActive && pActive == self)
        {
            BaseMod_ClearActiveHud2(0);
            self[0x485] = 0;
            return;
        }
    }
    if (self[0x484])
    {
        self[0x484] = 0;
    }
    self[0x485] = 0;
}

#pragma float_control(precise, on, push)
// @decomp va=0x140980790 symbol=HudElem_AnimSetAlphaHud2 status=cleaned name=HudElem_AnimSetAlphaHud2 subsys=hud_and_rui
void HudElem_AnimSetAlphaHud2(CClientScriptHudElement* self, float a, float b, float c, float d)
{
    u32 flags = self->m_nAnimFlags;
    *(float*)((u8*)self + 0xdc) = d;
    *(float*)((u8*)self + 0xc0) = a;
    *(float*)((u8*)self + 0xc4) = b;
    *(float*)((u8*)self + 0xd8) = c;
    if (1.0f > a)
    {
        if (!flags)
        {
            HudElem_RegisterForAnim(self->m_pOwner, self);
            flags = self->m_nAnimFlags;
        }
        self->m_nAnimFlags = flags | 2;
    }
    else
    {
        self->m_nAnimFlags = flags & ~2u;
    }
}
#pragma float_control(pop)

// @decomp va=0x14097cde0 symbol=HudScriptRoot_DestroyHud2 status=cleaned name=HudScriptRoot_DestroyHud2 subsys=hud_and_rui
void* HudScriptRoot_DestroyHud2(u8* self)
{
    int count = *(int*)(self + 0xfa18);
    while (count != 0)
    {
        HudScriptRoot_DestroyElemHud2(self, *(void**)(self + (s64)count * 8 + 0x10));
        count = *(int*)(self + 0xfa18);
    }
    *(int*)(self + 0xfa48) = 0;
    HudScriptRoot_PurgeVecHud2(self + 0xfa30);
    HudScriptRoot_PurgeVecHud2(self + 0xfa30);
    HudOpDelete_Hud2(self, 0xfa50);
    return self;
}

// @decomp va=0x1409827a0 symbol=HudElem_SetBgColorRGBAHud2 status=cleaned name=HudElem_SetBgColorRGBAHud2 subsys=hud_and_rui
void HudElem_SetBgColorRGBAHud2(CClientScriptHudElement* self, u8 r, u8 g, u8 b, u8 a)
{
    Color32Hud clr = { r, g, b, a };
    HudPanelData* p = self->m_pPanel;
    HudAnimMgrHud2* pMgr = Hud_GetAnimMgrHud2();
    Hud_StopAnimHud2(pMgr, p, pMgr->m_wBgSym, 0xffffu);
    if (self->m_pPanel->IsImagePanel())
    {
        *(Color32Hud*)((u8*)self->m_pPanel + 0x2a8) = clr;
    }
    else
    {
        self->m_pPanel->SetBgColor(clr);
    }
}

} // extern "C"
