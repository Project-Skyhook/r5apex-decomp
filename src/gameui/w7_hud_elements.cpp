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

