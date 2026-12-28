#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD Elements, Panels, AutoText & Script HUD Helpers
// ---------------------------------------------------------------------------

struct ColorHud3
{
    u8 r, g, b, a;
};

struct IVGuiPanelHud3
{
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual const char* GetName() = 0; // +0xc0
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0;
    virtual u8* GetParent() = 0; // +0x170
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0;
    virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0;
    virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0;
    virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0;
    virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0;
    virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0;
    virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0;
    virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0;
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
    virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0;
    virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0;
    virtual bool IsButton() = 0; // +0x610
    virtual void vf618() = 0; virtual void vf620() = 0;
    virtual bool IsImagePanel() = 0; // +0x628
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
    virtual u32 GetDrawColor() = 0; // +0x790
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0;
    virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0;
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0;
    virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0;
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0;
    virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0;
    virtual bool IsSelected() = 0; // +0x8f8
};

struct IPanelVTableHud3
{
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void GetPos(void* vpanel, int& x, int& y) = 0; // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetSize(void* vpanel, int& w, int& h) = 0; // +0x60
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void SetZPos(void* vpanel, int zpos) = 0; // +0x88
    virtual void vf90() = 0;
    virtual void GetAbsPos(void* vpanel, int& x, int& y) = 0; // +0x98
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual int GetChildCount(void* vpanel) = 0; // +0x1c0
    virtual void vf1c8() = 0;
    virtual void SetTabPosition(void* vpanel, int pos) = 0; // +0x1d0
};

struct IInputHud3
{
    virtual void vf00() = 0; virtual void vf08() = 0;
    virtual void SetMouseCapture(void* vpanel) = 0; // +0x10
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0;
    virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0;
    virtual void vfb8() = 0; virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0;
    virtual void vfd8() = 0; virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0;
    virtual void vff8() = 0; virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void* GetMouseCapture() = 0; // +0x218
};

struct IMemAllocHud3
{
    virtual void vf00() = 0;
    virtual void* Alloc(u64 nSize) = 0; // +0x08
};

struct UtlStrBufHud3
{
    char* m_pMemory; // +0x00
    s64   m_nAlloc;  // +0x08
    s64   m_nGrow;   // +0x10
    s64   m_nSize;   // +0x18
};

struct HudPanelFull3 : public IVGuiPanelHud3
{
    u8 m_pad08[0xd8];
    u32 m_BgColor; // +0xe0
    u8 m_padE4[0x24];
    u8 m_nFlags108; // +0x108
    u8 m_pad109[0x33];
    int m_nBaseX; // +0x13c
    int m_nBaseY; // +0x140
    u8 m_pad144[0x114];
    UtlStrBufHud3 m_TextBuf; // +0x258
    u8 m_pad278[0x0c];
    bool m_bCapturing; // +0x284
};

struct HudOwnerWrap3
{
    u8 m_pad00[0xfa20];
    void* m_pVM;       // +0xfa20
    int   m_nSlot;     // +0xfa28
};

struct HudScriptElem3
{
    u8              m_pad00[0x28];
    HudPanelFull3*  m_pPanel;        // +0x28
    void*           m_pScriptHandle; // +0x30
    HudOwnerWrap3*  m_pOwner;        // +0x38
    HudScriptElem3* m_pParent;       // +0x40
    HudScriptElem3* m_pFirstChild;   // +0x48
    HudScriptElem3* m_pPrevSibling;  // +0x50
    HudScriptElem3* m_pNextSibling;  // +0x58
    u8              m_pad60[0xd4];
    ColorHud3       m_Color134;      // +0x134
    u8              m_pad138[0x130];
    void*           m_pBindHandler;  // +0x268
};

struct HudRootHolder3
{
    HudPanelFull3* m_pRootPanel; // +0x00
};

struct EntHandleSlotHud3
{
    void* m_pEntity; // +0x00
    u32   m_nSerial; // +0x08
    u32   m_pad0c;
    u64   m_q10;
    u64   m_q18;
};

struct HudLogEntryHud3
{
    u8 m_data[0xb8];
};

extern IPanelVTableHud3* g_pVGuiPanelHud3;
extern IInputHud3*       g_pVGuiInputHud3;
extern IMemAllocHud3*    g_pMemAllocHud3;
extern u8*               g_pClientHudRoot3;
extern u32               g_hHudEntityHandle3;
extern EntHandleSlotHud3 g_EntHandleListHud3[];
extern u8                g_HudElemClassTag3[];
extern int               g_nHudLogCursor3;
extern int               g_nHudLogTypes3[1024];
extern HudLogEntryHud3   g_HudLogEntries3[1024];

extern void* Panel_GetMessageMapDictHud3();
extern void* Panel_FindOrAddMessageMapHud3(void* pDict, const char* pszClass);
extern void* Panel_GetKeyBindingMapDictHud3();
extern void* Panel_FindOrAddKeyBindingMapHud3(void* pDict, const char* pszClass);
extern IMemAllocHud3* CreateGlobalMemAllocHud3();
extern void  HudAutoText_BaseDtor3(void* self);
extern void  NestedPanel_BaseDtor3(void* self);
extern void  ClientScriptHudElem_BaseDtor3(void* self);
extern void  OperatorDeleteHud3(void* pMem, u64 nSize);
extern void  HudElem_MoveToPos3(HudScriptElem3* self, int x, int y, float flDuration, int nEase);
extern bool  HudScript_CheckTargetEntity3();
extern void* Script_CastObjectHud3(void* pUnused, void* pObj, void* pClassTag);
extern void  HudElem_DispatchNoArg3(void* pElem);
extern void  Hud_ScriptErrorHud3(const char* pszFmt, ...);
extern HudScriptElem3* ClientScriptHud_CreateElemWithinPanel3(void* pSelf, void* pPanel, const char* pszName);
extern void* HudDamageIndicator_Ctor3(void* pMem);
extern void* HudProgressBar_Ctor3(void* pMem);
extern void* NestedPanel_Ctor3(void* pMem, void* a, void* b);
extern void  UserMsg_HookHud3(void* pSelf, const char* pszName, void* pfnHandler);
extern void  HudMsg_RemoteFunctionCall3();
extern void  HudMsg_RemoteUntypedFunctionCall3();
extern void  HudMsg_RemoteFunctionCallsChecksum3();
extern void* Script_AddBindingRefHud3(void* pVM, void* pFn);
extern void  UtlStrBuf_Grow3(UtlStrBufHud3* pBuf, s64 nDelta);

extern "C" {

// @decomp va=0x140979c20 symbol=CMouseMovementCapturePanel_OnMouseReleased status=matched name=CMouseMovementCapturePanel::vfunc_112 subsys=hud_and_rui
void CMouseMovementCapturePanel_OnMouseReleased(HudPanelFull3* self, int nCode)
{
    if (nCode == 0x6c)
    {
        void* pCaptured = g_pVGuiInputHud3->GetMouseCapture();
        if (pCaptured == self->GetVPanel())
        {
            g_pVGuiInputHud3->SetMouseCapture(nullptr);
            self->m_bCapturing = false;
        }
    }
}

} // extern "C"
