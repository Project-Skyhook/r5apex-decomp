// HUD element positioning, dimensions, colors, slider controls, and parent handles.

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD element script accessors, layout helpers, and proxies
// ---------------------------------------------------------------------------

struct SQTypeTagHE
{
    u8 pad_00[0x18];
    SQTypeTagHE* m_pBase; // +0x18
};

struct SQClassHE
{
    u8 pad_00[0xa8];
    SQTypeTagHE* m_pTypeTag; // +0xa8
};

struct SQInstanceHE
{
    u8 pad_00[0x48];
    SQClassHE* m_pClass; // +0x48
    void* m_pUserPointer; // +0x50
};

struct SQObjectHE
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        void* pPtr;
        SQInstanceHE* pInstance;
    } m_Val;
};

struct Color32HE
{
    u8 r, g, b, a;
};

class IVGuiPanelHE
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0; virtual void vf020() = 0;
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0;
    virtual u8* GetParentPanel() = 0; // +0x170
    u8 pad_008[0x134];
    int m_nX; // +0x13c
    int m_nY; // +0x140
};

class IVGuiHE
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0;
    virtual void SetZPos(void* vp, int zpos) = 0; // +0x88
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual bool IsVisible(void* vp) = 0; // +0x1c0
    virtual void vf1c8() = 0;
    virtual void SetVisible(void* vp, bool state) = 0; // +0x1d0
};

class IMatSystemSurfaceHE
{
public:
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0;
    virtual void DrawSetColor(Color32HE col) = 0; // +0x68
    virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0;
    virtual void DrawSetTexture(int id) = 0; // +0x158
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
    virtual void vf400() = 0;
    virtual void DrawTexturedPolygon(int n, void* pVertices) = 0; // +0x408
};

struct Vertex2D_HE
{
    float x, y;
    float u, v;
};

struct CHudScriptElemHE
{
    u8 pad_00[0x28];
    IVGuiPanelHE* m_pPanel; // +0x28
    void* m_pScriptHandle;  // +0x30
    u8* m_pOwnerCtx;        // +0x38
    u8 pad_40[0xf4];
    Color32HE m_Color;      // +0x134
};

class IMaterialHE
{
public:
    u8 pad[8];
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
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual s16 FindVarIndex(const char* pVarName, u32 expectedType, int bComplain) = 0; // +0x318
};

struct CCockpitLightsMaterialProxyHE
{
    void* vtbl;
    s16 m_nSelfIllumScaleVar;     // +0x08
    s16 m_nLightScreenPosVars[4]; // +0x0a..+0x10
    u8 pad_12[0x0e];
    IMaterialHE* m_pMaterial;     // +0x20
};

struct CAnimMsgTargetHE
{
    u8 pad_000[0x2ec];
    u16 m_nAnimMsg2EC; // +0x2ec
    u16 m_nAnimMsg2EE; // +0x2ee
};

extern "C" {
extern IVGuiHE* g_pVGuiHE;
extern IMatSystemSurfaceHE* g_pMatSystemSurfaceHE;
extern SQTypeTagHE g_HudElementTagHE;
extern s32 g_nNullUserDataWarnCountHE;
extern void DevWarning_HE(const char* fmt, ...);
extern void Hud_SetPosTimed(CHudScriptElemHE* pElem, int x, int y, float duration, int interp);
extern void Hud_SetFieldTimed(CHudScriptElemHE* pElem, void* a, void* b, float duration, int mode);
extern void Panel_SetProp2EC(IVGuiPanelHE* pPanel, int val);
extern void Panel_SetProp2EE(IVGuiPanelHE* pPanel, int val);
extern CAnimMsgTargetHE* GetAnimController_HE();
extern void AnimController_CancelMsg(CAnimMsgTargetHE* pAnim, IVGuiPanelHE* pPanel, int msg, int seq);
extern int V_snprintf_HE(char* pDest, int maxLen, const char* fmt, ...);
}

static DECOMP_NOINLINE void* HudHE_CastType(void* pUnused, const SQObjectHE* pObj, const SQTypeTagHE* pTargetType)
{
    if (!pObj)
    {
        if (g_nNullUserDataWarnCountHE < 1)
            g_nNullUserDataWarnCountHE++;
        return nullptr;
    }
    if ((pObj->m_nType & 0x00408000U) == 0)
        return nullptr;
    SQInstanceHE* pInst = pObj->m_Val.pInstance;
    void* pUserPtr = pInst->m_pUserPointer;
    if (!pUserPtr)
        return nullptr;
    if (!pTargetType)
        return pUserPtr;
    SQTypeTagHE* pTag = pInst->m_pClass->m_pTypeTag;
    if (pTag == pTargetType)
        return pUserPtr;
    if (((u64)pTag & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
        return nullptr;
    for (SQTypeTagHE* pBase = pTag->m_pBase; pBase; pBase = pBase->m_pBase)
    {
        if (pBase == pTargetType)
            return pUserPtr;
    }
    return nullptr;
}

// @decomp va=0x140985470 symbol=HudElement_SetPosTimed status=cleaned name=HudElement_SetPosTimed subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetPosTimed(const SQObjectHE* pObj, float duration, int interp)
{
    if (pObj)
    {
        CHudScriptElemHE* pElem = reinterpret_cast<CHudScriptElemHE*>(HudHE_CastType(const_cast<SQObjectHE*>(pObj), pObj, &g_HudElementTagHE));
        if (pElem)
        {
            IVGuiPanelHE* pPanel = pElem->m_pPanel;
            Hud_SetPosTimed(pElem, pPanel->m_nX, pPanel->m_nY, duration, interp);
            return;
        }
    }
    DevWarning_HE("First parameter is not a hud element");
}

// @decomp va=0x140982e50 symbol=HudElement_SetProp2EC status=cleaned name=HudElement_SetProp2EC subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetProp2EC(const SQObjectHE* pObj, int val)
{
    if (pObj)
    {
        CHudScriptElemHE* pElem = reinterpret_cast<CHudScriptElemHE*>(HudHE_CastType(const_cast<SQObjectHE*>(pObj), pObj, &g_HudElementTagHE));
        if (pElem)
        {
            Panel_SetProp2EC(pElem->m_pPanel, val);
            IVGuiPanelHE* pPanel = pElem->m_pPanel;
            CAnimMsgTargetHE* pAnim = GetAnimController_HE();
            AnimController_CancelMsg(pAnim, pPanel, pAnim->m_nAnimMsg2EC, 0xFFFF);
            return;
        }
    }
    DevWarning_HE("First parameter is not a hud element");
}

// @decomp va=0x140982f00 symbol=HudElement_SetProp2EE status=cleaned name=HudElement_SetProp2EE subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetProp2EE(const SQObjectHE* pObj, int val)
{
    if (pObj)
    {
        CHudScriptElemHE* pElem = reinterpret_cast<CHudScriptElemHE*>(HudHE_CastType(const_cast<SQObjectHE*>(pObj), pObj, &g_HudElementTagHE));
        if (pElem)
        {
            Panel_SetProp2EE(pElem->m_pPanel, val);
            IVGuiPanelHE* pPanel = pElem->m_pPanel;
            CAnimMsgTargetHE* pAnim = GetAnimController_HE();
            AnimController_CancelMsg(pAnim, pPanel, pAnim->m_nAnimMsg2EE, 0xFFFF);
            return;
        }
    }
    DevWarning_HE("First parameter is not a hud element");
}

// @decomp va=0x140981b30 symbol=HudElement_SetZPos status=cleaned name=HudElement_SetZPos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetZPos(const SQObjectHE* pObj, int zpos)
{
    if (pObj)
    {
        CHudScriptElemHE* pElem = reinterpret_cast<CHudScriptElemHE*>(HudHE_CastType(const_cast<SQObjectHE*>(pObj), pObj, &g_HudElementTagHE));
        if (pElem)
        {
            IVGuiHE* pVGui = g_pVGuiHE;
            pVGui->SetZPos(pElem->m_pPanel->GetVPanel(), zpos);
            return;
        }
    }
    DevWarning_HE("First parameter is not a hud element");
}

// @decomp va=0x14098e080 symbol=HudElement_GetParentScriptHandle status=cleaned name=HudElement_GetParentScriptHandle subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* HudElement_GetParentScriptHandle(const SQObjectHE* pObj)
{
    if (pObj)
    {
        CHudScriptElemHE* pElem = reinterpret_cast<CHudScriptElemHE*>(HudHE_CastType(const_cast<SQObjectHE*>(pObj), pObj, &g_HudElementTagHE));
        if (pElem)
        {
            u8* pParent = pElem->m_pPanel->GetParentPanel();
            if (!pParent)
                return nullptr;
            s64 slot = *reinterpret_cast<int*>(pElem->m_pOwnerCtx + 0xfa28);
            CHudScriptElemHE* pParentElem = *reinterpret_cast<CHudScriptElemHE**>(pParent + slot * 8 + 0x150);
            if (!pParentElem)
                return nullptr;
            return pParentElem->m_pScriptHandle;
        }
    }
    DevWarning_HE("First parameter is not a hud element");
    return nullptr;
}

// @decomp va=0x140969500 symbol=CCockpitLightsMaterialProxy_Init status=cleaned name=CCockpitLightsMaterialProxy::Init subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool CCockpitLightsMaterialProxy_Init(CCockpitLightsMaterialProxyHE* self, IMaterialHE* pMaterial, void* pKeyValues)
{
    self->m_nSelfIllumScaleVar = pMaterial->FindVarIndex("$selfillum_scale", 1, 0);
    if (self->m_nSelfIllumScaleVar == -1)
        return false;

    for (int i = 0; i < 4; ++i)
    {
        char szVarName[1024];
        V_snprintf_HE(szVarName, sizeof(szVarName), "$cockpitlight%d_screenpos", i);
        self->m_nLightScreenPosVars[i] = pMaterial->FindVarIndex(szVarName, 2, 0);
        if (self->m_nLightScreenPosVars[i] == -1)
            return false;
    }

    self->m_pMaterial = pMaterial;
    return true;
}

// ---------------------------------------------------------------------------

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

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Source Engine HUD geometry, layout, and scale helpers (batch 2)
// ---------------------------------------------------------------------------

struct HudRect2
{
    u64 m_uLow;
    u32 m_nPad;
    u32 m_nHigh;
};

struct HudVGuiTarget2
{
    u8 pad_000[0x2e8];
    u16 m_nMsgX; // +0x2e8
    u16 m_nMsgY; // +0x2ea
    u16 m_nMsgW; // +0x2ec
    u16 m_nMsgH; // +0x2ee
};

struct HudPanelData2
{
    void** vtbl;
    u8 pad_008[0x134];
    int m_nX; // +0x13c
    int m_nY; // +0x140
    int m_nW; // +0x144
    int m_nH; // +0x148
};

struct HudCtx2
{
    u8 pad_0000[0xfa20];
    void* m_pRectMgr; // +0xfa20
};

struct HudWrap2
{
    u8 pad_00[0x28];
    HudPanelData2* m_pPanel; // +0x28
    u8 pad_30[0x08];
    HudCtx2* m_pCtx;         // +0x38
};

struct HudKvVal2
{
    u32 m_uVal;
    u32 m_pad;
    u32 m_uType;
};

extern "C"
{
    extern void* g_pHudVGui2;
    extern void* g_pHudCVar2;
    extern bool g_bHudCVarInit2;
    extern const char g_szHudCVarA[];
    extern const char g_szHudCVarB[];

    HudVGuiTarget2* H2_GetMsgTarget();
    void H2_DispatchMsg(HudVGuiTarget2* pTarget, HudPanelData2* pPanel, u16 nMsg, u16 nFlags);
    void H2_SetPos(HudWrap2* pThis, int x, int y);
    void H2_SetSize(HudWrap2* pThis, int w, int h);
    void H2_InitRect(void* pMgr, HudRect2* pOut, bool bFlag);
    void H2_SetRectWH(void* pMgr, HudRect2* pOut, int w, int h);
    void H2_PushKv(void* pMgr, u64 key, const HudKvVal2* pVal);
    float H2_GetProgress(void* pThis);
    void H2_RegCmd(void* pThis, const char* name, void* fn);
    void H2_Cb1();
    void H2_Cb2();
    void H2_Cb3();
    void H2_MemZero(void* p, int val, size_t n);
    void H2_InitTail(void* p);
    extern u8 g_H2Buf0[];
    extern u8 g_H2Buf1[];
    extern u8 g_H2Buf2[];
    extern u8 g_H2Buf3[];
    extern u8 g_H2TailCtx[];
    extern int g_H2TailFlag;
    extern const char g_szH2Cmd1[];
    extern const char g_szH2Cmd2[];
    extern const char g_szH2Cmd3[];
}

extern "C" {

// @decomp va=0x1409816a0 symbol=HudPanel_ApplyBasePos status=cleaned name=HudPanel_ApplyBasePos subsys=hud_and_rui
void HudPanel_ApplyBasePos(HudWrap2* pThis)
{
    H2_SetPos(pThis, pThis->m_pPanel->m_nX, pThis->m_pPanel->m_nY);
    HudPanelData2* p = pThis->m_pPanel;
    HudVGuiTarget2* t = H2_GetMsgTarget();
    H2_DispatchMsg(t, p, t->m_nMsgX, 0xffff);
    p = pThis->m_pPanel;
    t = H2_GetMsgTarget();
    H2_DispatchMsg(t, p, t->m_nMsgY, 0xffff);
}

// @decomp va=0x140981760 symbol=HudPanel_ApplyBaseSize status=cleaned name=HudPanel_ApplyBaseSize subsys=hud_and_rui
void HudPanel_ApplyBaseSize(HudWrap2* pThis)
{
    H2_SetSize(pThis, pThis->m_pPanel->m_nW, pThis->m_pPanel->m_nH);
    HudPanelData2* p = pThis->m_pPanel;
    HudVGuiTarget2* t = H2_GetMsgTarget();
    H2_DispatchMsg(t, p, t->m_nMsgW, 0xffff);
    p = pThis->m_pPanel;
    t = H2_GetMsgTarget();
    H2_DispatchMsg(t, p, t->m_nMsgH, 0xffff);
}

// @decomp va=0x14097f860 symbol=HudPanel_GetBasePosRect status=cleaned name=HudPanel_GetBasePosRect subsys=hud_and_rui
HudRect2* HudPanel_GetBasePosRect(HudWrap2* pThis, HudRect2* pOut)
{
    pOut->m_nHigh = 0;
    pOut->m_uLow = 0;
    H2_InitRect(pThis->m_pCtx->m_pRectMgr, pOut, true);
    H2_SetRectWH(pThis->m_pCtx->m_pRectMgr, pOut, pThis->m_pPanel->m_nX, pThis->m_pPanel->m_nY);
    return pOut;
}

// @decomp va=0x14097f910 symbol=HudPanel_GetBaseSizeRect status=cleaned name=HudPanel_GetBaseSizeRect subsys=hud_and_rui
HudRect2* HudPanel_GetBaseSizeRect(HudWrap2* pThis, HudRect2* pOut)
{
    pOut->m_nHigh = 0;
    pOut->m_uLow = 0;
    H2_InitRect(pThis->m_pCtx->m_pRectMgr, pOut, true);
    H2_SetRectWH(pThis->m_pCtx->m_pRectMgr, pOut, pThis->m_pPanel->m_nW, pThis->m_pPanel->m_nH);
    return pOut;
}

struct HudCmdItem2
{
    void (*fn)(void*, float, float, float, float, float, float, float);
    void* ctx;
    float args[7];
};

struct HudCmdQueue2
{
    u8 pad_00[0x08];
    u8* m_pBase; // +0x08
    u8 pad_10[0x04];
    int m_nOff;  // +0x14
};

struct H2SlotBlock
{
    u8 data[0x50];
    u64 a;
    u32 b;
    u32 c;
};

} // extern "C"

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Source Engine HUD script elements, layout accessors, and auto-text cleanup
// ---------------------------------------------------------------------------

class IMemAllocHud
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

class IVGuiPanelBase
{
public:
    virtual void* GetVPanel() = 0; // +0x00
};

class IVGuiStub
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void GetSize(void* vpanel, int& wide, int& tall) = 0; // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0;
    virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetPos(void* vpanel, int& x, int& y) = 0; // +0x60
};

struct HudElementObj
{
    u8 pad_00[0x28];
    IVGuiPanelBase* m_pPanel; // +0x28
};

template <int kBufOff, int kGrowOff, int kSizeOff, int kDeleteSize>
struct HudAutoTextObj
{
    u8 pad[kBufOff];
    void* m_pMemory;        // +kBufOff
    s64 m_nAllocationCount; // +kBufOff + 8
    s64 m_nGrowSize;        // +kGrowOff
};

struct SQTypeTagHud
{
    u8 pad_00[0x18];
    SQTypeTagHud* m_pBase; // +0x18
};

struct SQClassHud
{
    u8 pad_00[0xa8];
    SQTypeTagHud* m_pTypeTag; // +0xa8
};

struct SQInstanceHud
{
    u8 pad_00[0x48];
    SQClassHud* m_pClass; // +0x48
    void* m_pUserPointer; // +0x50
};

struct SQStringHud
{
    u8 pad_00[0x40];
    char m_szVal[1]; // +0x40
};

struct SQObjectHud
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
        SQStringHud* pString;
        SQInstanceHud* pInstance;
    } m_Val;
};

struct SQSharedStateHud
{
    u8 pad_0000[0x4428];
    void* m_pLastError; // +0x4428
    u8 pad_4430[8];
    int m_nHasError;    // +0x4438
};

struct SQVMHud
{
    u8 pad_00[0x54];
    int m_nStackBase;             // +0x54
    SQObjectHud* m_pStack;        // +0x58
    SQSharedStateHud* m_pShared;  // +0x60
    u8 pad_68[0x10];
    int m_nTop;                   // +0x78
};

struct C_BaseEntityHud
{
    u8 pad_00[0x38];
    int m_nEntIndex; // +0x38
};

extern "C" {
extern IMemAllocHud* g_pMemAllocHud;
extern IMemAllocHud* CreateGlobalMemAllocHud();
extern IVGuiStub* g_pVGuiPanel;
extern SQTypeTagHud g_HudElementClassDesc;
extern SQTypeTagHud g_EntityClassDescHud;
extern s32 g_nNullUserDataWarnCountHud;
extern int g_nSomEventType;
extern int g_nSomEventEntIdx;

void DevWarning_Hud(const char* fmt, ...);
void HudAutoText_BaseDtor(void* self);
void operator_delete_Sized_Hud(void* pMem, u64 size);
void SQVM_PrintObjVal_Hud(SQVMHud* vm, const SQObjectHud* pSrc, SQObjectHud* pDst);
void SQVM_RaiseError_Hud(SQVMHud* vm, const char* fmt, ...);
void sq_throwerror_Hud(void* pErr, SQVMHud* vm);
const char* CBaseEntity_GetDebugName_Hud(C_BaseEntityHud* pEnt);
void CSOM_AddEventToQueue_Hud();
void CSOM_SendSoundEvent_Hud(int op);

void Panel_DispatchOp0(IVGuiPanelBase* pDst, IVGuiPanelBase* pSrc);
void Panel_DispatchOp1(IVGuiPanelBase* pDst, IVGuiPanelBase* pSrc);
void Panel_DispatchOp2(IVGuiPanelBase* pDst, IVGuiPanelBase* pSrc);
void Panel_DispatchOp3(IVGuiPanelBase* pDst, IVGuiPanelBase* pSrc);
}

static DECOMP_NOINLINE void* Hud_CastType(void* pUnused, const SQObjectHud* pObj, const SQTypeTagHud* pTargetType)
{
    if (!pObj)
    {
        if (g_nNullUserDataWarnCountHud < 1)
            g_nNullUserDataWarnCountHud++;
        return nullptr;
    }
    if ((pObj->m_nType & 0x00408000U) == 0)
        return nullptr;
    SQInstanceHud* pInst = pObj->m_Val.pInstance;
    void* pUserPtr = pInst->m_pUserPointer;
    if (!pUserPtr)
        return nullptr;
    if (!pTargetType)
        return pUserPtr;
    SQTypeTagHud* pTag = pInst->m_pClass->m_pTypeTag;
    if (pTag == pTargetType)
        return pUserPtr;
    if (((u64)pTag & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
        return nullptr;
    for (SQTypeTagHud* pBase = pTag->m_pBase; pBase; pBase = pBase->m_pBase)
    {
        if (pBase == pTargetType)
            return pUserPtr;
    }
    return nullptr;
}

static inline IMemAllocHud* GetMemAllocHud()
{
    IMemAllocHud* p = g_pMemAllocHud;
    if (!p)
    {
        p = CreateGlobalMemAllocHud();
        g_pMemAllocHud = p;
    }
    return p;
}

template <int kBufOff, int kDeleteSize>
static inline void* DeleteHudAutoText(void* self, int flags)
{
    u8* base = reinterpret_cast<u8*>(self);
    void** ppMem = reinterpret_cast<void**>(base + kBufOff);
    s64* pAlloc = reinterpret_cast<s64*>(base + kBufOff + 8);
    s64* pGrow = reinterpret_cast<s64*>(base + kBufOff + 0x10);
    s64* pLen = reinterpret_cast<s64*>(base + kBufOff + 0x18);

    *pLen = 0;
    if (*pGrow >= 0)
    {
        if (*ppMem)
        {
            if (!g_pMemAllocHud)
                g_pMemAllocHud = CreateGlobalMemAllocHud();
            g_pMemAllocHud->Free(*ppMem);
            *ppMem = nullptr;
        }
        *pAlloc = 0;
    }

    HudAutoText_BaseDtor(self);
    if (flags & 1)
    {
        operator_delete_Sized_Hud(self, kDeleteSize);
    }
    return self;
}

// @decomp va=0x14097ef50 symbol=HudElement_GetPosX status=cleaned name=HudElement_GetPosX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetPosX(const SQObjectHud* pObj)
{
    if (pObj)
    {
        HudElementObj* pElem = reinterpret_cast<HudElementObj*>(Hud_CastType(const_cast<SQObjectHud*>(pObj), pObj, &g_HudElementClassDesc));
        if (pElem)
        {
            int x, y;
            IVGuiStub* pPanel = g_pVGuiPanel;
            pPanel->GetPos(pElem->m_pPanel->GetVPanel(), x, y);
            return x;
        }
    }
    DevWarning_Hud("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f010 symbol=HudElement_GetPosY status=cleaned name=HudElement_GetPosY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetPosY(const SQObjectHud* pObj)
{
    if (pObj)
    {
        HudElementObj* pElem = reinterpret_cast<HudElementObj*>(Hud_CastType(const_cast<SQObjectHud*>(pObj), pObj, &g_HudElementClassDesc));
        if (pElem)
        {
            int x, y;
            IVGuiStub* pPanel = g_pVGuiPanel;
            pPanel->GetPos(pElem->m_pPanel->GetVPanel(), x, y);
            return y;
        }
    }
    DevWarning_Hud("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f1b0 symbol=HudElement_GetWidth status=cleaned name=HudElement_GetWidth subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetWidth(const SQObjectHud* pObj)
{
    if (pObj)
    {
        HudElementObj* pElem = reinterpret_cast<HudElementObj*>(Hud_CastType(const_cast<SQObjectHud*>(pObj), pObj, &g_HudElementClassDesc));
        if (pElem)
        {
            int w, h;
            IVGuiStub* pPanel = g_pVGuiPanel;
            pPanel->GetSize(pElem->m_pPanel->GetVPanel(), w, h);
            return w;
        }
    }
    DevWarning_Hud("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f270 symbol=HudElement_GetHeight status=cleaned name=HudElement_GetHeight subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetHeight(const SQObjectHud* pObj)
{
    if (pObj)
    {
        HudElementObj* pElem = reinterpret_cast<HudElementObj*>(Hud_CastType(const_cast<SQObjectHud*>(pObj), pObj, &g_HudElementClassDesc));
        if (pElem)
        {
            int w, h;
            IVGuiStub* pPanel = g_pVGuiPanel;
            pPanel->GetSize(pElem->m_pPanel->GetVPanel(), w, h);
            return h;
        }
    }
    DevWarning_Hud("First parameter is not a hud element");
    return 0;
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// HUD element position, size, and Squirrel array getters
// ---------------------------------------------------------------------------

namespace HudGeomApi
{

struct SQArrayHandle
{
    void* pObj;
    u32   pad0;
    u32   flags;
};

struct IVGuiPanel
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void SetPos(void* vp, int x, int y) = 0;         // +0x10
    virtual void GetPos(void* vp, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0;
    virtual void SetSize(void* vp, int w, int h) = 0;        // +0x58
    virtual void GetSize(void* vp, int& w, int& h) = 0;      // +0x60
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void GetMinSize(void* vp, int& w, int& h) = 0;   // +0x98
    virtual void GetMaxSize(void* vp, int& w, int& h) = 0;   // +0xa0
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                           // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                             // +0x0d0

    inline void GetPosV(int& x, int& y);
    inline void SetPosV(int x, int y);
    inline void GetSizeV(int& w, int& h);
    inline void GetMinSizeV(int& w, int& h);
    inline void GetMaxSizeV(int& w, int& h);
};

struct AnimSystem
{
    u8  pad_00[0x2e8];
    u16 symXPos; // +0x2e8
    u16 symYPos; // +0x2ea
};

struct HudCtx
{
    u8    pad_00[0xfa20];
    void* m_pScriptMgr; // +0xfa20
};

struct HudElement
{
    u8         pad_00[0x28];
    PanelBase* m_pPanel; // +0x28
    u8         pad_30[0x08];
    HudCtx*    m_pCtx;   // +0x38
};

} // namespace HudGeomApi

namespace HudGeomApi {

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_hg;

    AnimSystem* GetHudAnimSystem_hg();
    void CancelHudAnim_hg(AnimSystem* sys, PanelBase* panel, u16 sym, u16 flags);
    void SQ_CreateArray_hg(void* mgr, SQArrayHandle* out, bool flag);
    void SQ_PushIntPair_hg(void* mgr, SQArrayHandle* arr, int a, int b);
}

inline void PanelBase::GetPosV(int& x, int& y)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetPosV(int x, int y)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->SetPos(GetVPanel(), x, y);
}

inline void PanelBase::GetSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->GetSize(GetVPanel(), w, h);
}

inline void PanelBase::GetMinSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->GetMinSize(GetVPanel(), w, h);
}

inline void PanelBase::GetMaxSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_hg;
    pV->GetMaxSize(GetVPanel(), w, h);
}

// @decomp va=0x1409818d0 symbol=HudElement_SetX status=cleaned name=HudElement_SetX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetX(HudElement* self, int newX)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(newX, y);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = GetHudAnimSystem_hg();
    CancelHudAnim_hg(sys, p, sys->symXPos, 0xffff);
}

// @decomp va=0x1409819b0 symbol=HudElement_SetY status=cleaned name=HudElement_SetY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetY(HudElement* self, int newY)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(x, newY);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = GetHudAnimSystem_hg();
    CancelHudAnim_hg(sys, p, sys->symYPos, 0xffff);
}

// @decomp va=0x140981a90 symbol=HudElement_OffsetX status=cleaned name=HudElement_OffsetX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_OffsetX(HudElement* self, int dx)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(x + dx, y);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = GetHudAnimSystem_hg();
    CancelHudAnim_hg(sys, p, sys->symXPos, 0xffff);
}

// @decomp va=0x14097f120 symbol=HudElement_GetSize status=cleaned name=HudElement_GetSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* HudElement_GetSize(HudElement* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    SQ_CreateArray_hg(self->m_pCtx->m_pScriptMgr, out, true);
    SQ_PushIntPair_hg(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}

// @decomp va=0x14097f380 symbol=HudElement_GetPos status=cleaned name=HudElement_GetPos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* HudElement_GetPos(HudElement* self, SQArrayHandle* out)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    out->flags = 0;
    out->pObj = nullptr;
    SQ_CreateArray_hg(self->m_pCtx->m_pScriptMgr, out, true);
    SQ_PushIntPair_hg(self->m_pCtx->m_pScriptMgr, out, x, y);
    return out;
}

// @decomp va=0x14097f600 symbol=HudElement_GetMinSize status=cleaned name=HudElement_GetMinSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* HudElement_GetMinSize(HudElement* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetMinSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    SQ_CreateArray_hg(self->m_pCtx->m_pScriptMgr, out, true);
    SQ_PushIntPair_hg(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}

// @decomp va=0x14097f6e0 symbol=HudElement_GetMaxSize status=cleaned name=HudElement_GetMaxSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE SQArrayHandle* HudElement_GetMaxSize(HudElement* self, SQArrayHandle* out)
{
    int w, h;
    self->m_pPanel->GetMaxSizeV(w, h);
    out->flags = 0;
    out->pObj = nullptr;
    SQ_CreateArray_hg(self->m_pCtx->m_pScriptMgr, out, true);
    SQ_PushIntPair_hg(self->m_pCtx->m_pScriptMgr, out, w, h);
    return out;
}
} // namespace HudGeomApi