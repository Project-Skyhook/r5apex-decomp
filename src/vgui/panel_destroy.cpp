// @decomp-flags /d2scheduler-
#include "tier0/platform.h"
#include <intrin.h>

extern void SizedDelete(void*, size_t); // 0x14117fcf0

namespace
{
// Keep the vtable address, deletion flags and return pointer in separate
// registers as the destructor starts. MSVC folds the zero add into a move.
static FORCEINLINE u64 Capture(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

static FORCEINLINE void* DestroyInstance(void* self, u32 flags, const char* vtable,
                                         void (*destroy)(void*), size_t size)
{
    u64 table = Capture(reinterpret_cast<u64>(vtable));
    u64 mode = Capture(flags);
    *static_cast<const char**>(self) = reinterpret_cast<const char*>(table);
    void* storage = reinterpret_cast<void*>(Capture(reinterpret_cast<u64>(self)));
    destroy(self);
    if (mode & 1)
        SizedDelete(storage, size);
    return storage;
}
}

extern "C" const char VTable_1413750B8[];
extern "C" void DestroyObject_1404C3050(void*);
extern "C" const char VTable_1413881A0[];
extern "C" void DestroyObject_1404DA920(void*);
extern "C" const char VTable_141399898[];
extern "C" void DestroyObject_140534730(void*);
extern "C" const char VTable_141426DA8[];
extern "C" void DestroyObject_1404AB150(void*);
extern "C" const char VTable_141423C10[];
extern "C" const char VTable_14142A088[];
extern "C" void DestroyObject_14049E930(void*);
extern "C" const char VTable_1414229F0[];
extern "C" const char VTable_14147D090[];
extern "C" const char VTable_14148C228[];
extern "C" void DestroyObject_1404AF610(void*);
extern "C" const char VTable_141486668[];
extern "C" const char VTable_141489D80[];
extern "C" const char VTable_141483838[];
extern "C" const char VTable_1414825C8[];
extern "C" void DestroyObject_1404979A0(void*);

// @decomp va=0x14049e4d0 symbol=Divider_ScalarDelete_14049E4D0 status=matched name=vgui::Divider::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Divider_ScalarDelete_14049E4D0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1413750B8, DestroyObject_1404C3050, 0x280);
}

// @decomp va=0x1404df960 symbol=RichText_ScalarDelete_1404DF960 status=matched name=vgui::RichText::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* RichText_ScalarDelete_1404DF960(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1413881A0, DestroyObject_1404DA920, 0x3c8);
}

// @decomp va=0x140530d90 symbol=CBitmapFont_ScalarDelete_140530D90 status=matched name=CBitmapFont::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CBitmapFont_ScalarDelete_140530D90(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_141399898, DestroyObject_140534730, 0xc60);
}

// @decomp va=0x1406f29b0 symbol=CHudChatHistory_ScalarDelete_1406F29B0 status=matched name=CHudChatHistory::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudChatHistory_ScalarDelete_1406F29B0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1413881A0, DestroyObject_1404DA920, 0x3d0);
}

// @decomp va=0x140749020 symbol=CCenterStringLabel_ScalarDelete_140749020 status=matched name=CCenterStringLabel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCenterStringLabel_ScalarDelete_140749020(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_141426DA8, DestroyObject_1404AB150, 0x328);
}

// @decomp va=0x1407495d0 symbol=CDebugOverlay_ScalarDelete_1407495D0 status=matched name=CDebugOverlay::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CDebugOverlay_ScalarDelete_1407495D0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_141423C10, DestroyObject_1404C3050, 0x288);
}

// @decomp va=0x14074df20 symbol=CLoadingDiscPanel_ScalarDelete_14074DF20 status=matched name=CLoadingDiscPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CLoadingDiscPanel_ScalarDelete_14074DF20(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_14142A088, DestroyObject_14049E930, 0x2e8);
}

// @decomp va=0x14074e260 symbol=CMessageCharsPanel_ScalarDelete_14074E260 status=matched name=CMessageCharsPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CMessageCharsPanel_ScalarDelete_14074E260(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1414229F0, DestroyObject_1404C3050, 0xc290);
}

// @decomp va=0x1409228d0 symbol=CCvarSlider_ScalarDelete_1409228D0 status=matched name=CCvarSlider::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCvarSlider_ScalarDelete_1409228D0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_14147D090, DestroyObject_1404C3050, 0x360);
}

// @decomp va=0x14092ddc0 symbol=CDatacenterListPanel_ScalarDelete_14092DDC0 status=matched name=CDatacenterListPanel::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CDatacenterListPanel_ScalarDelete_14092DDC0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_14148C228, DestroyObject_1404AF610, 0x430);
}

// @decomp va=0x140933e60 symbol=CHorizontalCommunityChatRoomList_ScalarDelete_140933E60 status=matched name=CHorizontalCommunityChatRoomList::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHorizontalCommunityChatRoomList_ScalarDelete_140933E60(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_141486668, DestroyObject_14049E930, 0x7a8);
}

// @decomp va=0x140936a00 symbol=CCommunityList_ScalarDelete_140936A00 status=matched name=CCommunityList::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCommunityList_ScalarDelete_140936A00(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_141489D80, DestroyObject_1404AF610, 0x448);
}

// @decomp va=0x14093aa10 symbol=DropDownMenu_ScalarDelete_14093AA10 status=matched name=BaseModUI::DropDownMenu::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DropDownMenu_ScalarDelete_14093AA10(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_141483838, DestroyObject_14049E930, 0x400);
}

// @decomp va=0x14093dc10 symbol=CFooterBitmapButton_ScalarDelete_14093DC10 status=matched name=CFooterBitmapButton::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CFooterBitmapButton_ScalarDelete_14093DC10(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1414825C8, DestroyObject_1404979A0, 0x488);
}
