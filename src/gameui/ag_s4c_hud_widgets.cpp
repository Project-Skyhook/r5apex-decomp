// @decomp-ltcg
// HUD button state/input/think handlers, progress bar entity binding, binding
// cleanup, entity animation flag check, and button disable helper.

#include "tier0/platform.h"

namespace AgS4cHudWidgets
{

struct HudButtonPanel
{
    void** vtable;
    void SetAlpha(s32 alpha)
    {
        typedef void (*Fn)(HudButtonPanel*, s32);
        (*(Fn*)((u8*)vtable + 0x88))(this, alpha);
    }
    const char* GetName()
    {
        typedef const char* (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0xC0))(this);
    }
    void SetEnabled(bool enabled)
    {
        typedef void (*Fn)(HudButtonPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x1F0))(this, enabled);
    }
    bool IsDepressed()
    {
        typedef bool (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x1F8))(this);
    }
    bool HasFocus()
    {
        typedef bool (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x230))(this);
    }
    bool IsProgressBar()
    {
        typedef bool (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x630))(this);
    }
    void SetSelected(bool selected)
    {
        typedef void (*Fn)(HudButtonPanel*, bool);
        (*(Fn*)((u8*)vtable + 0x8C8))(this, selected);
    }
    bool IsSelected()
    {
        typedef bool (*Fn)(HudButtonPanel*);
        return (*(Fn*)((u8*)vtable + 0x8D0))(this);
    }
    void SetStateSlot(s32 slot, bool flag)
    {
        typedef void (*Fn)(HudButtonPanel*, s32, bool);
        (*(Fn*)((u8*)vtable + 0x9A8))(this, slot, flag);
    }
    u8    pad_008[0x308];
    u32   m_hProgressEntity; // +0x310
    u8    pad_314[0x174];
    u8    m_bForceHandle;    // +0x488
    u8    pad_489[0x07];
    s32   m_nThinkMode;      // +0x490
    s32   m_nActionType;     // +0x494
    u8    pad_498[0x70];
    s32   m_nRepeatCount;    // +0x508
    float m_flNextRepeat;    // +0x50C
};

struct HudCtx
{
    u8    pad_00[0xFA20];
    void* m_pScriptState; // +0xFA20
};

struct HudElemWrapper
{
    u8              pad_00[0x28];
    HudButtonPanel* m_pPanel;   // +0x28
    u8              pad_30[0x08];
    HudCtx*         m_pCtx;     // +0x38
    u8              pad_40[0x228];
    u32*            m_pBinding; // +0x268
};

struct SoundEntRef
{
    u8  pad_00[0x08];
    u32 m_nRef; // +0x08
};

struct EntityObj
{
    void** vtable;
    void* GetBaseAnim()
    {
        typedef void* (*Fn)(EntityObj*);
        return (*(Fn*)((u8*)vtable + 0x30))(this);
    }
    u8  pad_008[0x30];
    u32 m_nEntIndex; // +0x38
};

struct EntitySlot
{
    u8         pad_00[0x08];
    EntityObj* m_pEntity; // +0x08
    u8         pad_10[0x10];
}; // size 0x20

struct EntitySlotAlt
{
    u8         pad_00[0x28];
    EntityObj* m_pEntity; // +0x28
};

struct BaseAnimObj
{
    u8    pad_00[0x2220];
    void* m_pData; // +0x2220
};

struct EngineCheckIface
{
    void** vtable;
    bool CheckFlagC28(void* data)
    {
        typedef bool (*Fn)(EngineCheckIface*, void*);
        return (*(Fn*)((u8*)vtable + 0xC28))(this, data);
    }
};

struct ILocalizeIface
{
    void** vtable;
    const char* Find(const char* token)
    {
        typedef const char* (*Fn)(ILocalizeIface*, const char*);
        return (*(Fn*)((u8*)vtable + 0x58))(this, token);
    }
    void ConvertANSIToUnicode(const char* ansi, u16* unicode, s32 bufBytes)
    {
        typedef void (*Fn)(ILocalizeIface*, const char*, u16*, s32);
        (*(Fn*)((u8*)vtable + 0x70))(this, ansi, unicode, bufBytes);
    }
};

extern "C"
{
    extern u8                g_bGlobalInputFlag;   // 0x14d410873
    extern ILocalizeIface*   g_pLocalize;          // 0x14d40b388
    extern u8                g_EntitySlotsBase[];  // 0x141f33f50
    extern EngineCheckIface* g_pEngineCheck;       // 0x14d415040
    extern void              Warning_1408ddb70(const char* fmt, ...);
    extern void              HudButton_FinishSetSelected_140948760(HudButtonPanel* self);
    extern s32               KeyCode_ToButton_1402298b0(s32 code);
    extern bool              HudButton_HandleKey_140926900(HudButtonPanel* self, s32 btn, bool flag);
    extern void              HudButton_BaseKeyPressed_140499fa0(HudButtonPanel* self, s32 code);
    extern void              HudButton_TriggerAction_1409447e0(HudButtonPanel* self);
    extern s32               HudButton_GetActionState_140944f10(HudButtonPanel* self);
    extern double            Plat_FloatTime_140466c00();
    extern void              HudButton_BaseThink_1404c6a70(HudButtonPanel* self);
    extern void              Binding_Unregister_140b34440(void* table, void* binding);
    extern void              CRT_delete_sized_14117fcf0(void* ptr, size_t size);
    extern void*             __dynamic_cast_14119fa5c(void* ptr, s32 vfdelta, void* srcType, void* dstType, s32 isRef);
    extern u8                g_SrcType_142883450;  // 0x142883450
    extern u8                g_DstType_14288dc98;  // 0x14288dc98
}

// @decomp va=0x140948870 symbol=HudButton_SetSelectedState status=cleaned name=shared_vfunc_948870 subsys=hud_and_rui
extern "C" void HudButton_SetSelectedState(HudButtonPanel* self, bool selected)
{
    if (self->HasFocus())
        self->SetAlpha(0);

    if (selected)
    {
        self->SetStateSlot(1, true);
        self->SetStateSlot(3, false);
        self->SetStateSlot(2, false);
    }
    else
    {
        self->SetStateSlot(1, false);
        self->SetStateSlot(3, false);
        self->SetStateSlot(2, true);
    }
    HudButton_FinishSetSelected_140948760(self);
}

// @decomp va=0x140948940 symbol=HudButton_OnKeyCodePressed status=cleaned name=shared_vfunc_948940 subsys=hud_and_rui
extern "C" void HudButton_OnKeyCodePressed(HudButtonPanel* self, s32 code)
{
    bool force = (self->m_bForceHandle != 0 || g_bGlobalInputFlag != 0);
    if (self->HasFocus() && force)
    {
        if (HudButton_HandleKey_140926900(self, KeyCode_ToButton_1402298b0(code), false))
            return;
    }

    bool wasSelected = self->IsSelected();
    HudButton_BaseKeyPressed_140499fa0(self, code);
    if (wasSelected && !self->IsSelected())
    {
        self->SetSelected(true);
    }
}

// @decomp va=0x1409468b0 symbol=HudButton_OnThink status=cleaned name=shared_vfunc_9468b0 subsys=hud_and_rui
extern "C" void HudButton_OnThink(HudButtonPanel* self)
{
    switch (self->m_nThinkMode)
    {
    case 1:
        self->SetEnabled(true);
        break;
    case 2:
        if (self->IsDepressed())
            HudButton_TriggerAction_1409447e0(self);
        break;
    }

    if (self->m_nActionType == 10 && HudButton_GetActionState_140944f10(self) == 2)
    {
        float now = (float)Plat_FloatTime_140466c00();
        if (now > self->m_flNextRepeat + 0.08f)
        {
            self->m_nRepeatCount++;
            self->m_flNextRepeat = now;
        }
    }

    HudButton_BaseThink_1404c6a70(self);
}

// @decomp va=0x140980230 symbol=HudProgressBar_SetEntity status=cleaned name=HudProgressBar_SetEntity subsys=hud_and_rui
extern "C" void HudProgressBar_SetEntity(HudElemWrapper* elem, SoundEntRef* ent)
{
    if (!elem->m_pPanel->IsProgressBar())
    {
        Warning_1408ddb70("Hud element is not a progress bar. (%s)", elem->m_pPanel->GetName());
        return;
    }
    if (ent)
        elem->m_pPanel->m_hProgressEntity = ent->m_nRef;
    else
        elem->m_pPanel->m_hProgressEntity = 0xFFFFFFFFu;
}

// @decomp va=0x140986c40 symbol=HudElement_ClearBindingHandler status=cleaned name=HudElement_ClearBindingHandler subsys=hud_and_rui
extern "C" void HudElement_ClearBindingHandler(HudElemWrapper* elem)
{
    u32* binding = elem->m_pBinding;
    if (!binding)
    {
        Warning_1408ddb70("Tried to clear binding handler on hud element that has no binding handler");
        binding = elem->m_pBinding;
        if (!binding)
        {
            elem->m_pBinding = nullptr;
            return;
        }
    }
    if (*binding & 0x08000000u)
    {
        void* state = elem->m_pCtx->m_pScriptState;
        void* vm = *(void**)((u8*)state + 0x08);
        void* ss = *(void**)((u8*)vm + 0x60);
        Binding_Unregister_140b34440((u8*)ss + 0x4050, binding);
    }
    CRT_delete_sized_14117fcf0(binding, 0x10);
    elem->m_pBinding = nullptr;
}

// @decomp va=0x1409a8320 symbol=Hud_CheckEntityFlagC28 status=cleaned name=Hud_CheckEntityFlagC28 subsys=hud_and_rui
extern "C" bool Hud_CheckEntityFlagC28(s32 entIndex)
{
    EntityObj* ent = nullptr;
    s32 shifted = entIndex + 1;
    if (shifted <= -2)
    {
        s32 idx = 0x3FFE - shifted;
        ent = ((EntitySlot*)(g_EntitySlotsBase + (s64)idx * 0x20))->m_pEntity;
    }
    else if (shifted >= 0)
    {
        ent = ((EntitySlotAlt*)(g_EntitySlotsBase + (s64)entIndex * 0x20))->m_pEntity;
    }
    if (!ent)
        return false;
    BaseAnimObj* anim = (BaseAnimObj*)ent->GetBaseAnim();
    if (!anim)
        return false;
    return g_pEngineCheck->CheckFlagC28(anim->m_pData);
}

// @decomp va=0x1409447e0 symbol=Demo_DisableButton status=cleaned name=Demo_DisableButton subsys=hud_and_rui
extern "C" void Demo_DisableButton(void* panel)
{
    HudButtonPanel* btn = (HudButtonPanel*)__dynamic_cast_14119fa5c(panel, 0, &g_SrcType_142883450, &g_DstType_14288dc98, 0);
    if (btn)
    {
        btn->SetEnabled(false);
        const char* localized = g_pLocalize->Find("#L4D360UI_MainMenu_DemoVersion");
        if (!localized)
            localized = "";
        u16 wideBuf[0x100];
        g_pLocalize->ConvertANSIToUnicode(localized, wideBuf, sizeof(wideBuf));
    }
}

} // namespace AgS4cHudWidgets
