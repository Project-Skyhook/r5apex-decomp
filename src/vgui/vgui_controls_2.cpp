#include "tier0/platform.h"
#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine vgui_controls: Panel, Button, Label, ListPanel, Menu,
// RichTextThreadSafe, SectionedListPanel, CWin32Surface, CInputWin32
// ---------------------------------------------------------------------------

struct ColorVgui
{
    u8 r, g, b, a;
    ColorVgui() {}
    ColorVgui(u8 _r, u8 _g, u8 _b, u8 _a) : r(_r), g(_g), b(_b), a(_a) {}
};

struct ColorPodVgui
{
    u8 r, g, b, a;
};

struct PointVgui
{
    int x;
    int y;
};

struct IKeyValuesSysVgui
{
    virtual void vf00() = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0; // +0x08
    virtual void FreeKeyValuesMemory(void* pMem) = 0; // +0x10
};

struct IVGuiPanelBase
{
    virtual u64 GetVPanel() = 0; // +0x00
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void Repaint() = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void SetBgReset(int a) = 0; // +0x78
    virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void GetSize(int& w, int& h) = 0; // +0x90
    virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual u64 GetFocusPanelA8() = 0; // +0xa8
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0;
    virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0;
    virtual void SetVisible(bool bState) = 0; // +0x130
    virtual bool IsVisible() = 0; // +0x138
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual IVGuiPanelBase* GetParent() = 0; // +0x170
    virtual void vf178() = 0;
    virtual void SetParentVPanel(u64 vpanel) = 0; // +0x180
    virtual void SetParent(void* pParent) = 0; // +0x188
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void PostActionSignal1c0(void* pKV) = 0; // +0x1c0
    virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void SetEnabled(bool bState) = 0; // +0x1f0
    virtual void vf1f8() = 0;
    virtual bool IsChildPopup200() = 0; // +0x200
    virtual void vf208() = 0;
    virtual void SetBgColor(ColorPodVgui col) = 0; // +0x210
    virtual void SetFgColor(ColorVgui col) = 0; // +0x218
    virtual void SetCursor(int cursor) = 0; // +0x220
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0; // +0x240
    virtual void vf248() = 0;
    virtual void SetEditable250(bool bState) = 0; // +0x250
    virtual void vf258() = 0;
    virtual void vf260() = 0;
    virtual void SetPaintBackgroundEnabled(bool bState) = 0; // +0x268
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0;
    virtual bool IsBuildModeActive298() = 0; // +0x298
    virtual bool IsBuildModeEditable2a0() = 0; // +0x2a0
    virtual void vf2a8() = 0;
    virtual void MarkForDeletion() = 0; // +0x2b0
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual ColorVgui GetSchemeColor(const char* keyName, void* pScheme) = 0; // +0x2e8
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void ApplyUserConfigSettings(void* pKV) = 0; // +0x318
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0;
    virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void OnPerformLayoutDone350() = 0; // +0x350
    virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void OnCursorEntered368() = 0; // +0x368
    virtual void OnKeyCodePressed(int code) = 0; // +0x370
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void OnKeyCodeTyped(int code) = 0; // +0x408
    virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void OnMouseExited420() = 0; // +0x420
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void PerformLayout() = 0; // +0x458
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0;
    virtual void vf478() = 0;
    virtual bool IsMouseInputEnabled480() = 0; // +0x480
    virtual void vf488() = 0;
    virtual void vf490() = 0;
    virtual void Forward498(u64 a, u64 b, u64 c, int d, int e, float f, bool g, bool h) = 0; // +0x498
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void* GetDragDropTarget() = 0; // +0x570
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
    virtual void OnDragDropReset(int a, int b, int c) = 0; // +0x680
    virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void Forward6a0(void* a, void* b) = 0; // +0x6a0
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0;
    virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0;
    virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void SetScrollValue(int val) = 0; // +0x778
    virtual int GetScrollValue() = 0; // +0x780
    virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual int GetRangeWindow7a0() = 0; // +0x7a0
    virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0;
    virtual int ConvertSliderVal7c8(int a, int b) = 0; // +0x7c8
    virtual void GetLocalized7d0(void* key, char* buf, int maxLen, void* kv) = 0; // +0x7d0
    virtual void vf7d8() = 0; virtual void vf7e0() = 0;
    virtual void vf7e8() = 0;
    virtual void SetSectionProp7f0(int val) = 0; // +0x7f0
    virtual void SortByCol7f8(int col, int val) = 0; // +0x7f8
    virtual void vf800() = 0;
    virtual void ResetText808() = 0; // +0x808
    virtual void vf810() = 0;
    virtual void AddTextImage818(int a, int b) = 0; // +0x818
    virtual void vf820() = 0;
    virtual void AddImage828(int idx, void* pImg, int offset) = 0; // +0x828
    virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void ClearImages848() = 0; // +0x848
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0;
    virtual void SetTitleBarBtnA8a0(bool bVis) = 0; // +0x8a0
    virtual void SetTitleBarBtnB8a8(bool bVis) = 0; // +0x8a8
    virtual void SetTitleBarBtnC8b0(bool bVis) = 0; // +0x8b0
    virtual void vf8b8() = 0;
    virtual void SetTitleBarBtnD8c0(bool bVis) = 0; // +0x8c0
    virtual void SetComboState8c8(int v) = 0; // +0x8c8
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0;
    virtual void vf8e8() = 0;
    virtual bool IsMenuOpen8f0() = 0; // +0x8f0
    virtual bool IsSelected8f8() = 0; // +0x8f8
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0;
    virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0;
    virtual void OnGripEnd948() = 0; // +0x948
    virtual void OnClose950() = 0; // +0x950
    virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0;
    virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0;
    virtual void vf988() = 0; virtual void vf990() = 0; virtual void vf998() = 0;
    virtual float GetRowsPerPage9a0() = 0; // +0x9a0
    virtual void* CreateSettings9a8() = 0; // +0x9a8
    virtual ColorVgui GetButtonFgColor9b0() = 0; // +0x9b0
    virtual void vf9b8() = 0; virtual void vf9c0() = 0; virtual void vf9c8() = 0;
    virtual void vf9d0() = 0;
    virtual void SetCommandKV9d8(void* pKV) = 0; // +0x9d8
    virtual void vf9e0() = 0;
    virtual void vf9e8() = 0; virtual void vf9f0() = 0; virtual void vf9f8() = 0;
    virtual void vfa00() = 0;
    virtual void PositionMenuA08() = 0; // +0xa08
    virtual void vfa10() = 0; virtual void vfa18() = 0;
    virtual void SetMenuButtonA20(void* pBtn) = 0; // +0xa20
    virtual void vfa28() = 0; virtual void vfa30() = 0; virtual void vfa38() = 0;
    virtual void vfa40() = 0; virtual void vfa48() = 0; virtual void vfa50() = 0;
    virtual void OnMenuHiddenA58(void* pMenu) = 0; // +0xa58
    virtual void vfa60() = 0; virtual void vfa68() = 0; virtual void vfa70() = 0;
    virtual void vfa78() = 0; virtual void vfa80() = 0; virtual void vfa88() = 0;
    virtual void vfa90() = 0; virtual void vfa98() = 0; virtual void vfaa0() = 0;
    virtual void vfaa8() = 0; virtual void vfab0() = 0; virtual void vfab8() = 0;
    virtual void vfac0() = 0; virtual void vfac8() = 0; virtual void vfad0() = 0;
    virtual void vfad8() = 0; virtual void vfae0() = 0; virtual void vfae8() = 0;
    virtual void OnNavButtonClickedAf0() = 0; // +0xaf0
};

struct IAnalogBarVgui
{
    virtual void vf00() = 0;
    // padding up to +0x778 via raw vtable dispatch helper
};

struct IWin32SurfaceVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void DrawSetColor70(int r, int g, int b, int a) = 0; // +0x70
    virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void DrawPolyLine(int* px, int* py, int numPoints) = 0; // +0xa8
    virtual void DrawSetTextFontB0(int font) = 0; // +0xb0
    virtual void vfb8() = 0;
    virtual void DrawSetTextColorC0(int col) = 0; // +0xc0
    virtual void DrawSetColorRGBA(int r, int g, int b, int a) = 0; // +0xc8
    virtual void DrawSetTextPos(int x, int y) = 0; // +0xd0
    virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void DrawPrintText(const wchar_t* text, u64 len) = 0; // +0xf0
    virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0;
    virtual void DrawUnicodeChar(wchar_t ch) = 0; // +0x118
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void DrawGetTextureSize160(int id, int* w, int* h) = 0; // +0x160
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0;
    virtual void UpdateSize260(int w, int h) = 0; // +0x260
    virtual void vf268() = 0;
    virtual void OnMouseMove270(int x, int y, int z) = 0; // +0x270
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0;
    virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual int GetFontTall2c0(int font) = 0; // +0x2c0
    virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void GetCharWidth2e8(int font, wchar_t ch, int* w, int* dummy) = 0; // +0x2e8
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0;
    virtual void PlaySound338(const char* name) = 0; // +0x338
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0;
    virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0;
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0;
    virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0;
    virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0;
    virtual void* GetRenderContext3f0() = 0; // +0x3f0
    virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void OffsetCursorPos498(int* x, int* y) = 0; // +0x498
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual u16 CreateFont500() = 0; // +0x500
};

struct IIPanelVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetSize(u64 vpanel, int& w, int& h) = 0; // +0x60
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0;
    virtual void vff8() = 0; virtual void vf100() = 0;
    virtual u64 GetProp108(u64 vpanel) = 0; // +0x108
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0;
    virtual bool HasParent150(u64 vpanel, u64 other) = 0; // +0x150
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
    virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void* GetPanel(void* vpanel, const char* moduleName) = 0; // +0x270
};

struct IVGuiSysVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual int GetTimeMillis() = 0; // +0x30
    virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void* GetKeyValues80(void* a, int b) = 0; // +0x80
    virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void* HandleToPanel(u64 handle) = 0; // +0x98
};

struct IInputVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0;
    virtual void SetMouseCapture(u64 panel) = 0; // +0x10
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void GetCursorPos(int& x, int& y) = 0; // +0x40
};

struct ITooltipVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void ShowTooltip20() = 0; // +0x20
    virtual void PerformLayout28() = 0; // +0x28
};

struct TooltipDataVgui
{
    u8  m_pad00[0x30];
    int m_nNextTime; // +0x30
    int m_nDelay;    // +0x34
    u8  m_Flags;     // +0x38
};

struct IImageVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0;
    virtual void GetContentSize10(int& w, int& h) = 0; // +0x10
    virtual void GetSize18(int& w, int& h) = 0; // +0x18
};

struct IFocusNavGroupVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0;
    virtual IVGuiPanelBase* GetCurrentFocus40() = 0; // +0x40
};

struct ISliderVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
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
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0;
    virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0;
    virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0;
    virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0;
    virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0;
    virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void SetSliderValue778(int val, bool bTrigger) = 0; // +0x778
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0;
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0;
    virtual int ConvertSliderVal7c8(int a, int b) = 0; // +0x7c8
};

struct IMenuAddVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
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
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0;
    virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0;
    virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0;
    virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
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
    virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0;
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0;
    virtual int AddMenuItem818(const char* a, const char* b, void* c, void* d, void* e, void* f) = 0; // +0x818
    virtual void vf820() = 0;
    virtual int AddMenuItem828(const char* a, const char* b, void* c, void* d, void* e, void* f) = 0; // +0x828
};

struct ILabelImgMgrVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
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
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0;
    virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0;
    virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0;
    virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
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
    virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0;
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0;
    virtual int AddImagePtr818(void* pImg, int offset) = 0; // +0x818
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void ClearImages848() = 0; // +0x848
};

struct IFontTargetVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0;
    virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetFont130(int font) = 0; // +0x130
};

struct StdStringVgui
{
    char m_Buf[16]; // +0x00
    u64  m_Len;     // +0x10
    u64  m_Cap;     // +0x18
};

struct StringPropDescVgui
{
    u8          m_pad00[0x18];
    const char* m_pValue;               // +0x18
    u8          m_pad20[0x08];
    char* (*m_pfnGetPtr)(void* obj);    // +0x28
};

struct SortableItemVgui
{
    u8  m_pad00[0x54];
    int m_nPrimary;   // +0x54
    int m_nSecondary; // +0x58
};

struct UtlPtrVecVgui
{
    void** m_pMemory; // +0x00
    s64    m_nAlloc;  // +0x08
    s64    m_nGrow;   // +0x10
    int    m_Size;    // +0x18
};

struct IFileSystemVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0;
    virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0;
    virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual const char* RelativePathToFullPath(const char* name, char* outBuf, int outSize) = 0; // +0x130
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void FixSlashes(char* path) = 0; // +0x180
};

struct IConVarVgui
{
    virtual void vf00() = 0;
    virtual void SetValue(int val) = 0; // +0x08
};

struct IRenderContextVgui
{
    virtual void vf00() = 0;
    virtual void Release() = 0; // +0x08
    virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void Bind98(void* pMat, void* pProxy) = 0; // +0x98
};

struct IVPanelWrapperVgui
{
    virtual void vf00() = 0;
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void SetFlags20(bool a, bool b, bool c) = 0; // +0x20
};

struct IPlatWrapperVgui
{
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void** GetPlat() = 0; // +0x10
};

struct IBorderVgui
{
    virtual void vf00() = 0;
    virtual void Paint(int x0, int y0, int x1, int y1, int breakSide, int breakStart, int breakStop) = 0; // +0x08
};

struct IFontImplVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0;
    virtual u32 GetFlags() = 0; // +0x58
};

struct IDeletableChildVgui
{
    virtual void vf00() = 0;
    virtual void Delete(int flags) = 0; // +0x08
};

struct ISubEditableVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void SetVal20(u64 a, u64 b, u64 c, u64 d) = 0; // +0x20
};

struct IBuildModeSubVgui
{
    virtual void vf00() = 0;
    virtual void Close08(int a) = 0; // +0x08
    virtual bool IsActive10() = 0; // +0x10
};

struct IMenuItemImageVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void SetColor(ColorVgui col) = 0; // +0x28
};

struct IListHeaderVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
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
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0;
    virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0;
    virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0;
    virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0;
    virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0;
    virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void SetProgress778(float val) = 0; // +0x778
    virtual void SetHeaderText780(const char* text, int len) = 0; // +0x780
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
    virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0;
    virtual bool GetSelectedRange8f8(int& c0, int& c1) = 0; // +0x8f8
};

struct TextImageFlags50Vgui
{
    u8 m_pad00[0x50];
    u8 m_b0 : 1;
    u8 m_bWrap : 1;
    u8 m_bRest : 6;
};

struct KeyValuesFloatVgui
{
    u8    m_pad00[0x18];
    float m_flValue;   // +0x18
    u8    m_pad1c[0x0c];
    u8    m_iDataType; // +0x28
};

struct LinkedListElemVgui
{
    void* m_pItem; // +0x00
    int   m_nPrev; // +0x08
    int   m_nNext; // +0x0c
}; // sizeof == 0x10

struct UtlVectorRawVgui
{
    void* m_pMemory;    // +0x00
    s64   m_nAllocCount;// +0x08
    s64   m_nGrowSize;  // +0x10
    int   m_Size;       // +0x18
};

struct UtlStringRawVgui
{
    char* m_pMemory;    // +0x00
    s64   m_nAllocCount;// +0x08
    s64   m_nGrowSize;  // +0x10
    s64   m_nLength;    // +0x18
};

struct FontTableEntryVgui
{
    struct FontWrap
    {
        void*          m_p0;
        IFontImplVgui* m_pFont; // +0x08
    };
    FontWrap* m_pWrap; // +0x00
    u8        m_pad08[0x10];
    int       m_nCount; // +0x18
    u8        m_pad1c[0x14];
}; // sizeof == 0x30

struct SymEntryVgui
{
    u8  m_pad00[0x08];
    u16 m_nPool;   // +0x08
    u16 m_nOffset; // +0x0a
}; // sizeof == 0x0c

struct RBTreeLinksVgui
{
    int m_Left;   // +0x00
    int m_Right;  // +0x04
};

struct ListPanelColVgui
{
    IListHeaderVgui* m_pHeader; // +0x00
    u8               m_pad08[0x70];
}; // sizeof == 0x78

struct InputContextVgui
{
    u8  m_pad00[0x540];
    int m_nCursorX; // +0x540
    int m_nCursorY; // +0x544
    u8  m_pad548[0x98];
}; // sizeof == 0x5e0

struct ILocalizeVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void ConstructString88(wchar_t* outBuf, int outSizeBytes, int strIdx, void* kv) = 0; // +0x88
};

struct IDragMgrVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0;
    virtual bool IsDragging50() = 0; // +0x50
};

struct IDragTargetHostVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0;
    virtual bool AcceptsDrop70(void* pData) = 0; // +0x70
};

struct IDragPanelWrapVgui
{
    u8 m_pad00[0x40];
    IDragTargetHostVgui* m_pTarget; // +0x40
};

struct IVGuiDragQueryVgui
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual IDragPanelWrapVgui* GetDropTarget30() = 0; // +0x30
};

struct MenuLinkedNodeVgui
{
    u8* m_pItem; // +0x00
    int m_nPrev; // +0x08
    int m_nNext; // +0x0c
};

struct LabelImgEntryVgui
{
    void* m_pImg; // +0x00
    u64   m_pad08;
};

struct IVGuiPanelEx2 : public IVGuiPanelBase
{
    // Helper accessors at specific offsets via base
};

struct IVGuiPanelV2
{
    virtual u64 GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void Repaint() = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void SetBgReset(int a) = 0; // +0x78
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual const char* GetNameC0() = 0; // +0xc0
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0;
    virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual int GetLocalizedIndex128() = 0; // +0x128
    virtual void SetVisible(bool b) = 0; // +0x130
    virtual bool IsVisible() = 0; // +0x138
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual IVGuiPanelV2* GetParent() = 0; // +0x170
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void PostActionSignal1c0(void* pKV) = 0; // +0x1c0
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor210(u32 col) = 0; // +0x210
    virtual void SetFgColor218(u32 col) = 0; // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0;
    virtual void GetSize288(int& w, int& h) = 0; // +0x288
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
    virtual void vf530() = 0;
    virtual bool IsDroppable538(void* arg) = 0; // +0x538
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0;
    virtual IVGuiPanelV2* GetDropTarget568(void* arg) = 0; // +0x568
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0;
    virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0;
    virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0;
    virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0;
    virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0;
    virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void SetScrollValue778(int v) = 0; // +0x778
    virtual int GetScrollValue780() = 0; // +0x780
    virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual int GetButtonScroll7e0() = 0; // +0x7e0
    virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void SetTitleW840(const wchar_t* title, bool bSurface) = 0; // +0x840
    virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0;
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0;
    virtual void vf8a8() = 0;
    virtual void EnsureImageSlot8b0(int idx) = 0; // +0x8b0
    virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0;
    virtual bool IsDisabled8d0() = 0; // +0x8d0
    virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0;
    virtual bool IsSelected8f8() = 0; // +0x8f8
};

extern ILocalizeVgui* g_pLocalizeVgui;
extern u8 g_DragMgrBytesVgui[];
extern u8 g_VGuiDragQueryBytesVgui[];
extern u8 g_VtblGuiMessageBoxVgui[];
extern void Label_SetTextW4ab7f0(void* pSelf, const wchar_t* text, int flags);
extern void TreeNodeText_BaseMouseWheeled4f7700(void* pSelf, int delta);
extern ColorVgui* RadioButton_GetFgColor501a50(void* pSelf, ColorVgui* pOut);
extern void CheckButton_BaseSetSelected497b30(void* pSelf, bool bState);
extern void Frame_BaseDtor4a4cd0(void* pSelf);

extern u8 g_KeyValuesSysBytesVgui[];
extern IWin32SurfaceVgui* g_pSurfaceVgui;
extern IWin32SurfaceVgui* g_pSurfaceVgui2;
extern IIPanelVgui* g_pIPanelVgui;
extern IVGuiSysVgui* g_pVGuiVgui;
extern IInputVgui* g_pInputVgui;
extern IFileSystemVgui* g_pFileSystemVgui;
extern u8 g_Win32SurfaceInstBytesVgui[];
extern bool g_bSurfaceSkipResizeVgui;
extern FontTableEntryVgui* g_pFontTableVgui;
extern SymEntryVgui* g_pSymEntriesVgui;
extern char** g_pSymPoolsVgui;
extern char g_ModuleNameVgui[];
extern u8 g_DummyConVarBytesVgui[];
extern const char* g_pEmptyStrPtrVgui;
extern char g_ButtonDescBuf1Vgui[1024];
extern char g_ButtonDescBuf2Vgui[1024];
extern const char g_ButtonDescFmt1Vgui[];
extern const char g_ButtonDescArg1Vgui[];
extern char g_AnimImgDescBufVgui[1024];
extern char g_FrameDescBufVgui[512];
extern char g_LabelDescBufVgui[1024];
extern const char g_LabelDescFmtVgui[];
extern char g_LocalizedStrBufVgui[512];
extern u8 g_VtblFocusNavGroupVgui[];
extern u8 g_VtblIImageVgui[];
extern u8 g_VtblShared511b20Vgui[];
extern u8 g_MenuGlobal1Vgui[];
extern u8 g_MenuGlobal2Vgui[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall EnableWindow(void* hWnd, u8 bEnable);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(void* hWnd, int nCmdShow);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(void* hWnd, PointVgui* lpPoint);
extern "C" __declspec(dllimport) int __stdcall PlaySoundA(const char* pszSound, void* hmod, u32 fdwSound);
extern "C" __declspec(dllimport) u32 __stdcall SetTextColor(void* hdc, u32 color);

extern void* KeyValues_CtorIntVgui(void* mem, const char* name, const char* key, int val);
extern void* KeyValues_CtorStrVgui(void* mem, const char* name, const char* key, const char* val);
extern void KeyValues_DtorVgui(void* kv);
extern void StdString_AssignVgui(StdStringVgui* self, const char* str, u64 len);
extern void Label_SetFont4ff2f0(void* pTextImg, u16 hFont);
extern void Panel_ScreenToLocal4c7f00(void* self, int x, int y);
extern void TextEntry_BaseApplyScheme4efaf0(void* self, void* pScheme);
extern void Label_SetText4ab7f0(void* pTextImg, const char* text, int flags);
extern void Vgui_Helper14119fa5c(void* parent, int a, void* g1, void* g2, int b);
extern void Vgui_OperatorDelete(void* pMem, u64 size);
extern void Panel_PostMessageVgui(void* self, void* kv);
extern void UtlVector_GrowVgui(UtlVectorRawVgui* self, s64 num);
extern void UtlString_GrowVgui(UtlStringRawVgui* self, s64 num);
extern int Vgui_iswalpha(wchar_t ch);
extern wchar_t Vgui_towlower(wchar_t ch);
extern void EditablePanel_UpdateVarsVgui(void* self);
extern void TextImage_Resize500dc0(void* pTextImage);
extern void TextImage_Layout5010a0(void* pTextImage);
extern void TextImage_Wrap501520(void* pTextImage);
extern void BuildModeNavCombo_BaseKillFocus(void* self);
extern void BuildModeNavCombo_BaseKeyPressed(void* self, int code);
extern void BuildModeNavCombo_BaseCommand(void* self, const char* cmd);
extern void RichText_BaseInvalidateLayout(void* self);
extern void Button_BaseApplySchemeSettings(void* self, void* pScheme);
extern int Vgui_stricmp(const char* a, const char* b);
extern RBTreeLinksVgui* RBTree_Links4b6910(void* self, int i);
extern void Win32Surface_PrepareColorVgui(void* self, ColorPodVgui col);
extern void BuildModeDialog_BaseCloseVgui(void* self);
extern void MenuItem_BaseKillFocusVgui(void* self);
extern void* Win32Surface_FindFontVgui(void* self, u64 font);
extern char* Vgui_strncpy(char* dst, const char* src, s64 count);
extern KeyValuesFloatVgui* KeyValues_FindKeyVgui(void* kv, const char* key, bool bCreate);
extern void KeyValues_SetStringVgui(void* kv, const char* val);
extern const char* KeyValues_GetStringVgui(void* kv, const char* key, const char* defVal);
extern int KeyValues_GetIntVgui(void* kv, const char* key, int defVal);
extern void AnimatingImage_BaseGetSettingsVgui(void* self, void* kv);
extern void URLLabel_BaseGetSettingsVgui(void* self, void* kv);
extern int Vgui_snprintf(char* buf, int maxLen, const char* fmt, const char* arg);
extern void AnalogBar_BaseApplySchemeVgui(void* self, void* pScheme);
extern void* EditablePanel_GetDialogVarsVgui(void* self);
extern void CheckButton_SetSelectedVgui(void* self, bool bState);
extern void Button_BaseThinkVgui(void* self);

extern "C" {

// ===========================================================================
// KeyValues Event Posters (4 x 88B)
// ===========================================================================

// @decomp va=0x1404c7250 symbol=Panel_OnMouseWheeledVgui status=matched name=Panel_OnMouseWheeledVgui subsys=vgui_and_input
void Panel_OnMouseWheeledVgui(void* self, int delta)
{
    void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_CtorIntVgui(pMem, "MouseWheeled", "delta", delta) : nullptr;
    Panel_PostMessageVgui(self, pKV);
}

// @decomp va=0x1404c7880 symbol=Panel_OnKeyCodeReleasedVgui status=matched name=Panel_OnKeyCodeReleasedVgui subsys=vgui_and_input
void Panel_OnKeyCodeReleasedVgui(void* self, int code)
{
    void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_CtorIntVgui(pMem, "KeyCodeReleased", "code", code) : nullptr;
    Panel_PostMessageVgui(self, pKV);
}

// @decomp va=0x140504660 symbol=TreeView_OnMousePressedVgui status=matched name=vgui::TreeNodeImage::vfunc_110 subsys=vgui_and_input
void TreeView_OnMousePressedVgui(void* self, int code)
{
    void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_CtorIntVgui(pMem, "MousePressed", "code", code) : nullptr;
    Panel_PostMessageVgui(self, pKV);
}

// @decomp va=0x1405046c0 symbol=TreeView_OnMouseDoublePressedVgui status=matched name=vgui::TreeNodeImage::vfunc_111 subsys=vgui_and_input
void TreeView_OnMouseDoublePressedVgui(void* self, int code)
{
    void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_CtorIntVgui(pMem, "MouseDoublePressed", "code", code) : nullptr;
    Panel_PostMessageVgui(self, pKV);
}

// ===========================================================================
// VGUI Controls & Surface Methods
// ===========================================================================

struct ButtonFlagsVgui
{
    u8 m_pad00[0x320];
    u16 m_bArmed : 1;
    u16 m_bDepressed : 1;
    u16 m_bSelected : 1;
    u16 m_bFlag3 : 1;
    u16 m_wRest : 12;
    u8 m_pad322[0x32];
    ColorVgui m_DefaultFgColor;   // +0x354
    u32       m_pad358;
    ColorVgui m_ArmedFgColor;     // +0x35c
    u32       m_pad360;
    ColorVgui m_DepressedFgColor; // +0x364
};

struct PanelOpaqueVgui
{
    IVGuiPanelBase* m_vtable;
};

struct PanelFlags98Vgui
{
    u32 m_b0 : 1;
    u32 m_b1 : 1;
    u32 m_b2 : 1;
    u32 m_bPaintBg : 1;
    u32 m_rest : 28;
};

struct IVPanelWrapperHostVgui
{
    virtual void vf00() = 0;
    // up to +0x2b0
};

// @decomp va=0x1404ab5d0 symbol=Label_HasHotkeyVgui status=matched name=Label_HasHotkeyVgui subsys=vgui_and_input
void* Label_HasHotkeyVgui(u8* self, wchar_t key)
{
    if (Vgui_iswalpha(key))
    {
        key = Vgui_towlower(key);
    }
    if (*(wchar_t*)(self + 0x2f4) == key)
        return self;
    return nullptr;
}

// @decomp va=0x140517180 symbol=Win32Surface_EnableWindowVgui status=matched name=CWin32Surface::vfunc_61 subsys=vgui_and_input
void Win32Surface_EnableWindowVgui(void* self, IPlatWrapperVgui* pPanel, bool bEnable)
{
    (void)self;
    if (pPanel->GetPlat())
    {
        EnableWindow(*pPanel->GetPlat(), bEnable);
    }
}

// @decomp va=0x1404ae190 symbol=Label_SizeToContentsHelperVgui status=matched name=Label_SizeToContentsHelperVgui subsys=vgui_and_input
void Label_SizeToContentsHelperVgui(IVGuiPanelBase* self)
{
    self->PerformLayout();
    u8* pBytes = (u8*)self;
    if (pBytes[0x2f6] || pBytes[0x2f7])
    {
        TextImage_Resize500dc0(*(void**)(pBytes + 0x288));
    }
    TextImage_Layout5010a0(*(void**)(pBytes + 0x288));
}

// @decomp va=0x14049c570 symbol=BuildModeNavCombo_OnKillFocusVgui status=matched name=CBuildModeNavCombo::vfunc_109 subsys=vgui_and_input
void BuildModeNavCombo_OnKillFocusVgui(u8* self)
{
    if (!(*(IVGuiPanelBase**)(self + 0x770))->IsVisible())
    {
        (*(IVGuiPanelBase**)(self + 0x778))->SetComboState8c8(0);
        BuildModeNavCombo_BaseKillFocus(self);
    }
}

// @decomp va=0x140501d90 symbol=ToggleButton_ApplySchemeSettingsVgui status=matched name=vgui::ToggleButton::vfunc_94 subsys=vgui_and_input
void ToggleButton_ApplySchemeSettingsVgui(IVGuiPanelBase* self, void* pScheme)
{
    Button_BaseApplySchemeSettings(self, pScheme);
    *(ColorVgui*)((u8*)self + 0x46b) = self->GetSchemeColor("ToggleButton.SelectedTextColor", pScheme);
}

// @decomp va=0x14049c040 symbol=BuildModeNavCombo_OnKeyCodePressedVgui status=matched name=CBuildModeNavCombo::vfunc_111 subsys=vgui_and_input
void BuildModeNavCombo_OnKeyCodePressedVgui(IVGuiPanelBase* self, int code)
{
    if (self->IsMenuOpen8f0())
    {
        BuildModeNavCombo_BaseKeyPressed(self, code);
    }
    else
    {
        self->OnKeyCodePressed(code);
    }
}

// @decomp va=0x14049c090 symbol=BuildModeNavCombo_OnCommandVgui status=matched name=CBuildModeNavCombo::vfunc_101 subsys=vgui_and_input
void BuildModeNavCombo_OnCommandVgui(IVGuiPanelBase* self, const char* cmd)
{
    if (Vgui_stricmp(cmd, "ButtonClicked") == 0)
    {
        self->OnNavButtonClickedAf0();
    }
    BuildModeNavCombo_BaseCommand(self, cmd);
}

// @decomp va=0x1404ac9f0 symbol=Label_EnsureTextImagesVgui status=matched name=Label_EnsureTextImagesVgui subsys=vgui_and_input
void Label_EnsureTextImagesVgui(IVGuiPanelBase* self, int idx)
{
    while (*(int*)((u8*)self + 0x2a8) <= idx)
    {
        self->AddTextImage818(0, 0);
    }
}

// @decomp va=0x140519300 symbol=Win32Surface_OnMouseMoveVgui status=matched name=Win32Surface_OnMouseMoveVgui subsys=vgui_and_input
void Win32Surface_OnMouseMoveVgui(void* hWnd, u64 lParam)
{
    PointVgui pt;
    pt.x = (s16)(lParam & 0xffff);
    pt.y = (s16)((lParam >> 16) & 0xffff);
    ClientToScreen(hWnd, &pt);
    ((IWin32SurfaceVgui*)g_Win32SurfaceInstBytesVgui)->OnMouseMove270(pt.x, pt.y, 0);
}

// @decomp va=0x14049c210 symbol=BuildModeNavCombo_HideMenuVgui status=matched name=CBuildModeNavCombo::vfunc_348 subsys=vgui_and_input
void BuildModeNavCombo_HideMenuVgui(IVGuiPanelBase* self)
{
    IVGuiPanelBase* pMenu = *(IVGuiPanelBase**)((u8*)self + 0x770);
    if (pMenu)
    {
        pMenu->SetVisible(false);
        self->Repaint();
        self->OnMenuHiddenA58(*(void**)((u8*)self + 0x770));
    }
}

// @decomp va=0x1404a7580 symbol=Frame_CloseVgui status=matched name=Frame_CloseVgui subsys=vgui_and_input
void Frame_CloseVgui(IVGuiPanelBase* self)
{
    self->SetVisible(false);
    u8* pBytes = (u8*)self;
    pBytes[0x39c] &= 0x3f;
    self->OnClose950();
    if (pBytes[0x39d] & 1)
    {
        self->MarkForDeletion();
    }
}

// @decomp va=0x1404b63f0 symbol=RBTree_FirstInorder4b63f0 status=matched name=RBTree_FirstInorder4b63f0 subsys=vgui_and_input
int RBTree_FirstInorder4b63f0(u8* self)
{
    int i = *(int*)(self + 0x20);
    while (RBTree_Links4b6910(self, i)->m_Left != -1)
    {
        i = RBTree_Links4b6910(self, i)->m_Left;
    }
    return i;
}

// @decomp va=0x1404bd4a0 symbol=MenuButton_ShowMenuVgui status=matched name=MenuButton_ShowMenuVgui subsys=vgui_and_input
void MenuButton_ShowMenuVgui(IVGuiPanelBase* self)
{
    IVGuiPanelBase* pMenu = *(IVGuiPanelBase**)((u8*)self + 0x470);
    if (pMenu)
    {
        pMenu->PerformLayout();
        (*(IVGuiPanelBase**)((u8*)self + 0x470))->SetVisible(true);
        self->PositionMenuA08();
    }
}

// @decomp va=0x140491100 symbol=BuildModeDialog_OnCloseVgui status=matched name=vgui::BuildModeDialog::vfunc_263 subsys=vgui_and_input
void BuildModeDialog_OnCloseVgui(IVGuiPanelBase* self)
{
    IBuildModeSubVgui* pSub = *(IBuildModeSubVgui**)((u8*)self + 0x3d0);
    if (pSub->IsActive10())
    {
        (*(IBuildModeSubVgui**)((u8*)self + 0x3d0))->Close08(0);
    }
    else
    {
        BuildModeDialog_BaseCloseVgui(self);
        self->MarkForDeletion();
    }
}

// @decomp va=0x1404a7520 symbol=Frame_SetMenuButtonVgui status=matched name=Frame_SetMenuButtonVgui subsys=vgui_and_input
void Frame_SetMenuButtonVgui(u8* self, IVGuiPanelBase* pBtn)
{
    IVGuiPanelBase* pOld = *(IVGuiPanelBase**)(self + 0x370);
    if (pBtn != pOld)
    {
        pOld->MarkForDeletion();
        *(IVGuiPanelBase**)(self + 0x370) = pBtn;
        (*(IVGuiPanelBase**)(self + 0x368))->SetMenuButtonA20(pBtn);
    }
}

// @decomp va=0x1404b6510 symbol=RBTree_LastInorder4b6510 status=matched name=RBTree_LastInorder4b6510 subsys=vgui_and_input
int RBTree_LastInorder4b6510(u8* self)
{
    int i = *(int*)(self + 0x20);
    while (RBTree_Links4b6910(self, i)->m_Right != -1)
    {
        i = RBTree_Links4b6910(self, i)->m_Right;
    }
    return i;
}

// @decomp va=0x14049bd00 symbol=BuildModeNavCombo_SetMenuVgui status=matched name=CBuildModeNavCombo::vfunc_345 subsys=vgui_and_input
void BuildModeNavCombo_SetMenuVgui(u8* self, IVGuiPanelBase* pMenu)
{
    IVGuiPanelBase* pOld = *(IVGuiPanelBase**)(self + 0x770);
    if (pOld)
    {
        pOld->MarkForDeletion();
    }
    *(IVGuiPanelBase**)(self + 0x770) = pMenu;
    if (pMenu)
    {
        pMenu->SetParent(self);
    }
}

// @decomp va=0x1404c4960 symbol=Panel_SetParentVgui status=matched name=Panel_SetParentVgui subsys=vgui_and_input
void Panel_SetParentVgui(IVGuiPanelBase* self, IVGuiPanelBase* pParent)
{
    if (pParent)
    {
        self->SetParentVPanel(pParent->GetVPanel());
    }
    else
    {
        self->SetParentVPanel(0);
    }
}

struct FloatPropDescVgui
{
    const char* m_pName; // +0x00
    u8          m_pad08[0x20];
    float* (*m_pfnGetPtr)(void* obj); // +0x28
};

// @decomp va=0x140484370 symbol=AnimatingImagePanel_GetSettingsVgui status=matched name=vgui::AnimatingImagePanel::vfunc_96 subsys=vgui_and_input
void AnimatingImagePanel_GetSettingsVgui(u8* self, void* kv)
{
    AnimatingImage_BaseGetSettingsVgui(self, kv);
    const char* pImg = *(const char**)(self + 0x2a8);
    if (pImg)
    {
        void* pKey = KeyValues_FindKeyVgui(kv, "image", true);
        if (pKey)
        {
            KeyValues_SetStringVgui(pKey, pImg);
        }
    }
}

// @decomp va=0x140499a90 symbol=Button_GetDescriptionVgui status=matched name=Button_GetDescriptionVgui subsys=vgui_and_input
const char* Button_GetDescriptionVgui()
{
    Vgui_snprintf(g_ButtonDescBuf1Vgui, 1024, g_ButtonDescFmt1Vgui, g_ButtonDescArg1Vgui);
    Vgui_snprintf(g_ButtonDescBuf2Vgui, 1024, "%s, string command, int default", g_ButtonDescBuf1Vgui);
    return g_ButtonDescBuf2Vgui;
}

// @decomp va=0x14050bbf0 symbol=URLLabel_GetSettingsVgui status=matched name=vgui::URLLabel::vfunc_96 subsys=vgui_and_input
void URLLabel_GetSettingsVgui(u8* self, void* kv)
{
    URLLabel_BaseGetSettingsVgui(self, kv);
    const char* pUrl = *(const char**)(self + 0x320);
    if (pUrl)
    {
        void* pKey = KeyValues_FindKeyVgui(kv, "URLText", true);
        if (pKey)
        {
            KeyValues_SetStringVgui(pKey, pUrl);
        }
    }
}

// @decomp va=0x1404a0650 symbol=EditablePanel_SetDialogVariableFloatVgui status=matched name=EditablePanel_SetDialogVariableFloatVgui subsys=vgui_and_input
void EditablePanel_SetDialogVariableFloatVgui(void* self, const char* varName, float value)
{
    void* pVars = EditablePanel_GetDialogVarsVgui(self);
    KeyValuesFloatVgui* pKey = KeyValues_FindKeyVgui(pVars, varName, true);
    if (pKey)
    {
        pKey->m_flValue = value;
        pKey->m_iDataType = 3;
    }
    EditablePanel_UpdateVarsVgui(self);
}

// @decomp va=0x14050aab0 symbol=TreeViewListControl_SetTreeViewVgui status=matched name=vgui::CTreeViewListControl::vfunc_239 subsys=vgui_and_input
void TreeViewListControl_SetTreeViewVgui(IVGuiPanelBase* self, IVGuiPanelBase* pTree)
{
    *(IVGuiPanelBase**)((u8*)self + 0x280) = pTree;
    if (pTree)
    {
        pTree->SetParent(self);
        (*(IVGuiPanelBase**)((u8*)self + 0x280))->SetPaintBackgroundEnabled(false);
    }
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1404b7de0 symbol=ListPanel_DefaultSortFuncVgui status=matched name=ListPanel_DefaultSortFuncVgui subsys=vgui_and_input
bool ListPanel_DefaultSortFuncVgui(void* pItem1, void* pItem2)
{
    const char* s1 = KeyValues_GetStringVgui(pItem1, "text", "");
    const char* s2 = KeyValues_GetStringVgui(pItem2, "text", "");
    return static_cast<unsigned>(Vgui_stricmp(s1, s2)) >> 31;
}

#pragma float_control(precise, on, push)
// @decomp va=0x140483960 symbol=AnalogBar_ApplySettingsVgui status=matched name=AnalogBar_ApplySettingsVgui subsys=vgui_and_input
void AnalogBar_ApplySettingsVgui(IListHeaderVgui* self, void* kv)
{
    const char* pVar = *(const char**)((u8*)self + 0x298);
    if (pVar)
    {
        float val = (float)KeyValues_GetIntVgui(kv, pVar, -1);
        if (val >= 0.0f)
        {
            self->SetProgress778(val / 100.0f);
        }
    }
}
#pragma float_control(pop)

// @decomp va=0x140518af0 symbol=Win32Surface_PlaySoundVgui status=matched name=CWin32Surface::vfunc_103 subsys=vgui_and_input
void Win32Surface_PlaySoundVgui(void* self, const char* fileName)
{
    (void)self;
    char fullPath[260];
    if (g_pFileSystemVgui->RelativePathToFullPath(fileName, fullPath, 260))
    {
        g_pFileSystemVgui->FixSlashes(fullPath);
        PlaySoundA(fullPath, nullptr, 0x22013);
    }
}

// @decomp va=0x14049df90 symbol=CvarToggleCheckButton_OnThinkVgui status=matched name=CvarToggleCheckButton::vfunc_135 subsys=vgui_and_input
void CvarToggleCheckButton_OnThinkVgui(u8* self)
{
    if (*(IConVarVgui**)(self + 0x498) != (IConVarVgui*)g_DummyConVarBytesVgui)
    {
        u8* pImpl = *(u8**)(self + 0x4a0);
        bool bVal = *(int*)(pImpl + 0x6c) != 0;
        if (bVal != *(bool*)(self + 0x4a8))
        {
            CheckButton_SetSelectedVgui(self, bVal);
            *(bool*)(self + 0x4a8) = bVal;
        }
    }
    Button_BaseThinkVgui(self);
}

// ===========================================================================
// Wave 4 Batch 2: Medium & Large Clean VGUI Controls (43B-106B)
// ===========================================================================

// @decomp va=0x1404ac400 symbol=Label_SetColorAndRepaintVgui status=matched name=Label_SetColorAndRepaintVgui subsys=vgui_and_input
void Label_SetColorAndRepaintVgui(IVGuiPanelBase* self, int col)
{
    if (*(int*)((u8*)self + 0xe0) != col)
    {
        *(int*)((u8*)self + 0xe0) = col;
        (*(IVGuiPanelBase**)((u8*)self + 0x288))->Repaint();
        self->Repaint();
    }
}

// @decomp va=0x1404aca40 symbol=Label_SetImagePreOffsetVgui status=matched name=Label_SetImagePreOffsetVgui subsys=vgui_and_input
void Label_SetImagePreOffsetVgui(IVGuiPanelBase* self, int idx, int offset)
{
    if (idx >= 0 && idx < *(int*)((u8*)self + 0x2a8))
    {
        s16* pOff = (s16*)(*(u8**)((u8*)self + 0x290) + (s64)idx * 16 + 8);
        if (*pOff != offset)
        {
            *pOff = (s16)offset;
            self->InvalidateLayout(false, false);
        }
    }
}

// @decomp va=0x14049c260 symbol=BuildModeNavCombo_HideAndClickVgui status=matched name=CBuildModeNavCombo::vfunc_347 subsys=vgui_and_input
void BuildModeNavCombo_HideAndClickVgui(IVGuiPanelBase* self)
{
    IVGuiPanelBase* pMenu = *(IVGuiPanelBase**)((u8*)self + 0x770);
    if (pMenu)
    {
        pMenu->SetVisible(false);
        self->OnNavButtonClickedAf0();
    }
}

// @decomp va=0x1404ac2f0 symbol=Label_CreateDefaultFontVgui status=matched name=Label_CreateDefaultFontVgui subsys=vgui_and_input
bool Label_CreateDefaultFontVgui(u8* self)
{
    u16 hFont = g_pSurfaceVgui->CreateFont500();
    *(u16*)(self + 0x300) = hFont;
    Label_SetFont4ff2f0(*(void**)(self + 0x288), hFont);
    return true;
}

// @decomp va=0x1404c93c0 symbol=Panel_UpdateCursorLocalVgui status=matched name=Panel_UpdateCursorLocalVgui subsys=vgui_and_input
void Panel_UpdateCursorLocalVgui(void* self)
{
    int x, y;
    g_pInputVgui->GetCursorPos(x, y);
    Panel_ScreenToLocal4c7f00(self, x, y);
}

// @decomp va=0x1404a28e0 symbol=CaptionGripPanel_OnMouseReleasedVgui status=matched name=CaptionGripPanel::vfunc_112 subsys=vgui_and_input
void CaptionGripPanel_OnMouseReleasedVgui(u8* self)
{
    self[0x288] = 0;
    g_pInputVgui->SetMouseCapture(0);
    (*(IVGuiPanelBase**)(self + 0x278))->OnGripEnd948();
}

// @decomp va=0x1404ec290 symbol=UtlPtrVec_FindVgui status=matched name=UtlPtrVec_FindVgui subsys=vgui_and_input
int UtlPtrVec_FindVgui(UtlPtrVecVgui* self, void* const* pVal)
{
    int count = self->m_Size;
    for (int i = 0; i < count; i++)
    {
        if (self->m_pMemory[i] == *pVal)
            return i;
    }
    return -1;
}

// @decomp va=0x1404ac870 symbol=Label_ResetTextImageVgui status=matched name=Label_ResetTextImageVgui subsys=vgui_and_input
void Label_ResetTextImageVgui(ILabelImgMgrVgui* self)
{
    self->ClearImages848();
    *(int*)((u8*)self + 0x2c4) = self->AddImagePtr818(*(void**)((u8*)self + 0x288), 0);
}

// @decomp va=0x140503d90 symbol=TreeNodeText_ApplySchemeSettingsVgui status=matched name=vgui::TreeNodeText::vfunc_94 subsys=vgui_and_input
void TreeNodeText_ApplySchemeSettingsVgui(IVGuiPanelBase* self, void* pScheme)
{
    TextEntry_BaseApplyScheme4efaf0(self, pScheme);
    self->SetEditable250(false);
    self->SetCursor(2);
}

#pragma float_control(precise, on, push)
// @decomp va=0x1404e1cc0 symbol=Vgui_ApproachFloatVgui status=matched name=Vgui_ApproachFloatVgui subsys=vgui_and_input
float Vgui_ApproachFloatVgui(float target, float value, float speed)
{
    float delta = target - value;
    if (delta > speed)
        return value + speed;
    if (delta < -speed)
        return value - speed;
    return target;
}
#pragma float_control(pop)

// @decomp va=0x140510470 symbol=Menu_DynamicCastParentVgui status=matched name=Menu_DynamicCastParentVgui subsys=vgui_and_input
void Menu_DynamicCastParentVgui(IVGuiPanelBase* self)
{
    Vgui_Helper14119fa5c(self->GetParent(), 0, g_MenuGlobal1Vgui, g_MenuGlobal2Vgui, 0);
}

#pragma float_control(precise, on, push)
// @decomp va=0x140483760 symbol=AnalogBar_SetProgressVgui status=matched name=AnalogBar_SetProgressVgui subsys=vgui_and_input
void AnalogBar_SetProgressVgui(IVGuiPanelBase* self, float progress)
{
    if (progress != *(float*)((u8*)self + 0x284))
    {
        float clamped = (0.0f > progress) ? 0.0f : (progress > 1.0f ? 1.0f : progress);
        *(float*)((u8*)self + 0x284) = clamped;
        self->Repaint();
    }
}
#pragma float_control(pop)

// @decomp va=0x140484610 symbol=AnimatingImagePanel_GetDescriptionVgui status=matched name=vgui::AnimatingImagePanel::vfunc_97 subsys=vgui_and_input
const char* AnimatingImagePanel_GetDescriptionVgui()
{
    Vgui_snprintf(g_AnimImgDescBufVgui, 0x400, "%s, string image", g_ButtonDescArg1Vgui);
    return g_AnimImgDescBufVgui;
}

// @decomp va=0x1404a6f40 symbol=Frame_GetDescriptionVgui status=matched name=Frame_GetDescriptionVgui subsys=vgui_and_input
const char* Frame_GetDescriptionVgui()
{
    Vgui_snprintf(g_FrameDescBufVgui, 0x200, "%s, string title", g_ButtonDescArg1Vgui);
    return g_FrameDescBufVgui;
}

// @decomp va=0x1404adfe0 symbol=Label_GetDescriptionVgui status=matched name=Label_GetDescriptionVgui subsys=vgui_and_input
const char* Label_GetDescriptionVgui()
{
    Vgui_snprintf(g_LabelDescBufVgui, 0x400, g_LabelDescFmtVgui, g_ButtonDescArg1Vgui);
    return g_LabelDescBufVgui;
}

// @decomp va=0x1404bed50 symbol=GuiMessageBox_SetTextVgui status=matched name=vgui::GuiMessageBox::vfunc_312 subsys=vgui_and_input
void GuiMessageBox_SetTextVgui(IVGuiPanelBase* self, const char* text)
{
    Label_SetText4ab7f0(*(void**)((u8*)self + 0x3b8), text, 0);
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1404cf670 symbol=BitmapImage_GetTextureSizeVgui status=matched name=BitmapImage_GetTextureSizeVgui subsys=vgui_and_input
void BitmapImage_GetTextureSizeVgui(u8* self, int* wide, int* tall)
{
    int id = *(int*)(self + 0x214);
    if (id == -1)
    {
        *tall = 0;
        *wide = 0;
        return;
    }
    g_pSurfaceVgui->DrawGetTextureSize160(id, wide, tall);
}

// @decomp va=0x1404ac3b0 symbol=Label_InvalidateLayoutTwiceVgui status=matched name=Label_InvalidateLayoutTwiceVgui subsys=vgui_and_input
void Label_InvalidateLayoutTwiceVgui(IVGuiPanelBase* self)
{
    self->InvalidateLayout(false, false);
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1404ae810 symbol=Dragger_OnMouseReleasedVgui status=matched name=Dragger::vfunc_112 subsys=vgui_and_input
void Dragger_OnMouseReleasedVgui(u8* self)
{
    if (self[0x284])
    {
        g_pInputVgui->SetMouseCapture(0);
        self[0x27c] = 0;
    }
}

// @decomp va=0x1404c67f0 symbol=Panel_OnCursorExitedCheckVgui status=matched name=Panel_OnCursorExitedCheckVgui subsys=vgui_and_input
void Panel_OnCursorExitedCheckVgui(IVGuiPanelBase* self)
{
    if (!self->IsBuildModeActive298())
    {
        self->OnMouseExited420();
    }
}

// @decomp va=0x1404d6ae0 symbol=PanelListPanel_GetItemLabelVgui status=matched name=vgui::PanelListPanel::vfunc_244 subsys=vgui_and_input
void* PanelListPanel_GetItemLabelVgui(u8* self, int idx)
{
    if (idx < 0 || idx >= *(int*)(self + 0x2d0))
        return nullptr;
    int itemID = (*(int**)(self + 0x2b8))[idx];
    return *(void**)(*(u8**)(self + 0x280) + (s64)itemID * 24);
}

// @decomp va=0x1404ea3d0 symbol=SectionedListPanel_SetSectionPropVgui status=matched name=vgui::SectionedListPanel::vfunc_287 subsys=vgui_and_input
void SectionedListPanel_SetSectionPropVgui(u8* self, int sectionID, int val)
{
    if (sectionID >= 0 && sectionID < *(int*)(self + 0x2b0))
    {
        (*(IVGuiPanelBase**)(*(u8**)(self + 0x298) + (s64)sectionID * 0x38 + 8))->SetSectionProp7f0(val);
    }
}

// @decomp va=0x140497d20 symbol=Button_SetForceDepressedVgui status=matched name=Button_SetForceDepressedVgui subsys=vgui_and_input
void Button_SetForceDepressedVgui(u8* self, bool bState)
{
    u16 f = *(u16*)(self + 0x320);
    u16 released = f & 0xffef;
    u16 pressed = f | 0x10;
    *(u16*)(self + 0x320) = !bState ? released : pressed;
}

// @decomp va=0x1404a1170 symbol=FocusNavGroup_ScalarDtorVgui status=matched name=vgui::FocusNavGroup::vfunc_0 subsys=vgui_and_input
void* FocusNavGroup_ScalarDtorVgui(void** self, u8 flags)
{
    *self = g_VtblFocusNavGroupVgui;
    if (flags & 1)
        Vgui_OperatorDelete(self, 0x30);
    return self;
}

// @decomp va=0x1404a8ae0 symbol=IImage_ScalarDtorVgui status=matched name=vgui::IImage::vfunc_6 subsys=vgui_and_input
void* IImage_ScalarDtorVgui(void** self, u8 flags)
{
    *self = g_VtblIImageVgui;
    if (flags & 1)
        Vgui_OperatorDelete(self, 0x08);
    return self;
}

// @decomp va=0x1404a8b10 symbol=Image_ScalarDtorVgui status=matched name=vgui::Image::vfunc_6 subsys=vgui_and_input
void* Image_ScalarDtorVgui(void** self, u8 flags)
{
    *self = g_VtblIImageVgui;
    if (flags & 1)
        Vgui_OperatorDelete(self, 0x20);
    return self;
}

// @decomp va=0x1404d8dd0 symbol=RadioImage_ScalarDtorVgui status=matched name=RadioImage::vfunc_6 subsys=vgui_and_input
void* RadioImage_ScalarDtorVgui(void** self, u8 flags)
{
    *self = g_VtblIImageVgui;
    if (flags & 1)
        Vgui_OperatorDelete(self, 0x40);
    return self;
}

// @decomp va=0x140511b20 symbol=VguiBase_ScalarDtor511b20Vgui status=matched name=VguiBase_ScalarDtor511b20Vgui subsys=vgui_and_input
void* VguiBase_ScalarDtor511b20Vgui(void** self, u8 flags)
{
    *self = g_VtblShared511b20Vgui;
    if (flags & 1)
        Vgui_OperatorDelete(self, 0x08);
    return self;
}

// @decomp va=0x1404b0520 symbol=ListPanel_SetColumnHeaderTextRawVgui status=matched name=vgui::ListPanel::vfunc_244 subsys=vgui_and_input
void ListPanel_SetColumnHeaderTextRawVgui(u8* self, int col, const char* text)
{
    u8 idx = (*(u8**)(self + 0x2d0))[col];
    Label_SetText4ab7f0(*(void**)(*(u8**)(self + 0x288) + (s64)idx * 0x78), text, 0);
}

// ===========================================================================
// Wave 4 Batch 3: 89B-106B VGUI Controls & KeyValues Posters
// ===========================================================================

// @decomp va=0x1404b4ed0 symbol=ListPanel_SetFontVgui status=matched name=vgui::ListPanel::vfunc_280 subsys=vgui_and_input
void ListPanel_SetFontVgui(u8* self, int font)
{
    if (font)
    {
        (*(IFontTargetVgui**)(self + 0x358))->SetFont130(font);
        (*(IFontTargetVgui**)(self + 0x400))->SetFont130(font);
        *(int*)(self + 0x38c) = g_pSurfaceVgui->GetFontTall2c0(font) + 2;
    }
}

// @decomp va=0x1404c56e0 symbol=Panel_InternalCursorEnteredVgui status=matched name=Panel_InternalCursorEnteredVgui subsys=vgui_and_input
void Panel_InternalCursorEnteredVgui(IVGuiPanelBase* self)
{
    if (!self->IsBuildModeEditable2a0() && self->IsMouseInputEnabled480() && !self->IsBuildModeActive298())
    {
        ITooltipVgui* pTip = *(ITooltipVgui**)((u8*)self + 0x40);
        if (pTip)
        {
            pTip->ShowTooltip20();
        }
        self->OnCursorEntered368();
    }
}

// @decomp va=0x140495070 symbol=BuildModeDialog_ReloadSettingsVgui status=matched name=vgui::BuildModeDialog::vfunc_310 subsys=vgui_and_input
void BuildModeDialog_ReloadSettingsVgui(IVGuiPanelBase* self)
{
    void* pOld = *(void**)((u8*)self + 0x438);
    if (pOld)
    {
        KeyValues_DtorVgui(pOld);
        ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->FreeKeyValuesMemory(pOld);
        *(void**)((u8*)self + 0x438) = nullptr;
    }
    *(void**)((u8*)self + 0x438) = self->CreateSettings9a8();
}

// @decomp va=0x140498e80 symbol=Button_SetCommandStrVgui status=matched name=Button_SetCommandStrVgui subsys=vgui_and_input
void Button_SetCommandStrVgui(IVGuiPanelBase* self, const char* command)
{
    void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_CtorStrVgui(pMem, "Command", "command", command) : nullptr;
    self->SetCommandKV9d8(pKV);
}

// @decomp va=0x1404a7de0 symbol=Frame_SetTitleBarVisibleVgui status=matched name=Frame_SetTitleBarVisibleVgui subsys=vgui_and_input
void Frame_SetTitleBarVisibleVgui(IVGuiPanelBase* self, bool bState)
{
    u8* p = (u8*)self;
    p[0x39c] = (p[0x39c] & 0xdf) | ((u8)bState << 5);
    self->SetTitleBarBtnA8a0(bState);
    self->SetTitleBarBtnB8a8(bState);
    self->SetTitleBarBtnC8b0(bState);
    self->SetTitleBarBtnD8c0(bState);
}

// @decomp va=0x1404a2800 symbol=CaptionGripPanel_PaintA_Vgui status=matched name=CaptionGripPanel::vfunc_135 subsys=vgui_and_input
void CaptionGripPanel_PaintA_Vgui(u8* self)
{
    g_pSurfaceVgui->DrawSetTextFontB0(*(int*)(self + 0x2a8));
    g_pSurfaceVgui->DrawSetTextPos(0, 0);
    g_pSurfaceVgui->DrawSetTextColorC0(*(int*)(self + 0xe0));
    g_pSurfaceVgui->DrawUnicodeChar(0x70);
}

// @decomp va=0x1404a2870 symbol=CaptionGripPanel_PaintB_Vgui status=matched name=CaptionGripPanel::vfunc_134 subsys=vgui_and_input
void CaptionGripPanel_PaintB_Vgui(u8* self)
{
    g_pSurfaceVgui->DrawSetTextFontB0(*(int*)(self + 0x2a8));
    g_pSurfaceVgui->DrawSetTextPos(0, 0);
    g_pSurfaceVgui->DrawSetTextColorC0(*(int*)(self + 0xe4));
    g_pSurfaceVgui->DrawUnicodeChar(0x6f);
}

// @decomp va=0x14048c0a0 symbol=BuildGroup_SetEnabledVgui status=matched name=vgui::BuildGroup::vfunc_16 subsys=vgui_and_input
void BuildGroup_SetEnabledVgui(u8* self, bool bState)
{
    (*(IVGuiPanelBase**)(self + 0x100))->SetVisible(bState);
    (*(IVGuiPanelBase**)(self + 0x108))->SetVisible(bState);
    (*(IVGuiPanelBase**)(self + 0x110))->SetVisible(bState);
    (*(IVGuiPanelBase**)(self + 0x118))->SetVisible(bState);
}

// @decomp va=0x1404e5790 symbol=ScrollBarSlider_SendSliderMovedVgui status=matched name=vgui::ScrollBarSlider::vfunc_254 subsys=vgui_and_input
void ScrollBarSlider_SendSliderMovedVgui(IVGuiPanelBase* self)
{
    void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_CtorIntVgui(pMem, "ScrollBarSliderMoved", "position", *(int*)((u8*)self + 0x2a0)) : nullptr;
    self->PostActionSignal1c0(pKV);
}

// @decomp va=0x1404e5800 symbol=ScrollBarSlider_SendSliderReleasedVgui status=matched name=vgui::ScrollBarSlider::vfunc_255 subsys=vgui_and_input
void ScrollBarSlider_SendSliderReleasedVgui(IVGuiPanelBase* self)
{
    void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_CtorIntVgui(pMem, "ScrollBarSliderReleased", "position", *(int*)((u8*)self + 0x2a0)) : nullptr;
    self->PostActionSignal1c0(pKV);
}

// ===========================================================================
// Wave 4 Batch 4: 109B-121B VGUI Controls
// ===========================================================================

// @decomp va=0x1404da1e0 symbol=ClickPanel_OnMousePressedVgui status=matched name=vgui::ClickPanel::vfunc_110 subsys=vgui_and_input
void ClickPanel_OnMousePressedVgui(IVGuiPanelV2* self, int code)
{
    if (code == 0x6c)
    {
        void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
        void* pKV = pMem ? KeyValues_CtorIntVgui(pMem, "ClickPanel", "index", *(int*)((u8*)self + 0x27c)) : nullptr;
        self->PostActionSignal1c0(pKV);
    }
}

// @decomp va=0x140504550 symbol=TreeNodeText_OnMouseWheeledVgui status=matched name=vgui::TreeNodeText::vfunc_113 subsys=vgui_and_input
void TreeNodeText_OnMouseWheeledVgui(u8* self, int delta)
{
    if (self[0x76c])
    {
        TreeNodeText_BaseMouseWheeled4f7700(self, delta);
        return;
    }
    void* pMem = ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->AllocKeyValuesMemory(0x50);
    void* pKV = pMem ? KeyValues_CtorIntVgui(pMem, "MouseWheeled", "delta", delta) : nullptr;
    Panel_PostMessageVgui(self, pKV);
}

// @decomp va=0x14049ae90 symbol=CheckButton_GetButtonFgColorVgui status=matched name=CheckButton_GetButtonFgColorVgui subsys=vgui_and_input
ColorVgui* CheckButton_GetButtonFgColorVgui(IVGuiPanelV2* self, ColorVgui* pOut)
{
    if (self->IsDisabled8d0())
    {
        *pOut = *(ColorVgui*)((u8*)self + 0x48c);
        return pOut;
    }
    if (self->IsSelected8f8())
    {
        *pOut = *(ColorVgui*)((u8*)self + 0x480);
        return pOut;
    }
    RadioButton_GetFgColor501a50(self, pOut);
    return pOut;
}

// @decomp va=0x1404be130 symbol=GuiMessageBox_DtorVgui status=matched name=GuiMessageBox_DtorVgui subsys=vgui_and_input
void GuiMessageBox_DtorVgui(u8* self)
{
    *(void**)self = g_VtblGuiMessageBoxVgui;
    void* pKV1 = *(void**)(self + 0x3d8);
    if (pKV1)
    {
        KeyValues_DtorVgui(pKV1);
        ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->FreeKeyValuesMemory(pKV1);
    }
    void* pKV2 = *(void**)(self + 0x3e0);
    if (pKV2)
    {
        KeyValues_DtorVgui(pKV2);
        ((IKeyValuesSysVgui*)g_KeyValuesSysBytesVgui)->FreeKeyValuesMemory(pKV2);
    }
    Frame_BaseDtor4a4cd0(self);
}

} // extern "C"
