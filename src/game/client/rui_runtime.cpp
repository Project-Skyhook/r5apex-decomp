#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "vscript/script_cast.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"

// ---------------------------------------------------------------------------
// Source Engine client scripted HUD elements, RUI runtime bindings,
// and HUD Squirrel native wrappers
// ---------------------------------------------------------------------------

class CScriptVGuiPanel
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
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
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void LoadControlSettings(const char* dialogResourceName, const char* pathID, void* pPreloadedKeyValues, void* pConditions) = 0; // +0x778

    u8 pad08[0x110];
    u8 m_bPanelFlag118; // +0x118
    u8 m_bPanelFlag119; // +0x119
};

struct HudAutoTextObj_t
{
    u8 pad00[0x08];
    bool m_bEnabled; // +0x08
};

struct CHudScriptElementsHost
{
    u8 pad00[0x50];
    CScriptVGuiPanel* m_pPanelVft; // +0x50
    u8 pad58[0x2d0];
    int m_nState328;               // +0x328
    bool m_bFlag32c;               // +0x32c
};

struct CClientScriptHudElementObj
{
    u8 pad00[0x28];
    CScriptVGuiPanel* m_pPanel;    // +0x28
    u8 pad30[0x128];
    HudAutoTextObj_t* m_pAutoText; // +0x158
};

struct SQObjectRui_t
{
    u32 m_nType;  // +0x00
    u32 m_nFlags; // +0x04
    u64 m_uVal;   // +0x08
};

struct SQVMSharedRui_t
{
    u8 pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 pad4430[0x08];
    int m_nErrorFlag;  // +0x4438
};

struct SQVMHandleRui_t
{
    u8 pad00[0x58];
    SQObjectRui_t* m_pStackBase; // +0x58
    SQVMSharedRui_t* m_pShared;  // +0x60
};

extern "C" {
extern void* g_IScriptPanelVftable;
extern void* g_ScriptHudProxyVftable;
extern void* g_CockpitScreenRegeneratorVftable;
extern u8 g_HudElementTypeTag[];

void Panel_SetFlagsHud(CScriptVGuiPanel* pPanel, int nArg, u8 bFlag119, u8 bFlag118);
void sq_pushhudobj_rui(SQVMHandleRui_t* sqvm, void* pObj);

// Hud element trampoline targets
void HudElem_Impl_14097ddc0(void* pElem);
void HudElem_Impl_14097f9b0(void* pElem);
void HudElem_Impl_14097fa60(void* pElem);
void HudElem_Impl_14097fb70(void* pElem);
void HudElem_Impl_1409804a0(void* pElem);
void HudElem_Impl_1409809d0(void* pElem);
void HudElem_Impl_1409816a0(void* pElem);
void HudElem_Impl_140981760(void* pElem);
void HudElem_Impl_140982ff0(void* pElem);
void HudElem_Impl_140984d60(void* pElem);
void HudElem_Impl_140984ee0(void* pElem);
void HudElem_Impl_140985030(void* pElem);
void HudElem_Impl_140986c40(void* pElem);

// Entity-bound HUD Squirrel native implementation targets
int HudEntNative_Impl_140982410(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140982830(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140985250(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140985e20(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140985b60(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140985500(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140985fc0(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140985660(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140985780(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_1409858a0(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_1409859c0(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140986070(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140986150(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140986400(void* pEnt, SQVMHandleRui_t* sqvm);
int HudEntNative_Impl_140980ea0(void* pEnt, SQVMHandleRui_t* sqvm);
int HudCreateNative_Impl_140990120(SQVMHandleRui_t* sqvmA, SQVMHandleRui_t* sqvmB, bool bFlagA, bool bFlagB);

// RUI / HUD Squirrel native implementation targets
int RuiNative_Impl_14099db00(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_140987a30(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_1409a43a0(SQVMHandleRui_t* sqvm, int nMode);
int RuiNative_Impl_1409a4e60(SQVMHandleRui_t* sqvm, int nMode);
int RuiNative_Impl_1409a55d0(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_1409b52e0(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_1409b5510(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_1409a7c60(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_1409a7a40(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_1409b5ca0(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_1409b5f40(SQVMHandleRui_t* sqvm);
int RuiNative_Impl_1409a7e40(SQVMHandleRui_t* sqvm);

// Single-object HUD Squirrel native implementation targets
void HudObjNative_Impl_1409879d0(SQObjectRui_t* pObj);
void HudObjNative_Impl_140987900(SQObjectRui_t* pObj);
bool HudObjNative_Impl_140987150(SQObjectRui_t* pObj);
void* HudObjNative_Impl_14098e080(SQObjectRui_t* pObj);
bool HudObjNative_Impl_140983680(SQObjectRui_t* pObj);
bool HudObjNative_Impl_140983150(SQObjectRui_t* pObj);
bool HudObjNative_Impl_140983250(SQObjectRui_t* pObj);
bool HudObjNative_Impl_1409831d0(SQObjectRui_t* pObj);
}

// @decomp va=0x14095bcc0 symbol=IScriptPanel_ScalarDeletingDtor status=cleaned name=vgui::IScriptPanel::vfunc_0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* IScriptPanel_ScalarDeletingDtor(void** self, u32 flags)
{
    *self = &g_IScriptPanelVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x14095d550 symbol=ScriptHudProxy_ScalarDeletingDtor status=cleaned name=sub_14095d550 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* ScriptHudProxy_ScalarDeletingDtor(void** self, u32 flags)
{
    *self = &g_ScriptHudProxyVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x18);
    }
    return self;
}

// @decomp va=0x140968130 symbol=CockpitScreenRegenerator_ScalarDeletingDtor status=cleaned name=CockpitScreenRegenerator::vfunc_0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CockpitScreenRegenerator_ScalarDeletingDtor(void** self, u32 flags)
{
    *self = &g_CockpitScreenRegeneratorVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x50);
    }
    return self;
}

// @decomp va=0x14097a210 symbol=CHudScriptElements_Reset status=cleaned name=CHudScriptElements::vfunc_4 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudScriptElements_Reset(CHudScriptElementsHost* self)
{
    self->m_nState328 = 0;
    self->m_bFlag32c = false;
    reinterpret_cast<CScriptVGuiPanel*>(&self->m_pPanelVft)->LoadControlSettings(
        "resource/UI/HudScripted_mp.res", nullptr, nullptr, nullptr);
}

// @decomp va=0x14097dd80 symbol=HudElem_Trampoline_97dd80 status=cleaned name=sub_14097dd80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97dd80(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_14097ddc0(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097ecb0 symbol=HudElement_IsAutoTextEnabled status=cleaned name=sub_14097ecb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElement_IsAutoTextEnabled(CClientScriptHudElementObj* self)
{
    HudAutoTextObj_t* pAuto = self->m_pAutoText;
    return pAuto != nullptr && pAuto->m_bEnabled;
}

// @decomp va=0x14097f970 symbol=HudElem_Trampoline_97f970 status=cleaned name=sub_14097f970 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97f970(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_14097f9b0(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097fa20 symbol=HudElem_Trampoline_97fa20 status=cleaned name=sub_14097fa20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97fa20(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_14097fa60(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097fb30 symbol=HudElem_Trampoline_97fb30 status=cleaned name=sub_14097fb30 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97fb30(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_14097fb70(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140980460 symbol=HudElem_Trampoline_980460 status=cleaned name=sub_140980460 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980460(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_1409804a0(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140980990 symbol=HudElem_Trampoline_980990 status=cleaned name=sub_140980990 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980990(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_1409809d0(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140981660 symbol=HudElem_Trampoline_981660 status=cleaned name=sub_140981660 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981660(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_1409816a0(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140981720 symbol=HudElem_Trampoline_981720 status=cleaned name=sub_140981720 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981720(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_140981760(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140982fb0 symbol=HudElem_Trampoline_982fb0 status=cleaned name=sub_140982fb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_982fb0(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_140982ff0(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140984d00 symbol=HudElement_ForwardPanelFlags status=cleaned name=sub_140984d00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_ForwardPanelFlags(CClientScriptHudElementObj* self, int nArg)
{
    CScriptVGuiPanel* pPanel = self->m_pPanel;
    Panel_SetFlagsHud(pPanel, nArg, pPanel->m_bPanelFlag119, pPanel->m_bPanelFlag118);
}

// @decomp va=0x140984d20 symbol=HudElem_Trampoline_984d20 status=cleaned name=sub_140984d20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_984d20(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_140984d60(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140984ea0 symbol=HudElem_Trampoline_984ea0 status=cleaned name=sub_140984ea0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_984ea0(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_140984ee0(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140984ff0 symbol=HudElem_Trampoline_984ff0 status=cleaned name=sub_140984ff0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_984ff0(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_140985030(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140986c00 symbol=HudElem_Trampoline_986c00 status=cleaned name=sub_140986c00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_986c00(void* pObj)
{
    if (pObj)
    {
        void* pElem = ScriptNative::Cast<void>(pObj, pObj, g_HudElementTypeTag);
        if (pElem)
        {
            HudElem_Impl_140986c40(pElem);
            return;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x1409b1590 symbol=SQ_HudEntNative_9b1590 status=cleaned name=sub_1409b1590 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1590(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140982410(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b15e0 symbol=SQ_HudEntNative_9b15e0 status=cleaned name=sub_1409b15e0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b15e0(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140982830(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b17a0 symbol=SQ_HudEntNative_9b17a0 status=cleaned name=sub_1409b17a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b17a0(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140985250(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b17f0 symbol=SQ_HudEntNative_9b17f0 status=cleaned name=sub_1409b17f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b17f0(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140985e20(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1840 symbol=SQ_HudEntNative_9b1840 status=cleaned name=sub_1409b1840 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1840(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140985b60(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1890 symbol=SQ_HudEntNative_9b1890 status=cleaned name=sub_1409b1890 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1890(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140985500(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b18e0 symbol=SQ_HudEntNative_9b18e0 status=cleaned name=sub_1409b18e0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b18e0(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140985fc0(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b19d0 symbol=SQ_HudEntNative_9b19d0 status=cleaned name=sub_1409b19d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b19d0(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140985660(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1a20 symbol=SQ_HudEntNative_9b1a20 status=cleaned name=sub_1409b1a20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1a20(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140985780(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1a70 symbol=SQ_HudEntNative_9b1a70 status=cleaned name=sub_1409b1a70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1a70(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_1409858a0(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1ac0 symbol=SQ_HudEntNative_9b1ac0 status=cleaned name=sub_1409b1ac0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1ac0(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_1409859c0(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1b10 symbol=SQ_HudEntNative_9b1b10 status=cleaned name=sub_1409b1b10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1b10(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140986070(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1b60 symbol=SQ_HudEntNative_9b1b60 status=cleaned name=sub_1409b1b60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1b60(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140986150(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1bb0 symbol=SQ_HudEntNative_9b1bb0 status=cleaned name=sub_1409b1bb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1bb0(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140986400(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1c00 symbol=SQ_HudEntNative_9b1c00 status=cleaned name=sub_1409b1c00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEntNative_9b1c00(SQVMHandleRui_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
    {
        return -1;
    }
    int nRet = HudEntNative_Impl_140980ea0(pEnt, sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1eb0 symbol=SQ_HudCreateNative_9b1eb0 status=cleaned name=sub_1409b1eb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudCreateNative_9b1eb0(SQVMHandleRui_t* sqvm)
{
    int nRet = HudCreateNative_Impl_140990120(sqvm, sqvm, true, false);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1ef0 symbol=SQ_HudCreateNative_9b1ef0 status=cleaned name=sub_1409b1ef0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudCreateNative_9b1ef0(SQVMHandleRui_t* sqvm)
{
    int nRet = HudCreateNative_Impl_140990120(sqvm, sqvm, true, true);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1f30 symbol=SQ_HudCreateNative_9b1f30 status=cleaned name=sub_1409b1f30 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudCreateNative_9b1f30(SQVMHandleRui_t* sqvm)
{
    int nRet = HudCreateNative_Impl_140990120(sqvm, sqvm, false, false);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b1f70 symbol=SQ_HudCreateNative_9b1f70 status=cleaned name=sub_1409b1f70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudCreateNative_9b1f70(SQVMHandleRui_t* sqvm)
{
    int nRet = HudCreateNative_Impl_140990120(sqvm, sqvm, false, true);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b3160 symbol=SQ_RuiNative_9b3160 status=cleaned name=sub_1409b3160 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b3160(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_14099db00(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b47b0 symbol=SQ_RuiNative_9b47b0 status=cleaned name=sub_1409b47b0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b47b0(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_140987a30(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b4e60 symbol=SQ_RuiNative_9b4e60 status=cleaned name=sub_1409b4e60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b4e60(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a43a0(sqvm, 0);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b4ea0 symbol=SQ_RuiNative_9b4ea0 status=cleaned name=sub_1409b4ea0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b4ea0(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a4e60(sqvm, 0);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b4ee0 symbol=SQ_RuiNative_9b4ee0 status=cleaned name=sub_1409b4ee0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b4ee0(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a43a0(sqvm, 1);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b4f20 symbol=SQ_RuiNative_9b4f20 status=cleaned name=sub_1409b4f20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b4f20(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a4e60(sqvm, 1);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b4f60 symbol=SQ_RuiNative_9b4f60 status=cleaned name=sub_1409b4f60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b4f60(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a43a0(sqvm, 2);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b4fa0 symbol=SQ_RuiNative_9b4fa0 status=cleaned name=sub_1409b4fa0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b4fa0(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a4e60(sqvm, 2);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b4fe0 symbol=SQ_RuiNative_9b4fe0 status=cleaned name=sub_1409b4fe0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b4fe0(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a43a0(sqvm, 3);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b5020 symbol=SQ_RuiNative_9b5020 status=cleaned name=sub_1409b5020 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b5020(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a4e60(sqvm, 3);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b5060 symbol=SQ_RuiNative_9b5060 status=cleaned name=sub_1409b5060 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b5060(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a55d0(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b54d0 symbol=SQ_RuiNative_9b54d0 status=cleaned name=sub_1409b54d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b54d0(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409b52e0(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b5700 symbol=SQ_RuiNative_9b5700 status=cleaned name=sub_1409b5700 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b5700(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409b5510(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b5c20 symbol=SQ_RuiNative_9b5c20 status=cleaned name=sub_1409b5c20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b5c20(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a7c60(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b5c60 symbol=SQ_RuiNative_9b5c60 status=cleaned name=sub_1409b5c60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b5c60(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a7a40(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b5f00 symbol=SQ_RuiNative_9b5f00 status=cleaned name=sub_1409b5f00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b5f00(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409b5ca0(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b61a0 symbol=SQ_RuiNative_9b61a0 status=cleaned name=sub_1409b61a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b61a0(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409b5f40(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b67c0 symbol=SQ_RuiNative_9b67c0 status=cleaned name=sub_1409b67c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_RuiNative_9b67c0(SQVMHandleRui_t* sqvm)
{
    int nRet = RuiNative_Impl_1409a7e40(sqvm);
    if (sqvm->m_pShared->m_nErrorFlag)
    {
        ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
        return -1;
    }
    return nRet;
}

// @decomp va=0x1409b7520 symbol=SQ_HudObjNative_9b7520 status=cleaned name=sub_1409b7520 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudObjNative_9b7520(SQVMHandleRui_t* sqvm)
{
    SQObjectRui_t obj = sqvm->m_pStackBase[1];
    SQObjectRui_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    bool bRes = HudObjNative_Impl_140987150(pObj);
    ScriptNative::PushBool(sqvm, bRes);
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 1;
    }
    ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}

// @decomp va=0x1409b7b20 symbol=SQ_HudObjNative_9b7b20 status=cleaned name=sub_1409b7b20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudObjNative_9b7b20(SQVMHandleRui_t* sqvm)
{
    SQObjectRui_t obj = sqvm->m_pStackBase[1];
    SQObjectRui_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    void* pRes = HudObjNative_Impl_14098e080(pObj);
    sq_pushhudobj_rui(sqvm, pRes);
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 1;
    }
    ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}

// @decomp va=0x1409b7ff0 symbol=SQ_HudObjNative_9b7ff0 status=cleaned name=sub_1409b7ff0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudObjNative_9b7ff0(SQVMHandleRui_t* sqvm)
{
    SQObjectRui_t obj = sqvm->m_pStackBase[1];
    SQObjectRui_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    bool bRes = HudObjNative_Impl_140983680(pObj);
    ScriptNative::PushBool(sqvm, bRes);
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 1;
    }
    ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}

// @decomp va=0x1409b83c0 symbol=SQ_HudObjNative_9b83c0 status=cleaned name=sub_1409b83c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudObjNative_9b83c0(SQVMHandleRui_t* sqvm)
{
    SQObjectRui_t obj = sqvm->m_pStackBase[1];
    SQObjectRui_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    bool bRes = HudObjNative_Impl_140983150(pObj);
    ScriptNative::PushBool(sqvm, bRes);
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 1;
    }
    ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}

// @decomp va=0x1409b8430 symbol=SQ_HudObjNative_9b8430 status=cleaned name=sub_1409b8430 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudObjNative_9b8430(SQVMHandleRui_t* sqvm)
{
    SQObjectRui_t obj = sqvm->m_pStackBase[1];
    SQObjectRui_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    bool bRes = HudObjNative_Impl_140983250(pObj);
    ScriptNative::PushBool(sqvm, bRes);
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 1;
    }
    ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}

// @decomp va=0x1409b84a0 symbol=SQ_HudObjNative_9b84a0 status=cleaned name=sub_1409b84a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudObjNative_9b84a0(SQVMHandleRui_t* sqvm)
{
    SQObjectRui_t obj = sqvm->m_pStackBase[1];
    SQObjectRui_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    bool bRes = HudObjNative_Impl_1409831d0(pObj);
    ScriptNative::PushBool(sqvm, bRes);
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 1;
    }
    ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}
