#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD element script methods (buttons, sliders, lists, layout)
// ---------------------------------------------------------------------------

struct SQTypeTagHE2
{
    u8 pad_00[0x18];
    SQTypeTagHE2* m_pBase; // +0x18
};

struct SQClassHE2
{
    u8 pad_00[0xa8];
    SQTypeTagHE2* m_pTypeTag; // +0xa8
};

struct SQInstanceHE2
{
    u8 pad_00[0x48];
    SQClassHE2* m_pClass; // +0x48
    void* m_pUserPointer; // +0x50
};

struct SQObjectHE2
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        void* pPtr;
        SQInstanceHE2* pInstance;
    } m_Val;
};

struct Color32HE2
{
    u8 r, g, b, a;
};

struct CUtlStringHE2
{
    char* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    s64 m_nLength;          // +0x18
};

class IVGuiPanelHE2
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0; virtual void vf020() = 0;
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual const char* GetName() = 0; // +0xc0
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0;
    virtual void SetVisible(bool bVisible) = 0; // +0x130
    virtual bool IsVisible() = 0;               // +0x138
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
    virtual void vf600() = 0; virtual void vf608() = 0;
    virtual bool IsButton() = 0;           // +0x610
    virtual bool IsDialogListButton() = 0; // +0x618
    virtual bool IsSliderControl() = 0;    // +0x620
    virtual bool IsImagePanel() = 0;       // +0x628
    virtual void vf630() = 0; virtual void vf638() = 0;
    virtual bool IsListPanel() = 0;        // +0x640
    virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual bool IsGridButtonList() = 0;   // +0x660
    virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0;
    virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0;
    virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0;
    virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0;
    virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0;
    virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0;
    virtual void vf788() = 0;
    virtual Color32HE2 GetDrawColor() = 0; // +0x790
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0;
    virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0;
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual int GetListItemCount() = 0; // +0x810
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void ClearSelection(int idx) = 0; // +0x848
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0;
    virtual void vf8d0() = 0;
    virtual bool IsButtonArmed() = 0;          // +0x8d8
    virtual void SetButtonArmed(bool b) = 0;   // +0x8e0
    virtual int GetSelectedListItem(int start) = 0; // +0x8e8
    virtual void vf8f0() = 0;
    virtual bool IsButtonSelected() = 0;       // +0x8f8

    u8 pad_008[0xd8];
    u32 m_nFgColor;        // +0xe0
    u8 pad_0e4[0x174];
    CUtlStringHE2 m_Text;  // +0x258
    u8 pad_278[0xa8];
    float m_flSliderVal;   // +0x320
    float m_flSliderMax;   // +0x324
};

class IVGuiHE2
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void SetAlpha(void* vp, float alpha) = 0; // +0x30
    virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0;
    virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void GetAbsPos(void* vp, int& x, int& y) = 0; // +0x98
};

struct CHudScriptElemHE2
{
    u8 pad_00[0x28];
    IVGuiPanelHE2* m_pPanel;     // +0x28
    void* m_pScriptHandle;       // +0x30
    u8* m_pOwnerCtx;             // +0x38
    CHudScriptElemHE2* m_pParent;// +0x40
    CHudScriptElemHE2* m_pHead;  // +0x48
    CHudScriptElemHE2* m_pPrev;  // +0x50
    CHudScriptElemHE2* m_pNext;  // +0x58
    u8 pad_60[0x40];
    bool m_bScriptVisible;       // +0xa0
    u8 pad_a1[0x7d];
    bool m_bHidden;              // +0x11e
    u8 pad_11f[0x15];
    Color32HE2 m_Color;          // +0x134
    u8 pad_138[0x130];
    void* m_pBindingHandler;     // +0x268
};

extern "C" {
extern IVGuiHE2* g_pVGuiHE2;
extern SQTypeTagHE2 g_HudElementTagHE2;
extern s32 g_nNullUserDataWarnCountHE2;
extern void DevWarning_HE2(const char* fmt, ...);
extern void DialogListButton_SetText(IVGuiPanelHE2* pPanel, const char* pText);
extern void UtlString_Grow_HE2(CUtlStringHE2* pStr, s64 delta);
extern void* SQ_CreateBindingHandler(void* pScriptCtx, void* pArg);
extern void SQ_NewTable_HE2(void* pScriptCtx, void* pOut, bool bFlag);
extern void SQ_SetColorTable_HE2(void* pScriptCtx, void* pOut, Color32HE2* pCol);
extern CHudScriptElemHE2* CClientScriptHud_CreateChild(u8* pCtx, IVGuiPanelHE2* pPanel, const char* pName);
}

static DECOMP_NOINLINE void* HudHE2_CastType(void* pUnused, const SQObjectHE2* pObj, const SQTypeTagHE2* pTargetType)
{
    if (!pObj)
    {
        if (g_nNullUserDataWarnCountHE2 < 1)
            g_nNullUserDataWarnCountHE2++;
        return nullptr;
    }
    if ((pObj->m_nType & 0x00408000U) == 0)
        return nullptr;
    SQInstanceHE2* pInst = pObj->m_Val.pInstance;
    void* pUserPtr = pInst->m_pUserPointer;
    if (!pUserPtr)
        return nullptr;
    if (!pTargetType)
        return pUserPtr;
    SQTypeTagHE2* pTag = pInst->m_pClass->m_pTypeTag;
    if (pTag == pTargetType)
        return pUserPtr;
    if (((u64)pTag & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
        return nullptr;
    for (SQTypeTagHE2* pBase = pTag->m_pBase; pBase; pBase = pBase->m_pBase)
    {
        if (pBase == pTargetType)
            return pUserPtr;
    }
    return nullptr;
}

// @decomp va=0x14097f410 symbol=HudElement_GetAbsX status=cleaned name=HudElement_GetAbsX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetAbsX(const SQObjectHE2* pObj)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(const_cast<SQObjectHE2*>(pObj), pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            int x, y;
            IVGuiHE2* pVGui = g_pVGuiHE2;
            pVGui->GetAbsPos(pElem->m_pPanel->GetVPanel(), x, y);
            return x;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f4e0 symbol=HudElement_GetAbsY status=cleaned name=HudElement_GetAbsY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetAbsY(const SQObjectHE2* pObj)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(const_cast<SQObjectHE2*>(pObj), pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            int x, y;
            IVGuiHE2* pVGui = g_pVGuiHE2;
            pVGui->GetAbsPos(pElem->m_pPanel->GetVPanel(), x, y);
            return y;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x1409838d0 symbol=HudSlider_GetValue status=cleaned name=HudSlider_GetValue subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudSlider_GetValue(const SQObjectHE2* pObj)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(const_cast<SQObjectHE2*>(pObj), pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            if (!pElem->m_pPanel->IsSliderControl())
            {
                DevWarning_HE2("Element %s is not a SliderControl.", pElem->m_pPanel->GetName());
            }
            return pElem->m_pPanel->m_flSliderVal;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
    return 0.0f;
}

// @decomp va=0x140983840 symbol=HudSlider_SetMaxValue status=cleaned name=HudSlider_SetMaxValue subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudSlider_SetMaxValue(const SQObjectHE2* pObj, float val)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(const_cast<SQObjectHE2*>(pObj), pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            if (!pElem->m_pPanel->IsSliderControl())
            {
                DevWarning_HE2("Element %s is not a SliderControl.", pElem->m_pPanel->GetName());
            }
            pElem->m_pPanel->m_flSliderMax = val;
            return;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
}

// @decomp va=0x140981420 symbol=HudElement_SetScaleAlpha status=cleaned name=HudElement_SetScaleAlpha subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetScaleAlpha(const SQObjectHE2* pObj, float alpha)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(const_cast<SQObjectHE2*>(pObj), pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            IVGuiHE2* pVGui = g_pVGuiHE2;
            pVGui->SetAlpha(pElem->m_pPanel->GetVPanel(), alpha);
            return;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
}

// @decomp va=0x140986b30 symbol=HudElement_SetBindingHandler status=cleaned name=HudElement_SetBindingHandler subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetBindingHandler(const SQObjectHE2* pObj, void* pHandler)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(const_cast<SQObjectHE2*>(pObj), pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            if (pElem->m_pBindingHandler)
            {
                DevWarning_HE2("Tried to set binding handler on hud element that already has a binding handler");
            }
            pElem->m_pBindingHandler = SQ_CreateBindingHandler(*reinterpret_cast<void**>(pElem->m_pOwnerCtx + 0xfa20), pHandler);
            return;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
}

// @decomp va=0x14097dc90 symbol=HudElement_SetScriptVisible status=cleaned name=HudElement_SetScriptVisible subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetScriptVisible(const SQObjectHE2* pObj, bool bVisible)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(const_cast<SQObjectHE2*>(pObj), pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            pElem->m_bScriptVisible = bVisible;
            bool bShow = (bVisible && !pElem->m_bHidden);
            if (bShow != pElem->m_pPanel->IsVisible())
            {
                pElem->m_pPanel->SetVisible(bShow);
            }
            return;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
}

// @decomp va=0x1409835f0 symbol=HudDialogListButton_SetText status=cleaned name=HudDialogListButton_SetText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudDialogListButton_SetText(const SQObjectHE2* pObj, const char* pText)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(const_cast<SQObjectHE2*>(pObj), pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            if (!pElem->m_pPanel->IsDialogListButton())
            {
                DevWarning_HE2("No DialogListButton element with name '%s'.", pElem->m_pPanel->GetName());
                return;
            }
            DialogListButton_SetText(pElem->m_pPanel, pText);
            return;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
}

// @decomp va=0x140981ee0 symbol=HudElement_GetColorTable status=cleaned name=HudElement_GetColorTable subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* HudElement_GetColorTable(void* pOut, const SQObjectHE2* pObj)
{
    if (pObj)
    {
        CHudScriptElemHE2* pElem = reinterpret_cast<CHudScriptElemHE2*>(HudHE2_CastType(pOut, pObj, &g_HudElementTagHE2));
        if (pElem)
        {
            *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pOut) + 0xc) = 0;
            *reinterpret_cast<u64*>(pOut) = 0;
            SQ_NewTable_HE2(*reinterpret_cast<void**>(pElem->m_pOwnerCtx + 0xfa20), pOut, true);
            SQ_SetColorTable_HE2(*reinterpret_cast<void**>(pElem->m_pOwnerCtx + 0xfa20), pOut, &pElem->m_Color);
            return pOut;
        }
    }
    DevWarning_HE2("First parameter is not a hud element");
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pOut) + 0xc) = 0;
    *reinterpret_cast<u64*>(pOut) = 0;
    return pOut;
}
