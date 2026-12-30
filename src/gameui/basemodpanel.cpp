#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "mathlib/vector.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine GameUI, CRunGameEngine, URLButton, VControlsListPanel,
// BaseModUI panels, loading progress, player list, and slider controls
// ---------------------------------------------------------------------------

class IVGuiLocalizeBM
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0;
    virtual bool AddFile(const char* fileName, const char* pPathID) = 0; // +0x48
};

class IVGuiSurfaceBM
{
public:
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
    virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void RestrictPaintToSinglePanel(bool bRestrict) = 0; // +0x250
};

class IEngineClientBM
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0;
    virtual void ClientCmd_Unrestricted(const char* szCmdString) = 0; // +0xb8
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
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0;
    virtual const char* GetLevelName() = 0; // +0x690
    virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0;
    virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0;
    virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0;
    virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0;
    virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0;
    virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0;
    virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void vf778() = 0; virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0;
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0;
    virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0;
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0;
    virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0;
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual int GetAppID() = 0; // +0x8b8
};

class ISchemeBM
{
public:
    virtual void vf00() = 0;
    virtual const char* GetResourceString(const char* stringName) = 0; // +0x08
};

class IKeyValuesSystemBM
{
public:
    virtual void vf00() = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0; // +0x08
};

class CVGuiPanelBM
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void Repaint() = 0;    // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0;
    virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetVisible(bool state) = 0; // +0x130
    virtual bool IsVisible() = 0;            // +0x138
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual bool IsEnabled() = 0;            // +0x1f8
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32 color) = 0; // +0x210
    virtual void SetFgColor(Color32 color) = 0; // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0; // +0x240
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0;
    virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0;
    virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void OnKeyCodeTyped(int keyCode) = 0; // +0x400
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0;
    virtual void SetPaintBackgroundEnabled(bool bState) = 0; // +0x470
    virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0;
    virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0;
    virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0;
    virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0;
    virtual void NavigateFrom() = 0; // +0x5d8
    virtual void NavigateTo() = 0;   // +0x5e0
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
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
    virtual void SetScrollBarValue(int value) = 0; // +0x778
    virtual int GetScrollBarValue() = 0;           // +0x780
    virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0;
    virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0;
    virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0;
    virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void OnTransitionComplete() = 0; // +0x838
    virtual int GetSelectedItem() = 0;       // +0x840
    virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual bool SelectPanelItem(u16 index, int mode, bool bA, bool bB, bool bC) = 0; // +0x868
    virtual void vf870() = 0; virtual void vf878() = 0;
    virtual bool IsItemSelected(int item) = 0; // +0x880
    virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0;
    virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0;
    virtual void SetArmed(bool state) = 0; // +0x8c8
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void SetDepressed(bool state) = 0; // +0x8f0
    virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0;
    virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void FireActionSignal() = 0;       // +0x930
    virtual void vf938() = 0;
    virtual Color32 GetButtonFgColor() = 0;    // +0x940
    virtual Color32 GetButtonBgColor() = 0;    // +0x948
    virtual void SetCommand(void* pKeyValues) = 0; // +0x950
};

struct CGameUIObj
{
    void* vftable;
    u8 pad08[0x08];
    u8 m_nStateFlags; // +0x10
    u8 pad11[0x03];
    int m_nActiveState; // +0x14
};

struct CLoadingDetenteData
{
    char m_szTitle[0x100];    // +0x000
    char m_szSubtitle[0x100]; // +0x100
    u8 pad200[0x200];
    int m_nState400;          // +0x400
    bool m_bActive404;        // +0x404
    bool m_bHasDetente405;    // +0x405
    bool m_bBlocking406;      // +0x406
};

struct CSpinnerObj
{
    u8 pad00[0x2b4];
    bool m_bDirty; // +0x2b4
    u8 pad2b5[0x03];
    int m_nFrame;  // +0x2b8
};

class CLoadingProgressObj : public CVGuiPanelBM
{
public:
    u8 pad08[0x750];
    CSpinnerObj* m_pSpinner; // +0x758
    u8 pad760[0x0e];
    bool m_bSpinnerEnabled;  // +0x76e
    u8 pad76f;
    float m_flProgress;      // +0x770
    float m_flLastSpinTime;  // +0x774
    u8 pad778[0x20];
    int m_nNumProgressSteps; // +0x798
    u8 pad79c[0x10];
    int m_nCurrentStep;      // +0x7ac
};

struct ConVarIntBM
{
    u8 pad00[0x6c];
    int m_nValue; // +0x6c
};

struct CGridButtonListPanelObj
{
    u8 pad00[0x338];
    float m_flMaxScrollVel;     // +0x338
    u8 pad33c[0x04];
    float m_flJoystickDeadZone; // +0x340
};

class CURLButtonObj : public CVGuiPanelBM
{
public:
    u8 pad08[0x316];
    union
    {
        u16 m_uButtonFlags; // +0x31e
        struct
        {
            u8 m_bFlag0 : 1;
            u8 m_bFlag1 : 1;
            u8 m_bFlag2 : 1;
            u8 m_bSelected : 1;
            u8 m_bDefault : 1;
            u8 m_bStayArmed : 1;
        };
    };
    u32 m_uMouseClickMask; // +0x320
};

class CPlayerListObj : public CVGuiPanelBM
{
public:
    u8 pad08[0x2e0];
    void** m_ppItems;          // +0x2e8
    u8 pad2f0[0x10];
    int m_nItemCount;          // +0x300
    u8 pad304[0x94];
    CVGuiPanelBM* m_pScrollBar;// +0x398
    CVGuiPanelBM* m_pArrowUp;  // +0x3a0
    CVGuiPanelBM* m_pArrowDown;// +0x3a8
};

extern "C" {
extern void* g_IGameUIVftable;
extern IVGuiLocalizeBM* g_pVGuiLocalizeBM;
extern IVGuiSurfaceBM* g_pVGuiSurfaceBM;
extern IEngineClientBM* g_pEngineClientBM;
extern CVGuiPanelBM* g_pBaseModPanelBM;
extern int g_nLastGameAppID;
extern CLoadingDetenteData* g_pLoadingDetente;
extern CLoadingDetenteData* g_pLoadingTransitionState;
extern bool g_bLoadingTransitionPending;
extern ConVarIntBM* g_pCvarAllowProgressDecrease;
extern CVGuiPanelBM* g_pActiveSliderPopup;
extern u8 g_KeyValuesSystemBM[];
extern const char g_szURLButtonBaseDesc[];
extern const char g_szURLButtonFmt[];
extern char g_szURLButtonScratchA[0x400];
extern char g_szURLButtonScratchB[0x400];
extern void (*g_pfnSteamInitCallback)(int);

void* PanelFactory_GetRegistry();
void* PanelFactory_FindOrCreate(void* pRegistry, const char* pszClassName);
void BaseModPanel_OnGameUIActivated(CVGuiPanelBM* pPanel);
void SafeStrCopyBM(char* dst, const char* src, int maxLen);
void Label_PaintBackgroundBM(CVGuiPanelBM* self);
void* KeyValues_InitCommand(void* pMem, const char* pszName, const char* pszKey, const char* pszVal);
void V_snprintfBM(char* dst, int maxLen, const char* fmt, ...);
void Panel_ApplySchemeSettings(void* self, ISchemeBM* pScheme);
double AtofBM(const char* str);
void LoadingProgress_StopWork(CLoadingProgressObj* self);
double Plat_FloatTimeBM();
void LoadingProgress_TickSpinner(CLoadingProgressObj* self);
void SliderPopup_Close(CVGuiPanelBM* pPopup, int nMode);
void SliderControl_CancelDrag(CVGuiPanelBM* self, int nMode);
void BasePanel_NavigateFrom(CVGuiPanelBM* self);
}

// @decomp va=0x1409225a0 symbol=CCvarSlider_GetClassName status=cleaned name=CCvarSlider::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCvarSlider_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "CCvarSlider");
}

// @decomp va=0x1409231d0 symbol=IGameUI_ScalarDeletingDtor status=cleaned name=IGameUI::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* IGameUI_ScalarDeletingDtor(void** self, u32 flags)
{
    *self = &g_IGameUIVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x1409233d0 symbol=CCvarToggleCheckButton_GetClassName status=cleaned name=CCvarToggleCheckButton::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCvarToggleCheckButton_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "CCvarToggleCheckButton");
}

// @decomp va=0x140923a10 symbol=CGameUI_ScalarDeletingDtor status=cleaned name=CGameUI::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* CGameUI_ScalarDeletingDtor(void** self, u32 flags)
{
    *self = &g_IGameUIVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x1a0);
    }
    return self;
}

// @decomp va=0x140923d70 symbol=CGameUI_Start status=cleaned name=CGameUI::Start subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_Start(CGameUIObj* self)
{
    g_pVGuiLocalizeBM->AddFile("Resource/vgui_%language%.txt", nullptr);
    g_pfnSteamInitCallback(0);
    self->m_nStateFlags |= 1;
    self->m_nActiveState = 1;
}

// @decomp va=0x140924be0 symbol=CGameUI_SetLoadingProgressDetente status=cleaned name=CGameUI::SetLoadingProgressDetente subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_SetLoadingProgressDetente(void* self, const char* pszTitle, const char* pszSubtitle)
{
    (void)self;
    CLoadingDetenteData* pData = g_pLoadingDetente;
    SafeStrCopyBM(pData->m_szTitle, pszTitle, 0x100);
    SafeStrCopyBM(pData->m_szSubtitle, pszSubtitle, 0x100);
    pData->m_bHasDetente405 = true;
}

// @decomp va=0x1409251b0 symbol=CRunGameEngine_AddTextCommand status=cleaned name=CRunGameEngine::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CRunGameEngine_AddTextCommand(void* self, const char* pszCmd)
{
    (void)self;
    g_pEngineClientBM->ClientCmd_Unrestricted(pszCmd);
    return true;
}

// @decomp va=0x140925300 symbol=URLButton_GetClassName status=cleaned name=vgui::URLButton::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* URLButton_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "URLButton");
}

// @decomp va=0x140925930 symbol=URLButton_SetDefaultButton status=cleaned name=vgui::URLButton::vfunc_288 subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_SetDefaultButton(CURLButtonObj* self, bool bDefault)
{
    u16 uFlags = self->m_uButtonFlags;
    if (bDefault)
    {
        self->m_uButtonFlags = uFlags | 0x10;
    }
    else
    {
        self->m_uButtonFlags = uFlags & static_cast<u16>(~0x10);
    }
}

// @decomp va=0x1409259f0 symbol=URLButton_DoClick status=cleaned name=vgui::URLButton::vfunc_290 subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_DoClick(CVGuiPanelBM* self)
{
    self->SetDepressed(true);
    self->FireActionSignal();
    self->SetDepressed(false);
}

// @decomp va=0x140925b00 symbol=URLButton_PaintBackground status=cleaned name=vgui::URLButton::vfunc_139 subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_PaintBackground(CVGuiPanelBM* self)
{
    self->SetFgColor(self->GetButtonFgColor());
    self->SetBgColor(self->GetButtonBgColor());
    Label_PaintBackgroundBM(self);
}

// @decomp va=0x140925c20 symbol=URLButton_SetMouseClickEnabled status=cleaned name=vgui::URLButton::vfunc_292 subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_SetMouseClickEnabled(CURLButtonObj* self, int nMouseCode, bool bEnabled)
{
    if (bEnabled)
    {
        self->m_uMouseClickMask |= (1u << (nMouseCode + 1));
    }
    else
    {
        self->m_uMouseClickMask &= ~(1u << (nMouseCode + 1));
    }
}

// @decomp va=0x140925c50 symbol=URLButton_SetCommandString status=cleaned name=vgui::URLButton::vfunc_299 subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_SetCommandString(CVGuiPanelBM* self, const char* pszCommand)
{
    void* pMem = reinterpret_cast<IKeyValuesSystemBM*>(g_KeyValuesSystemBM)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_InitCommand(pMem, "Command", "command", pszCommand) : nullptr;
    self->SetCommand(pKV);
}

// @decomp va=0x140926120 symbol=URLButton_GetDescription status=cleaned name=vgui::URLButton::vfunc_97 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* URLButton_GetDescription(void* self)
{
    (void)self;
    V_snprintfBM(g_szURLButtonScratchA, 0x400, g_szURLButtonFmt, g_szURLButtonBaseDesc);
    V_snprintfBM(g_szURLButtonScratchB, 0x400, "%s, string command, int default", g_szURLButtonScratchA);
    return g_szURLButtonScratchB;
}

// @decomp va=0x140926170 symbol=URLButton_OnCursorEntered status=cleaned name=vgui::URLButton::vfunc_108 subsys=client_entities
extern "C" DECOMP_NOINLINE void URLButton_OnCursorEntered(CVGuiPanelBM* self)
{
    if (self->IsEnabled())
    {
        self->SetArmed(true);
    }
}

// @decomp va=0x1409268b0 symbol=VControlsListPanel_OnMouseDoublePressed status=cleaned name=VControlsListPanel::vfunc_111 subsys=client_entities
extern "C" DECOMP_NOINLINE void VControlsListPanel_OnMouseDoublePressed(CVGuiPanelBM* self)
{
    if (self->IsItemSelected(self->GetSelectedItem()))
    {
        self->OnKeyCodeTyped(0x40);
    }
}

// @decomp va=0x1409269f0 symbol=CBaseModPanel_GetClassName status=cleaned name=BaseModUI::CBaseModPanel::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CBaseModPanel_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "CBaseModPanel");
}

// @decomp va=0x140926b00 symbol=CBaseModFrame_GetClassName status=cleaned name=BaseModUI::CBaseModFrame::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CBaseModFrame_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "CBaseModFrame");
}

// @decomp va=0x140926c50 symbol=BaseModHybridButton_GetClassName status=cleaned name=BaseModUI::BaseModHybridButton::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* BaseModHybridButton_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "BaseModHybridButton");
}

// @decomp va=0x140926d70 symbol=CBaseModFooterPanel_GetClassName status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CBaseModFooterPanel_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "CBaseModFooterPanel");
}

// @decomp va=0x140926e80 symbol=GenericConfirmation_GetClassName status=cleaned name=BaseModUI::GenericConfirmation::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GenericConfirmation_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "GenericConfirmation");
}

// @decomp va=0x140926f90 symbol=GenericPanelList_GetClassName status=cleaned name=BaseModUI::GenericPanelList::vfunc_35 subsys=client_entities
extern "C" DECOMP_NOINLINE void* GenericPanelList_GetClassName(void* self)
{
    (void)self;
    return PanelFactory_FindOrCreate(PanelFactory_GetRegistry(), "GenericPanelList");
}

// @decomp va=0x14092fcb0 symbol=GridButtonListPanel_ApplySchemeSettings status=cleaned name=GridButtonListPanel::ApplySchemeSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButtonListPanel_ApplySchemeSettings(CGridButtonListPanelObj* self, ISchemeBM* pScheme)
{
    Panel_ApplySchemeSettings(self, pScheme);
    self->m_flJoystickDeadZone = static_cast<float>(AtofBM(pScheme->GetResourceString("GridButtonListPanel.JoystickDeadZone")));
    self->m_flMaxScrollVel = static_cast<float>(AtofBM(pScheme->GetResourceString("GridButtonListPanel.MaxScrollVel")));
}

// @decomp va=0x1409440a0 symbol=CPlayerList_AreScrollArrowsVisible status=cleaned name=CPlayerList::vfunc_274 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool CPlayerList_AreScrollArrowsVisible(CPlayerListObj* self)
{
    return self->m_pArrowUp->IsVisible() || self->m_pArrowDown->IsVisible();
}

// @decomp va=0x1409440e0 symbol=CPlayerList_OnScrollBarVisibilityChanged status=cleaned name=CPlayerList::vfunc_275 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CPlayerList_OnScrollBarVisibilityChanged(CPlayerListObj* self, bool bVisible)
{
    self->m_pScrollBar->SetVisible(bVisible);
    self->InvalidateLayout(false, false);
}

// @decomp va=0x140944110 symbol=CPlayerList_SetScrollArrowsVisible status=cleaned name=CPlayerList::vfunc_276 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CPlayerList_SetScrollArrowsVisible(CPlayerListObj* self, bool bVisible)
{
    self->m_pArrowUp->SetVisible(bVisible);
    self->m_pArrowDown->SetVisible(bVisible);
    self->InvalidateLayout(false, false);
}

// @decomp va=0x140949a90 symbol=LoadingProgress_ClearDetente status=cleaned name=sub_140949a90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void LoadingProgress_ClearDetente()
{
    CLoadingDetenteData* pData = g_pLoadingDetente;
    pData->m_bActive404 = true;
    pData->m_nState400 = 0;
    SafeStrCopyBM(pData->m_szTitle, "", 0x100);
    SafeStrCopyBM(pData->m_szSubtitle, "", 0x100);
    pData->m_bHasDetente405 = false;
}

// @decomp va=0x14094f5a0 symbol=SliderControl_OnMouseReleased status=cleaned name=BaseModUI::SliderControl::vfunc_110 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_OnMouseReleased(CVGuiPanelBM* self, int nMouseCode)
{
    if (g_pActiveSliderPopup && g_pActiveSliderPopup->IsVisible())
    {
        CVGuiPanelBM* pPopup = g_pActiveSliderPopup;
        g_pActiveSliderPopup = nullptr;
        SliderPopup_Close(pPopup, 0);
    }
    if (nMouseCode == 0x6c)
    {
        SliderControl_CancelDrag(self, 0);
    }
}

// @decomp va=0x14094fc10 symbol=SliderControl_NavigateFrom status=cleaned name=BaseModUI::SliderControl::vfunc_103 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_NavigateFrom(CVGuiPanelBM* self)
{
    BasePanel_NavigateFrom(self);
    self->NavigateFrom();
}

// @decomp va=0x14094fc30 symbol=SliderControl_NavigateTo status=cleaned name=BaseModUI::SliderControl::vfunc_104 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_NavigateTo(CVGuiPanelBM* self)
{
    self->Repaint();
    self->NavigateTo();
}
