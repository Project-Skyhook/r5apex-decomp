// @decomp-flags /d2scheduler-
#include "tier0/platform.h"

extern void SizedDelete(void* ptr, size_t size); // 0x14117fcf0
extern "C" void DestroyObject_140484B60(void* self);
extern "C" void DestroyObject_14048B8F0(void* self);
extern "C" void DestroyObject_1404979A0(void* self);
extern "C" void DestroyObject_1404FEC00(void* self);
extern "C" void DestroyObject_14049CCF0(void* self);
extern "C" void DestroyObject_1404C3050(void* self);
extern "C" void DestroyObject_1404A4CD0(void* self);
extern "C" void DestroyObject_1404A9310(void* self);
extern "C" void DestroyObject_1404AB150(void* self);
extern "C" void DestroyObject_1404AF610(void* self);
extern "C" void DestroyObject_1404B81A0(void* self);
extern "C" void GuiMessageBox_DtorVgui(u8* self);
extern "C" void DestroyObject_1404D6900(void* self);
extern "C" void DestroyObject_1404DA920(void* self);
extern "C" void DestroyObject_1404E8530(void* self);
extern "C" void DestroyObject_14050C860(void* self);
extern "C" void DestroyObject_140513BD0(void* self);
extern "C" void DestroyObject_14051B830(void* self);
extern "C" void DestroyObject_140522CB0(void* self);
extern "C" void DestroyObject_140524100(void* self);
extern "C" void DestroyObject_140527C00(void* self);
extern "C" void DestroyObject_140534730(void* self);
extern "C" void DestroyObject_14053D010(void* self);

// @decomp va=0x140484b20 symbol=vgui_AnimationController_ScalarDelete_140484B20 status=cleaned name=vgui::AnimationController::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_AnimationController_ScalarDelete_140484B20(void* self, unsigned flags)
{
    DestroyObject_140484B60(self);
    if (flags & 1)
        SizedDelete(self, 0x328);
    return self;
}

// @decomp va=0x14048b8b0 symbol=vgui_BuildGroup_ScalarDelete_14048B8B0 status=cleaned name=vgui::BuildGroup::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_BuildGroup_ScalarDelete_14048B8B0(void* self, unsigned flags)
{
    DestroyObject_14048B8F0(self);
    if (flags & 1)
        SizedDelete(self, 0x148);
    return self;
}

// @decomp va=0x140497400 symbol=vgui_Button_ScalarDelete_140497400 status=cleaned name=vgui::Button::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_Button_ScalarDelete_140497400(void* self, unsigned flags)
{
    DestroyObject_1404979A0(self);
    if (flags & 1)
        SizedDelete(self, 0x468);
    return self;
}

// @decomp va=0x14049a6b0 symbol=CheckImage_ScalarDelete_14049A6B0 status=cleaned name=CheckImage::ScalarDeletingDestructor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CheckImage_ScalarDelete_14049A6B0(void* self, unsigned flags)
{
    DestroyObject_1404FEC00(self);
    if (flags & 1)
        SizedDelete(self, 0x3E0);
    return self;
}

// @decomp va=0x14049b0b0 symbol=vgui_ComboBoxButton_ScalarDelete_14049B0B0 status=cleaned name=vgui::ComboBoxButton::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_ComboBoxButton_ScalarDelete_14049B0B0(void* self, unsigned flags)
{
    DestroyObject_1404979A0(self);
    if (flags & 1)
        SizedDelete(self, 0x470);
    return self;
}

// @decomp va=0x14049ccb0 symbol=CControllerMap_ScalarDelete_14049CCB0 status=cleaned name=CControllerMap::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CControllerMap_ScalarDelete_14049CCB0(void* self, unsigned flags)
{
    DestroyObject_14049CCF0(self);
    if (flags & 1)
        SizedDelete(self, 0x2B0);
    return self;
}

// @decomp va=0x1404a2a70 symbol=CaptionGripPanel_ScalarDelete_1404A2A70 status=cleaned name=CaptionGripPanel::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CaptionGripPanel_ScalarDelete_1404A2A70(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x2B0);
    return self;
}

// @decomp va=0x1404a3500 symbol=vgui_FrameButton_ScalarDelete_1404A3500 status=cleaned name=vgui::FrameButton::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_FrameButton_ScalarDelete_1404A3500(void* self, unsigned flags)
{
    DestroyObject_1404979A0(self);
    if (flags & 1)
        SizedDelete(self, 0x498);
    return self;
}

// @decomp va=0x1404a4c90 symbol=vgui_Frame_ScalarDelete_1404A4C90 status=cleaned name=vgui::Frame::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_Frame_ScalarDelete_1404A4C90(void* self, unsigned flags)
{
    DestroyObject_1404A4CD0(self);
    if (flags & 1)
        SizedDelete(self, 0x3B0);
    return self;
}

// @decomp va=0x1404a92d0 symbol=vgui_ImagePanel_ScalarDelete_1404A92D0 status=cleaned name=vgui::ImagePanel::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_ImagePanel_ScalarDelete_1404A92D0(void* self, unsigned flags)
{
    DestroyObject_1404A9310(self);
    if (flags & 1)
        SizedDelete(self, 0x2D8);
    return self;
}

// @decomp va=0x1404aa860 symbol=CInlineEditPanel_ScalarDelete_1404AA860 status=cleaned name=CInlineEditPanel::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CInlineEditPanel_ScalarDelete_1404AA860(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x280);
    return self;
}

// @decomp va=0x1404aadc0 symbol=vgui_Label_ScalarDelete_1404AADC0 status=cleaned name=vgui::Label::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_Label_ScalarDelete_1404AADC0(void* self, unsigned flags)
{
    DestroyObject_1404AB150(self);
    if (flags & 1)
        SizedDelete(self, 0x318);
    return self;
}

// @decomp va=0x1404ae6d0 symbol=shared_vfunc_4ae6d0_ScalarDelete_1404AE6D0 status=cleaned name=shared_vfunc_4ae6d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* shared_vfunc_4ae6d0_ScalarDelete_1404AE6D0(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x288);
    return self;
}

// @decomp va=0x1404af5d0 symbol=vgui_ListPanel_ScalarDelete_1404AF5D0 status=cleaned name=vgui::ListPanel::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_ListPanel_ScalarDelete_1404AF5D0(void* self, unsigned flags)
{
    DestroyObject_1404AF610(self);
    if (flags & 1)
        SizedDelete(self, 0x420);
    return self;
}

// @decomp va=0x1404b8160 symbol=vgui_ListViewPanel_ScalarDelete_1404B8160 status=cleaned name=vgui::ListViewPanel::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_ListViewPanel_ScalarDelete_1404B8160(void* self, unsigned flags)
{
    DestroyObject_1404B81A0(self);
    if (flags & 1)
        SizedDelete(self, 0x330);
    return self;
}

// @decomp va=0x1404bc530 symbol=MenuItemCheckImage_ScalarDelete_1404BC530 status=cleaned name=MenuItemCheckImage::VectorDeletingDestructor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* MenuItemCheckImage_ScalarDelete_1404BC530(void* self, unsigned flags)
{
    DestroyObject_1404FEC00(self);
    if (flags & 1)
        SizedDelete(self, 0x3D0);
    return self;
}

// @decomp va=0x1404bdf60 symbol=vgui_GuiMessageBox_ScalarDelete_1404BDF60 status=cleaned name=vgui::GuiMessageBox::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_GuiMessageBox_ScalarDelete_1404BDF60(void* self, unsigned flags)
{
    GuiMessageBox_DtorVgui(static_cast<u8*>(self));
    if (flags & 1)
        SizedDelete(self, 0x3F8);
    return self;
}

// @decomp va=0x1404d68c0 symbol=vgui_PanelListPanel_ScalarDelete_1404D68C0 status=cleaned name=vgui::PanelListPanel::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_PanelListPanel_ScalarDelete_1404D68C0(void* self, unsigned flags)
{
    DestroyObject_1404D6900(self);
    if (flags & 1)
        SizedDelete(self, 0x308);
    return self;
}

// @decomp va=0x1404da8e0 symbol=vgui_RichTextCommon_ScalarDelete_1404DA8E0 status=cleaned name=vgui::RichTextCommon::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_RichTextCommon_ScalarDelete_1404DA8E0(void* self, unsigned flags)
{
    DestroyObject_1404DA920(self);
    if (flags & 1)
        SizedDelete(self, 0x3C0);
    return self;
}

// @decomp va=0x1404e4100 symbol=vgui_ScrollBar_ScalarDelete_1404E4100 status=cleaned name=vgui::ScrollBar::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_ScrollBar_ScalarDelete_1404E4100(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x2C8);
    return self;
}

// @decomp va=0x1404e5370 symbol=vgui_ScrollBarSlider_ScalarDelete_1404E5370 status=cleaned name=vgui::ScrollBarSlider::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_ScrollBarSlider_ScalarDelete_1404E5370(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x2D0);
    return self;
}

// @decomp va=0x1404e6900 symbol=vgui_CSectionHeader_ScalarDelete_1404E6900 status=cleaned name=vgui::CSectionHeader::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_CSectionHeader_ScalarDelete_1404E6900(void* self, unsigned flags)
{
    DestroyObject_1404AB150(self);
    if (flags & 1)
        SizedDelete(self, 0x330);
    return self;
}

// @decomp va=0x1404e84f0 symbol=vgui_SectionedListPanel_ScalarDelete_1404E84F0 status=cleaned name=vgui::SectionedListPanel::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_SectionedListPanel_ScalarDelete_1404E84F0(void* self, unsigned flags)
{
    DestroyObject_1404E8530(self);
    if (flags & 1)
        SizedDelete(self, 0x3A8);
    return self;
}

// @decomp va=0x1404ec830 symbol=vgui_Slider_ScalarDelete_1404EC830 status=cleaned name=vgui::Slider::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_Slider_ScalarDelete_1404EC830(void* self, unsigned flags)
{
    DestroyObject_1404C3050(self);
    if (flags & 1)
        SizedDelete(self, 0x2F8);
    return self;
}

// @decomp va=0x1404fe840 symbol=vgui_TextImage_ScalarDelete_1404FE840 status=cleaned name=vgui::TextImage::vfunc_6 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_TextImage_ScalarDelete_1404FE840(void* self, unsigned flags)
{
    DestroyObject_1404FEC00(self);
    if (flags & 1)
        SizedDelete(self, 0x3C0);
    return self;
}

// @decomp va=0x14050c820 symbol=vgui_Menu_ScalarDelete_14050C820 status=cleaned name=vgui::Menu::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* vgui_Menu_ScalarDelete_14050C820(void* self, unsigned flags)
{
    DestroyObject_14050C860(self);
    if (flags & 1)
        SizedDelete(self, 0x598);
    return self;
}

// @decomp va=0x140513b90 symbol=CWin32Surface_ScalarDelete_140513B90 status=cleaned name=CWin32Surface::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CWin32Surface_ScalarDelete_140513B90(void* self, unsigned flags)
{
    DestroyObject_140513BD0(self);
    if (flags & 1)
        SizedDelete(self, 0x200);
    return self;
}

// @decomp va=0x14051b7f0 symbol=CInputWin32_ScalarDelete_14051B7F0 status=cleaned name=CInputWin32::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CInputWin32_ScalarDelete_14051B7F0(void* self, unsigned flags)
{
    DestroyObject_14051B830(self);
    if (flags & 1)
        SizedDelete(self, 0x998);
    return self;
}

// @decomp va=0x140522c70 symbol=CSchemeManager_ScalarDelete_140522C70 status=cleaned name=CSchemeManager::VectorDeletingDestructor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CSchemeManager_ScalarDelete_140522C70(void* self, unsigned flags)
{
    DestroyObject_140522CB0(self);
    if (flags & 1)
        SizedDelete(self, 0x60);
    return self;
}

// @decomp va=0x1405240c0 symbol=CScheme_ScalarDelete_1405240C0 status=cleaned name=CScheme::VectorDeletingDestructor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CScheme_ScalarDelete_1405240C0(void* self, unsigned flags)
{
    DestroyObject_140524100(self);
    if (flags & 1)
        SizedDelete(self, 0x120);
    return self;
}

// @decomp va=0x140527aa0 symbol=CVGui_ScalarDelete_140527AA0 status=cleaned name=CVGui::ScalarDeletingDestructor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CVGui_ScalarDelete_140527AA0(void* self, unsigned flags)
{
    DestroyObject_140527C00(self);
    if (flags & 1)
        SizedDelete(self, 0x188);
    return self;
}

// @decomp va=0x1405346f0 symbol=CFont_ScalarDelete_1405346F0 status=cleaned name=CFont::ScalarDeletingDestructor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CFont_ScalarDelete_1405346F0(void* self, unsigned flags)
{
    DestroyObject_140534730(self);
    if (flags & 1)
        SizedDelete(self, 0xC50);
    return self;
}

// @decomp va=0x14053cfd0 symbol=CMatSystemSurface_ScalarDelete_14053CFD0 status=cleaned name=CMatSystemSurface::vfunc_0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* CMatSystemSurface_ScalarDelete_14053CFD0(void* self, unsigned flags)
{
    DestroyObject_14053D010(self);
    if (flags & 1)
        SizedDelete(self, 0x102E8);
    return self;
}
