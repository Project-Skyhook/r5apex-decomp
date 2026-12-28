#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine GameUI menus, BaseModUI panels, URLButton, GridButton,
// RuiPanel, RuiScrollBar, DropDownMenu, FlyoutMenu, and CPlayerList
// ---------------------------------------------------------------------------

struct Color32
{
    u8 r, g, b, a;
};

struct CGameUIState
{
    u8 pad0[0x10];
    u8 m_nFlags; // +0x10
};

struct CBaseModPanelState
{
    void** vftable;
    u8 pad08[0x300];
    s64 m_hPanels[4]; // +0x308 ([0]=idx0, [1]=+0x310 confirm, [2]=+0x318 loading)
    u8 pad328[0x24];
    int m_nActiveUserSlot; // +0x34c
    u8 pad350[0x29];
    u8 m_bIsolatedRender;  // +0x379
};

struct CLoadingProgressPanel
{
    u8 pad0[0x98];
    u32 m_nPanelFlags; // +0x98
    u8 pad9c[0x71c];
    float m_flStartTime; // +0x7b8
};

struct CConVarFloatRef
{
    u8 pad0[0x68];
    float m_flValue; // +0x68
};

struct CKeyValuesAlloc
{
    void** vftable;
};

class IEngineClientMenu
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
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual int GetGameUIActiveState() = 0; // +0x8b8
};

class IVGuiSurfaceMenu
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0;
    virtual void DrawSetColor(Color32 col) = 0; // +0x68
    virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void DrawLine(int x0, int y0, int x1, int y1) = 0; // +0xa0
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void GetScreenSize(int& wide, int& tall) = 0; // +0x1a8
};

class IVGuiIPanelMenu
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void SetSize(void* vpanel, int wide, int tall) = 0; // +0x58
    virtual void GetSize(void* vpanel, int& wide, int& tall) = 0; // +0x60
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void MoveToFront(void* vpanel) = 0; // +0x140
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void SetCursorPriority(void* vpanel, int priority) = 0; // +0x1c8
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void* GetPanel(void* vpanel, const char* moduleName) = 0; // +0x270
};

class IVGuiSystemMenu
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void* HandleToPanel(s64 hPanel) = 0; // +0x98
};

class IVGuiInputMenu
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0;
    virtual void SetMouseCapture(void* vpanel) = 0; // +0x10
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void* GetFocus() = 0; // +0x30
};

class ISchemeMenu
{
public:
    virtual void vf00() = 0;
    virtual const char* GetResourceString(const char* stringName) = 0; // +0x08
};

class IMenuPanel
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void Repaint() = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void vf70() = 0;
    virtual void RequestFocus(int direction) = 0; // +0x78
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual bool IsVisible() = 0; // +0x138
    virtual bool IsVisibleParent() = 0; // +0x140
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0;
    virtual IMenuPanel* GetParent() = 0; // +0x170
    virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void SetParent(IMenuPanel* parent) = 0; // +0x188
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void AddActionSignalTarget(IMenuPanel* target) = 0; // +0x1b0
    virtual void vf1b8() = 0;
    virtual void PostActionSignal(void* kv) = 0; // +0x1c0
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0;
    virtual void SetEnabled(bool state) = 0; // +0x1f0
    virtual bool IsEnabled() = 0; // +0x1f8
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0; // +0x240
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void GetSize(int& wide, int& tall) = 0; // +0x288
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual Color32 GetSchemeColor(const char* keyName, Color32 defaultColor, void* pScheme) = 0; // +0x2e0
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0;
    virtual void OnCommand(const char* cmd) = 0; // +0x328
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void OnMousePressed(int code) = 0; // +0x370
    virtual void vf378() = 0;
    virtual void OnMouseReleased(int code) = 0; // +0x380
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void OnKeyCodePressed(int code) = 0; // +0x400
    virtual void OnKeyCodeTyped(int code) = 0; // +0x408
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0;
    virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual bool IsKeyBoardInputEnabled() = 0; // +0x488
    virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0;
    virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0;
    virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0;
    virtual void vf5b0() = 0;
    virtual IMenuPanel* NavigateUp() = 0; // +0x5b8
    virtual IMenuPanel* NavigateDown() = 0; // +0x5c0
    virtual IMenuPanel* NavigateLeft() = 0; // +0x5c8
    virtual IMenuPanel* NavigateRight() = 0; // +0x5d0
    virtual void NavigateTo() = 0; // +0x5d8
    virtual void NavigateFrom() = 0; // +0x5e0
    virtual void NavigateToChild(IMenuPanel* child) = 0; // +0x5e8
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
    virtual void vf770() = 0;
    virtual void SetScrollValue(int val) = 0; // +0x778
    virtual int GetScrollValue() = 0; // +0x780
    virtual bool IsVertical() = 0; // +0x788
    virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0;
    virtual void UpdateSlider() = 0; // +0x7c8
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual bool SelectItem(u16 idx, int unk1, bool b1, bool b2, bool b3) = 0; // +0x868
    virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0;
    virtual void SetDepressed(bool state) = 0; // +0x8c8
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0;
    virtual void RecalculateDepressedState() = 0; // +0x8e8
    virtual void SetSelected(bool state) = 0; // +0x8f0
    virtual bool IsSelected() = 0; // +0x8f8
    virtual void vf900() = 0;
    virtual bool IsArmed() = 0; // +0x908
    virtual void DoClick() = 0; // +0x910
    virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0; virtual void vf930() = 0;
    virtual void vf938() = 0;
    virtual Color32 GetButtonFgColor() = 0; // +0x940
    virtual void vf948() = 0; virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0;
    virtual void vf968() = 0; virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0;
    virtual void vf988() = 0; virtual void vf990() = 0; virtual void vf998() = 0; virtual void vf9a0() = 0;
    virtual void SetRuiState(int state, bool val) = 0; // +0x9a8
    virtual void vf9b0() = 0; virtual void vf9b8() = 0; virtual void vf9c0() = 0; virtual void vf9c8() = 0;
    virtual void vf9d0() = 0; virtual void vf9d8() = 0; virtual void vf9e0() = 0;
    virtual void OnVirtualCommand(const char* cmd) = 0; // +0x9e8
};

struct CURLButton : public IMenuPanel
{
    u8 pad08[0x316];
    u16 m_nButtonFlags; // +0x31e
    u8 pad320[0x08];
    void* m_pActionMessage; // +0x328
    int m_nActivationType;  // +0x330
    Color32 m_TextColor;    // +0x334
    Color32 m_BgColor;      // +0x338
    bool m_bSelectionStateSaved; // +0x33c
};

struct CBaseModFramePanel : public IMenuPanel
{
    u8 pad08[0x3b0];
    IMenuPanel* m_pNavBack; // +0x3b8
    u8 pad3c0[0x58];
    int m_nWindowType;      // +0x418
    u8 pad41c[0x3c];
    int m_nCustomPaint;     // +0x458
    u8 pad45c[0x28c];
    void* m_pScriptObj;     // +0x6e8
    u8 pad6f0[0x24];
    int m_nFooterMode;      // +0x714
    u8 pad718[0x74];
    u8 m_bNeedsMoveToFront; // +0x78c
};

struct CGridButtonPanel : public IMenuPanel
{
    u8 pad08[0x6c8];
    u8 m_RuiData[0xa8]; // +0x6d0
    int m_nItemID;      // +0x778
    u8 m_bIgnoreNav;    // +0x77c
};

struct CGridButtonListPanel : public IMenuPanel
{
    u8 pad08[0x2f0];
    IMenuPanel* m_pContainer; // +0x2f8
    IMenuPanel* m_pScrollBar; // +0x300
    u8 pad308[0x0c];
    int m_nColumns;           // +0x314
    int m_nItemHeight;        // +0x318
    u8 pad31c[0x0c];
    int m_nItemSpacing;       // +0x328
    int m_nColumnsPerRow;     // +0x32c
};

struct CRuiPanel : public IMenuPanel
{
    u8 pad08[0x278];
    u8 m_RuiData[0x80]; // +0x280
};

struct CRuiScrollBar : public IMenuPanel
{
    u8 pad08[0x278];
    IMenuPanel* m_pSlider; // +0x280
};

struct CDropDownMenuPanel : public IMenuPanel
{
    u8 pad08[0x2d0];
    IMenuPanel* m_pCurrentFlyout; // +0x2d8
    u8 pad2e0[0x22c];
    u8 m_bSendDirectToParent;     // +0x50c
};

struct CPlayerListPanel : public IMenuPanel
{
    u8 pad08[0x2e0];
    void** m_pItems; // +0x2e8
    u8 pad2f0[0x10];
    int m_nItemCount; // +0x300
    u8 pad304[0xbc];
    u16 m_nSelectedIndex; // +0x3c0
};

struct CFlyoutMenuPanel : public IMenuPanel
{
    u8 pad08[0x2d0];
    IMenuPanel* m_pListener; // +0x2d8
};

struct CGlobalInputTarget
{
    void** vftable;
};

extern IEngineClientMenu* g_pEngineClientMenu;
extern int g_nGameUIActiveState;
extern CBaseModPanelState* g_pBaseModPanel;
extern IVGuiSurfaceMenu* g_pVGuiSurfaceMenu;
extern IVGuiIPanelMenu* g_pVGuiIPanelMenu;
extern IVGuiSystemMenu* g_pVGuiSystemMenu;
extern IVGuiInputMenu* g_pVGuiInputMenu;
extern const char g_szGameUIVGuiModule[];
extern CConVarFloatRef* g_pCvarIsolatedRenderTime;
extern CFlyoutMenuPanel* g_pActiveFlyoutMenu;
extern CGlobalInputTarget g_GlobalMenuInput;
extern CKeyValuesAlloc g_KeyValuesSystemMenu;
extern int g_nFlyoutMenuCloseReason;

extern void BaseModPanel_OnGameUIActivated(CBaseModPanelState* pPanel);
extern void GameUI_PreRunFrame();
extern void BaseModPanel_RunFrame(CBaseModPanelState* pPanel);
extern void LoadingProgress_Reinit(CLoadingProgressPanel* pPanel);
extern void LoadingProgress_PreTransition();
extern void LoadingProgress_TransitionToMainMenu(void* pPanel);
extern double Plat_FloatTime();
extern int BaseModPanel_GetActiveWindowType(CBaseModPanelState* pPanel);

extern void* VGui_GetBaseMessageMap();
extern void* VGui_FindOrCreateMessageMap(void* pBase, const char* pszClassName);
extern void* VGui_GetBaseAnimMap();
extern void* VGui_FindOrCreateAnimMap(void* pBase, const char* pszClassName);

extern void Label_Paint(void* pLabel);
extern void Label_ApplySchemeSettings(void* pLabel, void* pScheme);
extern void Panel_OnKeyCodePressed(void* pPanel, int code);
extern void Panel_OnKeyCodeTyped(void* pPanel, int code);
extern void Panel_OnMousePressed(void* pPanel, int code);
extern void Panel_OnThink(void* pPanel);
extern void Panel_PaintBackground(void* pPanel);
extern void BaseModFrame_CustomPaint(void* pFrame);
extern void FlyoutMenu_Close(void* pFlyout);
extern void FlyoutMenu_CloseWithListener(void* pFlyout, IMenuPanel* pListener);
extern int Input_TranslateKeyCode(int code, int slot);
extern const char* BaseModFrame_GetScriptContext();
extern void BaseModFrame_UpdateScriptContext(void* pFrame, const char* pszCtx);

extern void RuiButton_OnMousePressed(void* pBtn, int code);
extern void* KeyValues_ConstructInt(void* pMem, const char* pszName, const char* pszKey, int val);
extern void Panel_PerformLayout(void* pPanel);
extern void GridButtonList_UpdateLayout(void* pList);
extern void Panel_ApplySettings(void* pPanel, void* pKV);
extern void RuiPanel_ApplyRuiSettings(void* pRuiData, void* pPanel, void* pKV);
extern void Panel_ApplySchemeSettings(void* pPanel, void* pScheme);
extern int V_atoi_Menu(const char* str);
extern void BaseModHybridButton_SetRuiState(void* pBtn, int state, bool val);
extern void Rui_SetButtonState(void* pRuiData, void* pBtn, int state, bool val);
extern void Panel_SetBounds(void* pPanel, int x, int y, int w, int h);
extern void Panel_PerformLayoutBase(void* pPanel);
extern void Panel_NavigateTo(void* pPanel);
extern void Panel_NavigateFrom(void* pPanel);
extern void Panel_NavigateToChild(void* pPanel, IMenuPanel* pChild);
extern void Panel_SetEnabled(void* pPanel, bool bEnabled);
extern void Panel_OnCommand(void* pPanel, const char* pszCmd);
extern int V_stricmp_Menu(const char* s1, const char* s2);

extern "C" {

// ===========================================================================
// vgui::URLButton
// ===========================================================================

// @decomp va=0x140925970 symbol=URLButton_SetSelected status=cleaned name=vgui::URLButton::vfunc_281 subsys=client_entities
void URLButton_SetSelected(CURLButton* self, bool state)
{
    if ((bool)(self->m_nButtonFlags & 1) != state)
    {
        u16& flags = self->m_nButtonFlags;
        static_cast<volatile u16&>(flags) = state ? flags | 1 : flags & 0xfffe;
        self->RecalculateDepressedState();
        self->InvalidateLayout(false, false);
    }
}

// ===========================================================================
// GridButton / GridButtonListPanel / RuiPanel / RuiScrollBar
// ===========================================================================

// @decomp va=0x140930170 symbol=GridButtonListPanel_PerformLayout status=cleaned name=GridButtonListPanel::vfunc_139 subsys=client_entities
void GridButtonListPanel_PerformLayout(CGridButtonListPanel* self)
{
    Panel_PerformLayout(self);
    self->m_nColumnsPerRow = self->m_nColumns;
    GridButtonList_UpdateLayout(self);
}

// @decomp va=0x140938b10 symbol=RuiPanel_ApplySettings status=cleaned name=RuiPanel::vfunc_95 subsys=client_entities
void RuiPanel_ApplySettings(CRuiPanel* self, void* pKV)
{
    Panel_ApplySettings(self, pKV);
    RuiPanel_ApplyRuiSettings(self->m_RuiData, self, pKV);
}

// @decomp va=0x1409390b0 symbol=GridButton_SetRuiState status=cleaned name=GridButton::vfunc_309 subsys=client_entities
void GridButton_SetRuiState(CGridButtonPanel* self, int state, bool val)
{
    BaseModHybridButton_SetRuiState(self, state, val);
    Rui_SetButtonState(self->m_RuiData, self, state, val);
}

// @decomp va=0x140939850 symbol=RuiScrollBar_SetSlider status=cleaned name=vgui::RuiScrollBar::vfunc_247 subsys=client_entities
void RuiScrollBar_SetSlider(CRuiScrollBar* self, IMenuPanel* pSlider)
{
    if (self->m_pSlider)
        self->m_pSlider->SetParent(nullptr);
    self->m_pSlider = pSlider;
    pSlider->AddActionSignalTarget(self);
    self->m_pSlider->SetParent(self);
    self->UpdateSlider();
}

// @decomp va=0x1409398c0 symbol=RuiScrollBar_InvalidateAll status=cleaned name=vgui::RuiScrollBar::vfunc_11 subsys=client_entities
void RuiScrollBar_InvalidateAll(CRuiScrollBar* self)
{
    self->InvalidateLayout(false, false);
    self->m_pSlider->InvalidateLayout(false, false);
}

// ===========================================================================
// DropDownMenu / FlyoutMenu / CBaseModFooterPanel / GenericConfirmation
// ===========================================================================

// @decomp va=0x14093aa50 symbol=DropDownMenu_NavigateTo status=cleaned name=BaseModUI::DropDownMenu::vfunc_187 subsys=client_entities
void DropDownMenu_NavigateTo(CDropDownMenuPanel* self)
{
    Panel_NavigateTo(self);
    if (self->m_pCurrentFlyout)
        self->m_pCurrentFlyout->NavigateTo();
}

// @decomp va=0x14093aa80 symbol=DropDownMenu_NavigateFrom status=cleaned name=BaseModUI::DropDownMenu::vfunc_188 subsys=client_entities
void DropDownMenu_NavigateFrom(CDropDownMenuPanel* self)
{
    Panel_NavigateFrom(self);
    if (self->m_pCurrentFlyout)
        self->m_pCurrentFlyout->NavigateFrom();
}

// @decomp va=0x14093b010 symbol=DropDownMenu_SetEnabled status=cleaned name=BaseModUI::DropDownMenu::vfunc_62 subsys=client_entities
void DropDownMenu_SetEnabled(CDropDownMenuPanel* self, bool bEnabled)
{
    if (self->m_pCurrentFlyout)
        self->m_pCurrentFlyout->SetEnabled(bEnabled);
    Panel_SetEnabled(self, bEnabled);
}

} // extern "C"
