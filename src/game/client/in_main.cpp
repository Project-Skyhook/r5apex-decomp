#include "tier0/platform.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client input interfaces and structures (CInput)
// ---------------------------------------------------------------------------

class IClientMode
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void vf28() = 0;
    virtual void vf30() = 0;
    virtual void vf38() = 0;
    virtual void vf40(int arg) = 0;
    virtual void vf48() = 0;
    virtual void vf50() = 0;
    virtual void vf58() = 0;
    virtual void vf60() = 0;
    virtual void vf68() = 0;
    virtual void vf70() = 0;
    virtual int BindingEvent(void* evt) = 0;
    virtual void vf80() = 0;
    virtual void vf88() = 0;
    virtual void vf90() = 0;
    virtual void vf98() = 0;
    virtual void vfa0() = 0;
    virtual void vfa8() = 0;
    virtual void vfb0() = 0;
    virtual void vfb8() = 0;
    virtual void vfc0() = 0;
    virtual void vfc8() = 0;
    virtual void vfd0() = 0;
    virtual void vfd8() = 0;
    virtual void vfe0() = 0;
    virtual void vfe8() = 0;
    virtual void vff0() = 0;
    virtual void vff8() = 0;
    virtual void vf100() = 0;
    virtual bool IsControllerModeActive() = 0;
};

class ICameraManager
{
public:
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void vf28() = 0;
    virtual void vf30() = 0;
    virtual void vf38() = 0;
    virtual void vf40() = 0;
    virtual void vf48() = 0;
    virtual void vf50() = 0;
    virtual void vf58() = 0;
    virtual void vf60() = 0;
    virtual void vf68() = 0;
    virtual void UpdateCamera(void* target, int a2, int a3) = 0;
};

class IInputSystem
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
    virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void GetCursorPos(int* x, int* y) = 0;
};

struct ConVarRef
{
    u8 pad0[0x6c];
    int m_nValue;
};

struct AbilityBindingPair_t
{
    char m_szUpBinding[0x20];
    char m_szBindingCount[0x20];
};

struct PerUserInput_t
{
    u8 pad0[0x09];
    bool m_bLookSpringActive;
    u8 pad1[0x01];
    bool m_bControllerModeActive;
    u8 pad2[0x0c];
    int m_nMouseAccumX;
    int m_nMouseAccumY;
    float m_flJoystickSampleTime;
    float m_flKeyboardSampleTime;
    u8 pad3[0x0c];
    float m_flLatestSidearmSwapTime;
    float m_flLatestOrdnanceSwapTime;
    float m_flSidearmQuickSelectPressTime;
    float m_flOffhandQuickSelectPressTime;
    u8 pad4[0x48];
    bool m_fCameraInThirdPerson;
    bool m_fCameraMovingWithMouse;
    bool m_fCameraDistanceMove;
    u8 pad5[0x01];
    Vector m_vecCameraOffset;
    bool m_fCameraInterceptingMouse;
    u8 pad6[0x13];
    float m_flCameraShoulderCollisionLerp;
    u8 pad7[0x14];
    int m_nWeaponModInput0;
    int m_nWeaponModInput1;
    int m_nWeaponModInput2;
    u8 pad8[0x18];
    float m_flThirdPersonShoulderLerp;
    int m_nCameraThirdDataFlags;
    u8 pad9[0x7c];
    int m_nSelectedWeaponSubType;
    int m_nSelectedWeapon;
    bool m_bCycleWeapon;
    bool m_bOffhandQuickSelect;
    u8 pad10[0x02];
    int m_nCustomWeaponActivity;
    bool m_bOffhandWeaponActivated;
    u8 pad11[0x07];
    void* m_pCameraThirdData;
    int m_nCameraShoulderCollisionState;
    u8 pad12[0x10];
    int m_nLookStickX;
    int m_nLookStickY;
    bool m_bLookStickDebouncing;
    u8 pad13[0x03];
    int m_nLookStickDebounceX;
    int m_nLookStickDebounceY;
    u8 pad14[0x54];
    float m_flBigMapZoomScale;
    Vector2D m_vecBigMapZoomAnchor;
    AbilityBindingPair_t m_AbilityBindings[24][2];
    u8 pad15[0x18];
};

static_assert(sizeof(PerUserInput_t) == 0xe30, "PerUserInput_t size mismatch");

struct CInput
{
    PerUserInput_t m_PerUser[1];
    u8 pad_e30[0x18];
    void* m_pCameraThirdTarget;
};

extern "C" {
extern IClientMode* g_pClientMode;
extern ICameraManager* g_pCameraManager;
extern IInputSystem* g_pInputSystem_14D413E30;
extern ConVarRef* g_pCvarCameraThird;
extern ConVarRef* g_pCvarScriptedInput;
}

// @decomp va=0x140648610 symbol=CInput_SetSidearmQuickSelectPressTime status=cleaned name=CInput::SetSidearmQuickSelectPressTime subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_SetSidearmQuickSelectPressTime(CInput* self)
{
    return self->m_PerUser[0].m_flSidearmQuickSelectPressTime;
}

// @decomp va=0x1406fd060 symbol=CInput_Joystick_SetSampleTime status=cleaned name=CInput::Joystick_SetSampleTime subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_Joystick_SetSampleTime(CInput* self, float flTime)
{
    self->m_PerUser[0].m_flJoystickSampleTime = flTime;
}

// @decomp va=0x1407013a0 symbol=CInput_SetLatestSidearmSwapTime status=cleaned name=CInput::SetLatestSidearmSwapTime subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_SetLatestSidearmSwapTime(CInput* self)
{
    return self->m_PerUser[0].m_flLatestSidearmSwapTime;
}

// @decomp va=0x1407013b0 symbol=CInput_GetLatestOrdnanceSwapTime status=cleaned name=CInput::GetLatestOrdnanceSwapTime subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_GetLatestOrdnanceSwapTime(CInput* self, float flTime)
{
    self->m_PerUser[0].m_flLatestSidearmSwapTime = flTime;
}

// @decomp va=0x1407013c0 symbol=CInput_SetLatestOrdnanceSwapTime status=cleaned name=CInput::SetLatestOrdnanceSwapTime subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_SetLatestOrdnanceSwapTime(CInput* self)
{
    return self->m_PerUser[0].m_flLatestOrdnanceSwapTime;
}

// @decomp va=0x1407013d0 symbol=CInput_GetSidearmQuickSelectPressTime status=cleaned name=CInput::GetSidearmQuickSelectPressTime subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_GetSidearmQuickSelectPressTime(CInput* self, float flTime)
{
    self->m_PerUser[0].m_flLatestOrdnanceSwapTime = flTime;
}

// @decomp va=0x1407013e0 symbol=CInput_GetOffhandQuickSelectPressTime status=cleaned name=CInput::GetOffhandQuickSelectPressTime subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_GetOffhandQuickSelectPressTime(CInput* self, float flTime)
{
    self->m_PerUser[0].m_flSidearmQuickSelectPressTime = flTime;
}

// @decomp va=0x1407013f0 symbol=CInput_SetOffhandQuickSelectPressTime status=cleaned name=CInput::SetOffhandQuickSelectPressTime subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_SetOffhandQuickSelectPressTime(CInput* self)
{
    return self->m_PerUser[0].m_flOffhandQuickSelectPressTime;
}

// @decomp va=0x140701400 symbol=CInput_SetButtonPairLink status=cleaned name=CInput::SetButtonPairLink subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_SetButtonPairLink(CInput* self, float flTime)
{
    self->m_PerUser[0].m_flOffhandQuickSelectPressTime = flTime;
}

// @decomp va=0x140702080 symbol=CInput_IN_SetSampleTime status=cleaned name=CInput::IN_SetSampleTime subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_IN_SetSampleTime(CInput* self, float flTime)
{
    self->m_PerUser[0].m_flKeyboardSampleTime = flTime;
}

// @decomp va=0x1406fae10 symbol=CInput_CAM_SetCameraShoulderCollisionLerp status=cleaned name=CInput::CAM_SetCameraShoulderCollisionLerp subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_SetCameraShoulderCollisionLerp(CInput* self, int nState)
{
    self->m_PerUser[0].m_nCameraShoulderCollisionState = nState;
}

// @decomp va=0x140701830 symbol=CInput_SetOffhandWeaponActivatedInput status=cleaned name=CInput::SetOffhandWeaponActivatedInput subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_SetOffhandWeaponActivatedInput(CInput* self, bool bActivated)
{
    self->m_PerUser[0].m_bOffhandWeaponActivated = bActivated;
}

// @decomp va=0x1407018d0 symbol=CInput_SetCustomWeaponActivity status=cleaned name=CInput__SetCustomWeaponActivity subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_SetCustomWeaponActivity(CInput* self, int nActivity)
{
    self->m_PerUser[0].m_nCustomWeaponActivity = nActivity;
}

// @decomp va=0x140702970 symbol=CInput_UpdateCycleWeapon status=cleaned name=CInput::UpdateCycleWeapon subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_UpdateCycleWeapon(CInput* self)
{
    self->m_PerUser[0].m_bCycleWeapon = true;
}

// @decomp va=0x140702980 symbol=CInput_SetOffhandQuickSelect status=cleaned name=CInput::SetOffhandQuickSelect subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_SetOffhandQuickSelect(CInput* self)
{
    self->m_PerUser[0].m_bOffhandQuickSelect = true;
}

// @decomp va=0x1406fcea0 symbol=CInput_CAM_GetCameraShoulderCollisionLerp status=cleaned name=CInput::CAM_GetCameraShoulderCollisionLerp subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_GetCameraShoulderCollisionLerp(CInput* self, float flLerp)
{
    self->m_PerUser[0].m_flCameraShoulderCollisionLerp = flLerp;
}

// @decomp va=0x1406fceb0 symbol=CInput_AddIKGroundContactInfo status=cleaned name=CInput::AddIKGroundContactInfo subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_AddIKGroundContactInfo(CInput* self)
{
    return self->m_PerUser[0].m_flCameraShoulderCollisionLerp;
}

// @decomp va=0x1407018e0 symbol=CInput_SetBigMapZoomScale status=cleaned name=CInput::SetBigMapZoomScale subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_SetBigMapZoomScale(CInput* self, float flScale)
{
    self->m_PerUser[0].m_flBigMapZoomScale = flScale;
}

// @decomp va=0x1407018f0 symbol=CInput_GetBigMapZoomScale status=cleaned name=CInput::GetBigMapZoomScale subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_GetBigMapZoomScale(CInput* self)
{
    return self->m_PerUser[0].m_flBigMapZoomScale;
}

// @decomp va=0x140705eb0 symbol=CInput_CAM_IsThirdPersonShoulderView status=cleaned name=CInput::CAM_IsThirdPersonShoulderView subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_CAM_IsThirdPersonShoulderView(CInput* self)
{
    return self->m_PerUser[0].m_flThirdPersonShoulderLerp;
}

// @decomp va=0x140702960 symbol=CInput_MakeWeaponSelection status=cleaned name=CInput::MakeWeaponSelection subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_MakeWeaponSelection(CInput* self, int nWeapon, int nSubType)
{
    self->m_PerUser[0].m_nSelectedWeaponSubType = nSubType;
    self->m_PerUser[0].m_nSelectedWeapon = nWeapon;
}

// @decomp va=0x1406fcd70 symbol=CInput_CAM_StartDistance status=cleaned name=CInput::CAM_StartDistance subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_StartDistance(CInput* self)
{
    self->m_PerUser[0].m_fCameraDistanceMove = false;
    self->m_PerUser[0].m_fCameraInThirdPerson = false;
}

// @decomp va=0x140705ea0 symbol=CInput_ClearScriptedInput status=cleaned name=CInput::ClearScriptedInput subsys=client_entities
extern "C" DECOMP_NOINLINE float CInput_ClearScriptedInput(CInput* self)
{
    (void)self;
    return (float)g_pCvarScriptedInput->m_nValue;
}

// @decomp va=0x140701900 symbol=CInput_SetBigMapZoomAnchor status=cleaned name=CInput::SetBigMapZoomAnchor subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_SetBigMapZoomAnchor(CInput* self, const Vector2D* pAnchor)
{
    self->m_PerUser[0].m_vecBigMapZoomAnchor.x = pAnchor->x;
    self->m_PerUser[0].m_vecBigMapZoomAnchor.y = pAnchor->y;
}

// @decomp va=0x140705e80 symbol=CInput_CAM_SetCameraThirdData status=cleaned name=CInput::CAM_SetCameraThirdData subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_SetCameraThirdData(CInput* self, int nFlags)
{
    if (!g_pCvarCameraThird->m_nValue)
    {
        self->m_PerUser[0].m_nCameraThirdDataFlags |= nFlags;
    }
}

// @decomp va=0x140701410 symbol=CInput_SetWeaponModInput status=cleaned name=CInput::SetWeaponModInput subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_SetWeaponModInput(CInput* self, int a, int b, int c)
{
    self->m_PerUser[0].m_nWeaponModInput0 = a;
    self->m_PerUser[0].m_nWeaponModInput1 = b;
    self->m_PerUser[0].m_nWeaponModInput2 = c;
}

// @decomp va=0x1406fce10 symbol=CInput_CAM_InterceptingMouse status=cleaned name=CInput::CAM_InterceptingMouse subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_InterceptingMouse(CInput* self)
{
    self->m_PerUser[0].m_fCameraInterceptingMouse = false;
    self->m_PerUser[0].m_fCameraDistanceMove = false;
    self->m_PerUser[0].m_fCameraInThirdPerson = false;
}

// @decomp va=0x140702000 symbol=CInput_BindingEvent status=cleaned name=CInput::BindingEvent subsys=client_entities
extern "C" DECOMP_NOINLINE int CInput_BindingEvent(CInput* self, void* pEvent)
{
    (void)self;
    if (g_pClientMode)
    {
        return g_pClientMode->BindingEvent(pEvent);
    }
    return 1;
}

// @decomp va=0x1406fce60 symbol=CInput_CAM_SetCameraOffset status=cleaned name=CInput::CAM_SetCameraOffset subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_SetCameraOffset(CInput* self, Vector* pOutOffset)
{
    pOutOffset->x = self->m_PerUser[0].m_vecCameraOffset.x;
    pOutOffset->y = self->m_PerUser[0].m_vecCameraOffset.y;
    pOutOffset->z = self->m_PerUser[0].m_vecCameraOffset.z;
}

// @decomp va=0x1406fce80 symbol=CInput_CAM_ToThirdPerson status=cleaned name=CInput::CAM_ToThirdPerson subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_ToThirdPerson(CInput* self, const Vector* pOffset)
{
    self->m_PerUser[0].m_vecCameraOffset.x = pOffset->x;
    self->m_PerUser[0].m_vecCameraOffset.y = pOffset->y;
    self->m_PerUser[0].m_vecCameraOffset.z = pOffset->z;
}

// @decomp va=0x140706fc0 symbol=CInput_CAM_Think status=cleaned name=CInput::CAM_Think subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_Think(CInput* self, int a2, int a3)
{
    g_pCameraManager->UpdateCamera(self->m_pCameraThirdTarget, a2, a3);
}

// @decomp va=0x1406fc060 symbol=CInput_CAM_CameraThirdThink status=cleaned name=CInput::CAM_CameraThirdThink subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_CAM_CameraThirdThink(CInput* self, void* pData, const Vector* pOffset)
{
    self->m_PerUser[0].m_pCameraThirdData = pData;
    self->m_PerUser[0].m_vecCameraOffset.x = pOffset->x;
    self->m_PerUser[0].m_vecCameraOffset.y = pOffset->y;
    self->m_PerUser[0].m_vecCameraOffset.z = pOffset->z;
}

// @decomp va=0x140701e90 symbol=CInput_GetLatestSidearmSwapTime status=cleaned name=CInput::GetLatestSidearmSwapTime subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_GetLatestSidearmSwapTime(CInput* self, int nSlot)
{
    PerUserInput_t* pUser = (nSlot == -1) ? &self->m_PerUser[0] : &self->m_PerUser[nSlot];
    pUser->m_bLookStickDebouncing = false;
    pUser->m_nLookStickDebounceX = 0;
    pUser->m_nLookStickDebounceY = 0;
}

// @decomp va=0x140701d60 symbol=CInput_GetAbilityUpBinding status=cleaned name=CInput::GetAbilityUpBinding subsys=client_entities
extern "C" DECOMP_NOINLINE const char* CInput_GetAbilityUpBinding(CInput* self, int nSlot, int nIndex, int nSubIndex)
{
    PerUserInput_t* pUser = (nSlot == -1) ? &self->m_PerUser[0] : &self->m_PerUser[nSlot];
    return pUser->m_AbilityBindings[nIndex][nSubIndex].m_szUpBinding;
}

// @decomp va=0x140701d90 symbol=CInput_GetAbilityBindingCount status=cleaned name=CInput::GetAbilityBindingCount subsys=client_entities
extern "C" DECOMP_NOINLINE const char* CInput_GetAbilityBindingCount(CInput* self, int nSlot, int nIndex, int nSubIndex)
{
    PerUserInput_t* pUser = (nSlot == -1) ? &self->m_PerUser[0] : &self->m_PerUser[nSlot];
    return pUser->m_AbilityBindings[nIndex][nSubIndex].m_szBindingCount;
}

// @decomp va=0x140706fe0 symbol=CInput_GetLookSpring status=cleaned name=CInput::GetLookSpring subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_GetLookSpring(CInput* self)
{
    if (self->m_PerUser[0].m_bLookSpringActive)
    {
        self->m_PerUser[0].m_nMouseAccumX = 0;
        self->m_PerUser[0].m_nMouseAccumY = 0;
        int x, y;
        g_pInputSystem_14D413E30->GetCursorPos(&x, &y);
    }
}

// @decomp va=0x1406fd070 symbol=CInput_ControllerModeActive status=cleaned name=CInput::ControllerModeActive subsys=client_entities
extern "C" DECOMP_NOINLINE bool CInput_ControllerModeActive(CInput* self)
{
    return g_pClientMode->IsControllerModeActive() && self->m_PerUser[0].m_bControllerModeActive;
}

// @decomp va=0x140701e50 symbol=CInput_ClearLookStickDebounce status=cleaned name=CInput::ClearLookStickDebounce subsys=client_entities
extern "C" DECOMP_NOINLINE void CInput_ClearLookStickDebounce(CInput* self, int nSlot)
{
    PerUserInput_t* pUser = (nSlot == -1) ? &self->m_PerUser[0] : &self->m_PerUser[nSlot];
    pUser->m_nLookStickDebounceY = pUser->m_nLookStickY;
    pUser->m_nLookStickDebounceX = pUser->m_nLookStickX;
    pUser->m_bLookStickDebouncing = true;
}
