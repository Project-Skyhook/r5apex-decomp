// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_140941140(void* self);
extern "C" void DestroyObject_140944CA0(void* self);
extern "C" void DestroyObject_140973670(void* self);
extern "C" void DestroyObject_14049E930(void* self);
extern "C" void DestroyObject_14097D7E0(void* self);

// @decomp va=0x140941100 symbol=BaseModUI_GenericPanelList_ScalarDelete_140941100 status=cleaned name=BaseModUI::GenericPanelList::vfunc_37 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* BaseModUI_GenericPanelList_ScalarDelete_140941100(void* self, unsigned flags)
{
    DestroyObject_140941140(self);
    if (flags & 1)
        SizedDelete(self, 0x3D0);
    return self;
}

// @decomp va=0x140944ad0 symbol=BaseModUI_BaseModHybridButton_ScalarDelete_140944AD0 status=cleaned name=BaseModUI::BaseModHybridButton::vfunc_37 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* BaseModUI_BaseModHybridButton_ScalarDelete_140944AD0(void* self, unsigned flags)
{
    DestroyObject_140944CA0(self);
    if (flags & 1)
        SizedDelete(self, 0x6C0);
    return self;
}

// @decomp va=0x14096fc90 symbol=HudAutoText_CountdownTime_ScalarDelete_14096FC90 status=cleaned name=HudAutoText_CountdownTime::VectorDeletingDestructor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* HudAutoText_CountdownTime_ScalarDelete_14096FC90(void* self, unsigned flags)
{
    DestroyObject_140973670(self);
    if (flags & 1)
        SizedDelete(self, 0x38);
    return self;
}

// @decomp va=0x140970320 symbol=HudAutoText_ActiveWeaponClipAmmo_ScalarDelete_140970320 status=cleaned name=HudAutoText_ActiveWeaponClipAmmo::VectorDeletingDestructor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* HudAutoText_ActiveWeaponClipAmmo_ScalarDelete_140970320(void* self, unsigned flags)
{
    DestroyObject_140973670(self);
    if (flags & 1)
        SizedDelete(self, 0x30);
    return self;
}

// @decomp va=0x140972b80 symbol=HudAutoText_MatchmakingEmptyServerSearchError_ScalarDelete_140972B80 status=cleaned name=HudAutoText_MatchmakingEmptyServerSearchError::VectorDeletingDestructor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* HudAutoText_MatchmakingEmptyServerSearchError_ScalarDelete_140972B80(void* self, unsigned flags)
{
    DestroyObject_140973670(self);
    if (flags & 1)
        SizedDelete(self, 0x28);
    return self;
}

// @decomp va=0x140973630 symbol=HudAutoText_Base_ScalarDelete_140973630 status=cleaned name=HudAutoText_Base::ScalarDeletingDestructor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* HudAutoText_Base_ScalarDelete_140973630(void* self, unsigned flags)
{
    DestroyObject_140973670(self);
    if (flags & 1)
        SizedDelete(self, 0x20);
    return self;
}

// @decomp va=0x140979720 symbol=CNestedPanel_ScalarDelete_140979720 status=cleaned name=CNestedPanel::vfunc_37 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CNestedPanel_ScalarDelete_140979720(void* self, unsigned flags)
{
    DestroyObject_14049E930(self);
    if (flags & 1)
        SizedDelete(self, 0x3E0);
    return self;
}

// @decomp va=0x14097d7a0 symbol=CClientScriptHudElement_ScalarDelete_14097D7A0 status=cleaned name=CClientScriptHudElement::VectorDeletingDestructor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CClientScriptHudElement_ScalarDelete_14097D7A0(void* self, unsigned flags)
{
    DestroyObject_14097D7E0(self);
    if (flags & 1)
        SizedDelete(self, 0x270);
    return self;
}
