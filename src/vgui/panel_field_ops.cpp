// VGUI panel field getters, setters, and bit-flag accessors
#include "tier0/platform.h"

namespace
{
template<class T>
FORCEINLINE T& Field(void* self, int offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(self) + offset);
}

template<class T>
FORCEINLINE const T& Field(const void* self, int offset)
{
    return *reinterpret_cast<const T*>(static_cast<const byte*>(self) + offset);
}
}

// @decomp va=0x140483250 symbol=Panel_Set_140483250 status=cleaned name=shared_vfunc_483250 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_140483250(void* self, u32 first, u32 second)
{
    Field<u32>(self, 0x288) = first;
    Field<u32>(self, 0x28c) = second;
}

// @decomp va=0x14048b680 symbol=vgui_Read_14048b680 status=cleaned name=vgui::BuildGroup::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 vgui_Read_14048b680(const void* self)
{
    return Field<u64>(self, 0x78);
}

// @decomp va=0x140497ad0 symbol=Panel_Set_140497ad0 status=cleaned name=shared_vfunc_497ad0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_140497ad0(void* self, u32 value)
{
    Field<u32>(self, 0x330) = value;
}

// @decomp va=0x140497d50 symbol=Panel_ReadBits_140497d50 status=cleaned name=shared_vfunc_497d50 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_140497d50(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x320) >> 4) & 1);
}

// @decomp va=0x140497e30 symbol=Panel_ReadBits_140497e30 status=cleaned name=shared_vfunc_497e30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_140497e30(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x320) & 1);
}

// @decomp va=0x1404980b0 symbol=Panel_ReadBits_1404980b0 status=cleaned name=shared_vfunc_4980b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404980b0(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x320) >> 1) & 1);
}

// @decomp va=0x14049c980 symbol=CBuildModeNavCombo_Set_14049c980 status=cleaned name=CBuildModeNavCombo::vfunc_351 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CBuildModeNavCombo_Set_14049c980(void* self, u32 value)
{
    Field<u32>(self, 0x784) = value;
}

// @decomp va=0x14049f750 symbol=Panel_Read_14049f750 status=cleaned name=shared_vfunc_49f750 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_Read_14049f750(const void* self)
{
    return Field<u64>(self, 0x280);
}

// @decomp va=0x14049f760 symbol=Panel_Address_14049f760 status=cleaned name=shared_vfunc_49f760 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_Address_14049f760(void* self)
{
    return static_cast<byte*>(self) + 0x288;
}

// @decomp va=0x1404a1930 symbol=vgui_Set_1404a1930 status=cleaned name=vgui::FocusNavGroup::vfunc_10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404a1930(void* self, u8 value)
{
    Field<u8>(self, 0x28) = value;
}

// @decomp va=0x1404a60a0 symbol=Panel_ReadBits_1404a60a0 status=cleaned name=shared_vfunc_4a60a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404a60a0(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x39d) >> 2) & 1);
}

// @decomp va=0x1404a60b0 symbol=Panel_ReadBits_1404a60b0 status=cleaned name=shared_vfunc_4a60b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404a60b0(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x39c) >> 1) & 1);
}

// @decomp va=0x1404a60c0 symbol=Panel_ReadBits_1404a60c0 status=cleaned name=shared_vfunc_4a60c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404a60c0(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x39c) & 1);
}

// @decomp va=0x1404a8020 symbol=Panel_ReadBits_1404a8020 status=cleaned name=shared_vfunc_4a8020 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404a8020(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x39d) >> 3) & 1);
}

// @decomp va=0x1404a8f20 symbol=vgui_Read_1404a8f20 status=cleaned name=vgui::Image::GetWide subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1404a8f20(const void* self)
{
    return Field<u32>(self, 0x10);
}

// @decomp va=0x1404a94d0 symbol=vgui_Copy_1404a94d0 status=cleaned name=vgui::ImagePanel::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32* vgui_Copy_1404a94d0(const void* self, u32* result)
{
    *result = Field<u32>(self, 0x2ac);
    return result;
}

// @decomp va=0x1404a94e0 symbol=vgui_Set_1404a94e0 status=cleaned name=vgui::ImagePanel::vfunc_243 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404a94e0(void* self, u32 value)
{
    Field<u32>(self, 0x2ac) = value;
}

// @decomp va=0x1404ac370 symbol=Panel_ReadNested_1404ac370 status=cleaned name=shared_vfunc_4ac370 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ReadNested_1404ac370(void* self, u32 value)
{
    Field<u32>(Field<void*>(self, 0x288), 0x334) = value;
}

// @decomp va=0x1404ac440 symbol=Panel_Set_1404ac440 status=cleaned name=shared_vfunc_4ac440 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_1404ac440(void* self, u32 value)
{
    Field<u32>(self, 0x2b8) = value;
}

// @decomp va=0x1404ac450 symbol=Panel_Set_1404ac450 status=cleaned name=shared_vfunc_4ac450 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_1404ac450(void* self, u32 value)
{
    Field<u32>(self, 0x2bc) = value;
}

// @decomp va=0x1404ac460 symbol=Panel_Copy_1404ac460 status=cleaned name=shared_vfunc_4ac460 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32* Panel_Copy_1404ac460(const void* self, u32* result)
{
    *result = Field<u32>(self, 0x2b8);
    return result;
}

// @decomp va=0x1404ac470 symbol=Panel_Copy_1404ac470 status=cleaned name=shared_vfunc_4ac470 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32* Panel_Copy_1404ac470(const void* self, u32* result)
{
    *result = Field<u32>(self, 0x2bc);
    return result;
}

// @decomp va=0x1404ac960 symbol=Panel_Read_1404ac960 status=cleaned name=shared_vfunc_4ac960 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404ac960(const void* self)
{
    return Field<u32>(self, 0x2a8);
}

// @decomp va=0x1404afd00 symbol=vgui_Set_1404afd00 status=cleaned name=vgui::ListPanel::vfunc_243 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404afd00(void* self, u32 value)
{
    Field<u32>(self, 0x388) = value;
}

// @decomp va=0x1404b06a0 symbol=Panel_Read_1404b06a0 status=cleaned name=shared_vfunc_4b06a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404b06a0(const void* self)
{
    return Field<u32>(self, 0x2e8);
}

// @decomp va=0x1404b0eb0 symbol=vgui_Read_1404b0eb0 status=cleaned name=vgui::ListPanel::vfunc_258 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1404b0eb0(const void* self)
{
    return Field<u32>(self, 0x348);
}

// @decomp va=0x1404b1130 symbol=Panel_Read_1404b1130 status=cleaned name=shared_vfunc_4b1130 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404b1130(const void* self)
{
    return Field<u32>(self, 0x310);
}

// @decomp va=0x1404b1a20 symbol=vgui_Read_1404b1a20 status=cleaned name=vgui::ListPanel::vfunc_284 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1404b1a20(const void* self)
{
    return Field<u32>(self, 0x3a8);
}

// @decomp va=0x1404b1a50 symbol=vgui_Read_1404b1a50 status=cleaned name=vgui::ListPanel::vfunc_291 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1404b1a50(const void* self)
{
    return Field<u32>(self, 0x380);
}

// @decomp va=0x1404b3fc0 symbol=vgui_Set_1404b3fc0 status=cleaned name=vgui::ListPanel::vfunc_115 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404b3fc0(void* self, bool enabled)
{
    if (!enabled)
        Field<u32>(self, 0x3c4) = 0;
}

// @decomp va=0x1404b4ba0 symbol=vgui_Set_1404b4ba0 status=cleaned name=vgui::ListPanel::vfunc_252 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404b4ba0(void* self, u32 value)
{
    Field<u32>(self, 0x350) = value;
}

// @decomp va=0x1404b4f30 symbol=vgui_Set_1404b4f30 status=cleaned name=vgui::ListPanel::vfunc_281 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404b4f30(void* self, u32 value)
{
    Field<u32>(self, 0x3ec) = value;
}

// @decomp va=0x1404b4f40 symbol=Panel_Set_1404b4f40 status=cleaned name=shared_vfunc_4b4f40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_1404b4f40(void* self, u32 value)
{
    Field<u32>(self, 0x3f0) = value;
}

// @decomp va=0x1404b8820 symbol=vgui_Read_1404b8820 status=cleaned name=vgui::ListViewPanel::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1404b8820(const void* self)
{
    return Field<u32>(self, 0x2ac);
}

// @decomp va=0x1404bb970 symbol=vgui_Set_1404bb970 status=cleaned name=vgui::FrameSystemButton::vfunc_329 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404bb970(void* self, u32 value)
{
    Field<u32>(self, 0x478) = value;
}

// @decomp va=0x1404bbbb0 symbol=vgui_Set_1404bbbb0 status=cleaned name=vgui::FrameSystemButton::vfunc_328 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404bbbb0(void* self, u32 value)
{
    Field<u32>(self, 0x47c) = value;
}

// @decomp va=0x1404c5080 symbol=Panel_ReadBits_1404c5080 status=cleaned name=shared_vfunc_4c5080 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404c5080(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x98) >> 6) & 1);
}

// @decomp va=0x1404c5a90 symbol=Panel_ReadBits_1404c5a90 status=cleaned name=shared_vfunc_4c5a90 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404c5a90(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x98) >> 0xd) & 1);
}

// @decomp va=0x1404c6130 symbol=Panel_Read_1404c6130 status=cleaned name=shared_vfunc_4c6130 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404c6130(const void* self)
{
    return Field<u32>(self, 0x60);
}

// @decomp va=0x1404c8340 symbol=Panel_Set_1404c8340 status=cleaned name=shared_vfunc_4c8340 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_1404c8340(void* self, u32 value)
{
    Field<u32>(self, 0xf4) = value;
}

// @decomp va=0x1404c8350 symbol=Panel_Read_1404c8350 status=cleaned name=shared_vfunc_4c8350 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404c8350(const void* self)
{
    return Field<u32>(self, 0xf4);
}

// @decomp va=0x1404c8630 symbol=Panel_Set_1404c8630 status=cleaned name=shared_vfunc_4c8630 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_1404c8630(void* self, u8 value)
{
    Field<u8>(self, 0x102) = value;
}

// @decomp va=0x1404c8b30 symbol=Panel_Set_1404c8b30 status=cleaned name=shared_vfunc_4c8b30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_1404c8b30(void* self, u32 value)
{
    Field<u32>(self, 0x20c) = value;
}

// @decomp va=0x1404c8b80 symbol=Panel_ReadBits_1404c8b80 status=cleaned name=shared_vfunc_4c8b80 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404c8b80(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x9a) & 1);
}

// @decomp va=0x1404c91a0 symbol=Panel_Set_1404c91a0 status=cleaned name=shared_vfunc_4c91a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_1404c91a0(void* self, u32 value)
{
    Field<u32>(self, 0xe4) = value;
}

// @decomp va=0x1404c91b0 symbol=Panel_Set_1404c91b0 status=cleaned name=shared_vfunc_4c91b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_1404c91b0(void* self, u32 value)
{
    Field<u32>(self, 0xe0) = value;
}

// @decomp va=0x1404c91c0 symbol=Panel_Copy_1404c91c0 status=cleaned name=Panel_Copy_1404c91c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32* Panel_Copy_1404c91c0(const void* self, u32* result)
{
    *result = Field<u32>(self, 0xe4);
    return result;
}

// @decomp va=0x1404c91d0 symbol=Panel_Copy_1404c91d0 status=cleaned name=Panel_Copy_1404c91d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32* Panel_Copy_1404c91d0(const void* self, u32* result)
{
    *result = Field<u32>(self, 0xe0);
    return result;
}

// @decomp va=0x1404c95e0 symbol=Panel_ReadBits_1404c95e0 status=cleaned name=shared_vfunc_4c95e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadBits_1404c95e0(const void* self)
{
    return static_cast<u8>((Field<u32>(self, 0x98) >> 7) & 1);
}

// @decomp va=0x1404cf660 symbol=Panel_Read_1404cf660 status=cleaned name=shared_vfunc_4cf660 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404cf660(const void* self)
{
    return Field<u32>(self, 0x20c);
}

// @decomp va=0x1404d0320 symbol=Panel_ReadNested_1404d0320 status=cleaned name=shared_vfunc_4d0320 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadNested_1404d0320(const void* self)
{
    return Field<u8>(Field<void*>(self, 0x30), 0x78);
}

// @decomp va=0x1404d0370 symbol=Panel_ReadNested_1404d0370 status=cleaned name=shared_vfunc_4d0370 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 Panel_ReadNested_1404d0370(const void* self)
{
    return Field<u8>(Field<void*>(self, 0x30), 0x58);
}

// @decomp va=0x1404d17c0 symbol=Panel_Read_1404d17c0 status=cleaned name=shared_vfunc_4d17c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_Read_1404d17c0(const void* self)
{
    return Field<u64>(self, 0x30);
}

// @decomp va=0x1404d9310 symbol=vgui_Set_1404d9310 status=cleaned name=vgui::RadioButton::vfunc_323 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404d9310(void* self, u32 value)
{
    Field<u32>(self, 0x488) = value;
}

// @decomp va=0x1404d9320 symbol=Panel_Read_1404d9320 status=cleaned name=shared_vfunc_4d9320 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404d9320(const void* self)
{
    return Field<u32>(self, 0x480);
}

// @decomp va=0x1404d9d20 symbol=vgui_Set_1404d9d20 status=cleaned name=vgui::RichTextCommon::vfunc_258 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404d9d20(void* self, u8 value)
{
    Field<u8>(self, 0x289) = value;
}

// @decomp va=0x1404d9d30 symbol=vgui_Set_1404d9d30 status=cleaned name=vgui::RichTextCommon::vfunc_259 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404d9d30(void* self, u8 value)
{
    Field<u8>(self, 0x28a) = value;
}

// @decomp va=0x1404d9d40 symbol=vgui_Set_1404d9d40 status=cleaned name=vgui::RichTextCommon::vfunc_260 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404d9d40(void* self, u8 value)
{
    Field<u8>(self, 0x28b) = value;
}

// @decomp va=0x1404dac20 symbol=vgui_Set_1404dac20 status=cleaned name=vgui::RichTextCommon::vfunc_274 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404dac20(void* self, u32 first, u32 second)
{
    Field<u32>(self, 0x380) = first;
    Field<u32>(self, 0x384) = second;
}

// @decomp va=0x1404de1f0 symbol=vgui_Set_1404de1f0 status=cleaned name=vgui::RichTextCommon::vfunc_267 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404de1f0(void* self, u32 value)
{
    Field<u32>(self, 0x310) = value;
}

// @decomp va=0x1404deeb0 symbol=vgui_Set_1404deeb0 status=cleaned name=vgui::RichTextCommon::vfunc_247 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404deeb0(void* self, u32 value)
{
    Field<u32>(self, 0x320) = value;
}

// @decomp va=0x1404deec0 symbol=vgui_Set_1404deec0 status=cleaned name=vgui::RichTextCommon::vfunc_248 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404deec0(void* self, u32 value)
{
    Field<u32>(self, 0x324) = value;
}

// @decomp va=0x1404df680 symbol=Panel_Read_1404df680 status=cleaned name=shared_vfunc_4df680 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404df680(const void* self)
{
    return Field<u32>(self, 0x2c8);
}

// @decomp va=0x1404df820 symbol=vgui_Set_1404df820 status=cleaned name=vgui::RichTextCommon::vfunc_276 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404df820(void* self, u32 value)
{
    Field<u32>(self, 0x318) = value;
}

// @decomp va=0x1404df840 symbol=vgui_Check_1404df840 status=cleaned name=vgui::RichTextCommon::vfunc_278 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool vgui_Check_1404df840(const void* self)
{
    return Field<u32>(self, 0x2a8) != 0;
}

// @decomp va=0x1404e1990 symbol=Panel_Read_1404e1990 status=cleaned name=Panel_Read_1404e1990 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 Panel_Read_1404e1990(const void* self)
{
    return Field<u64>(self, 0);
}

// @decomp va=0x1404e4b50 symbol=vgui_Set_1404e4b50 status=cleaned name=vgui::ScrollBar::vfunc_251 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404e4b50(void* self, u32 value)
{
    Field<u32>(self, 0x298) = value;
}

// @decomp va=0x1404e4b60 symbol=CVGuiTree_Read_1404e4b60 status=cleaned name=CVGuiTree::vfunc_292 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 CVGuiTree_Read_1404e4b60(const void* self)
{
    return Field<u32>(self, 0x298);
}

// @decomp va=0x1404e5490 symbol=vgui_Read_1404e5490 status=cleaned name=vgui::ScrollBarSlider::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1404e5490(const void* self)
{
    return Field<u32>(self, 0x2a0);
}

// @decomp va=0x1404e5f80 symbol=vgui_Set_1404e5f80 status=cleaned name=vgui::ScrollBarSlider::vfunc_244 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404e5f80(void* self, u32 value)
{
    Field<u32>(self, 0x2a4) = value;
}

// @decomp va=0x1404e5f90 symbol=Panel_Read_1404e5f90 status=cleaned name=shared_vfunc_4e5f90 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_1404e5f90(const void* self)
{
    return Field<u32>(self, 0x2a4);
}

// @decomp va=0x1404e5fa0 symbol=vgui_Set_1404e5fa0 status=cleaned name=vgui::ScrollBarSlider::vfunc_249 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404e5fa0(void* self, u32 value)
{
    Field<u32>(self, 0x2a8) = value;
}

// @decomp va=0x1404e7fc0 symbol=vgui_Set_1404e7fc0 status=cleaned name=vgui::CItemButton::vfunc_281 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404e7fc0(void* self, u8 value)
{
    Field<u8>(self, 0x389) = value;
}

// @decomp va=0x1404e9540 symbol=vgui_Set_1404e9540 status=cleaned name=vgui::SectionedListPanel::vfunc_283 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404e9540(void* self, u8 value)
{
    Field<u8>(self, 0x372) = value;
}

// @decomp va=0x1404eb550 symbol=vgui_Read_1404eb550 status=cleaned name=vgui::SectionedListPanel::vfunc_273 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1404eb550(const void* self)
{
    return Field<u32>(self, 0x2c0);
}

// @decomp va=0x1404eb560 symbol=vgui_Read_1404eb560 status=cleaned name=vgui::SectionedListPanel::vfunc_274 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1404eb560(const void* self)
{
    return Field<u32>(self, 0x340);
}

// @decomp va=0x1404ebb10 symbol=vgui_Set_1404ebb10 status=cleaned name=vgui::SectionedListPanel::vfunc_285 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404ebb10(void* self, u64 value, u8 flag)
{
    Field<u8>(self, 0x370) = flag;
    Field<u64>(self, 0x368) = value;
}

// @decomp va=0x1404ebc40 symbol=vgui_Set_1404ebc40 status=cleaned name=vgui::SectionedListPanel::vfunc_115 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404ebc40(void* self, bool enabled)
{
    if (!enabled)
        Field<u32>(self, 0x388) = 0;
}

// @decomp va=0x1404edbe0 symbol=vgui_ReadBits_1404edbe0 status=cleaned name=vgui::Slider::vfunc_254 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 vgui_ReadBits_1404edbe0(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x2f0) & 1);
}

// @decomp va=0x1404ee070 symbol=vgui_Set_1404ee070 status=cleaned name=vgui::Slider::vfunc_247 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1404ee070(void* self, u32 value)
{
    Field<u32>(self, 0x2e8) = value;
}

// @decomp va=0x140508a50 symbol=CVGuiTree_Read_140508a50 status=cleaned name=CVGuiTree::vfunc_270 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 CVGuiTree_Read_140508a50(const void* self)
{
    return Field<u32>(self, 0x288);
}

// @decomp va=0x1405093d0 symbol=CVGuiTree_ReadBits_1405093d0 status=cleaned name=CVGuiTree::vfunc_279 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CVGuiTree_ReadBits_1405093d0(const void* self)
{
    return static_cast<u8>(Field<u8>(self, 0x27c) & 1);
}

// @decomp va=0x1405093e0 symbol=CVGuiTree_ReadBits_1405093e0 status=cleaned name=CVGuiTree::vfunc_280 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CVGuiTree_ReadBits_1405093e0(const void* self)
{
    return static_cast<u8>((Field<u8>(self, 0x27c) >> 4) & 1);
}

// @decomp va=0x140509670 symbol=CVGuiTree_Read_140509670 status=cleaned name=CVGuiTree::vfunc_258 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 CVGuiTree_Read_140509670(const void* self)
{
    return Field<u32>(self, 0x308);
}

// @decomp va=0x14050a760 symbol=Panel_GetName_14050a760 status=cleaned name=Panel_GetName_14050a760 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* Panel_GetName_14050a760(void*)
{
    return "CTreeViewListControl";
}

// @decomp va=0x14050ab20 symbol=vgui_Set_14050ab20 status=cleaned name=vgui::CTreeViewListControl::vfunc_241 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_14050ab20(void* self, u32 value)
{
    Field<u32>(self, 0x2d0) = value;
}

// @decomp va=0x14050b780 symbol=Panel_GetName_14050b780 status=cleaned name=Panel_GetName_14050b780 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* Panel_GetName_14050b780(void*)
{
    return "URLLabel";
}

// @decomp va=0x14050be10 symbol=Panel_GetName_14050be10 status=cleaned name=Panel_GetName_14050be10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* Panel_GetName_14050be10(void*)
{
    return "Menu";
}

// @decomp va=0x14050db20 symbol=vgui_Set_14050db20 status=cleaned name=vgui::Menu::vfunc_274 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_14050db20(void* self, u32 value)
{
    Field<u32>(self, 0x280) = value;
}

// @decomp va=0x14050db30 symbol=vgui_Read_14050db30 status=cleaned name=vgui::Menu::vfunc_275 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_14050db30(const void* self)
{
    return Field<u32>(self, 0x280);
}

// @decomp va=0x14050f830 symbol=vgui_Set_14050f830 status=cleaned name=vgui::Menu::vfunc_277 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_14050f830(void* self, u32 value)
{
    Field<u32>(self, 0x37c) = value;
}

// @decomp va=0x14050f840 symbol=vgui_Read_14050f840 status=cleaned name=vgui::Menu::vfunc_278 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_14050f840(const void* self)
{
    return Field<u32>(self, 0x37c);
}

// @decomp va=0x140510780 symbol=vgui_Read_140510780 status=cleaned name=vgui::Menu::vfunc_281 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_140510780(const void* self)
{
    return Field<u32>(self, 0x370);
}

// @decomp va=0x1405108d0 symbol=vgui_Read_1405108d0 status=cleaned name=vgui::Menu::vfunc_282 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 vgui_Read_1405108d0(const void* self)
{
    return Field<u32>(self, 0x2bc);
}

// @decomp va=0x1405116e0 symbol=vgui_Set_1405116e0 status=cleaned name=vgui::Menu::vfunc_286 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_1405116e0(void* self, u32 value)
{
    Field<u32>(self, 0x594) = value;
}

// @decomp va=0x140514380 symbol=CWin32Surface_Read_140514380 status=cleaned name=CWin32Surface::vfunc_9 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 CWin32Surface_Read_140514380(const void* self)
{
    return Field<u64>(self, 0x48);
}

// @decomp va=0x140514e50 symbol=CWin32Surface_Set_140514e50 status=cleaned name=CWin32Surface::vfunc_189 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_Set_140514e50(void* self, u64 value)
{
    Field<u64>(self, 0x58) = value;
}

// @decomp va=0x140515650 symbol=CWin32Surface_Set_140515650 status=cleaned name=CWin32Surface::vfunc_28 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_Set_140515650(void* self, u32 value)
{
    Field<u32>(self, 0x16c) = value;
}

// @decomp va=0x140515670 symbol=CWin32Surface_Set_140515670 status=cleaned name=CWin32Surface::vfunc_22 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_Set_140515670(void* self, u32 value)
{
    Field<u32>(self, 0x148) = value;
}

// @decomp va=0x140515680 symbol=Panel_Read_140515680 status=cleaned name=shared_vfunc_515680 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_140515680(const void* self)
{
    return Field<u32>(self, 0x148);
}

// @decomp va=0x1405173f0 symbol=CWin32Surface_Read_1405173f0 status=cleaned name=CWin32Surface::vfunc_104 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 CWin32Surface_Read_1405173f0(const void* self)
{
    return Field<u32>(self, 0x80);
}

// @decomp va=0x140518120 symbol=CWin32Surface_Set_140518120 status=cleaned name=CWin32Surface::vfunc_74 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CWin32Surface_Set_140518120(void* self, u8 value)
{
    Field<u8>(self, 0x162) = value;
}

// @decomp va=0x14051aba0 symbol=ImageBorder_Read_14051aba0 status=cleaned name=ImageBorder::PaintFirst subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 ImageBorder_Read_14051aba0(const void* self)
{
    return Field<u8>(self, 0x38);
}

// @decomp va=0x140522400 symbol=ScalableImageBorder_Read_140522400 status=cleaned name=ScalableImageBorder::PaintFirst subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 ScalableImageBorder_Read_140522400(const void* self)
{
    return Field<u8>(self, 0x48);
}

// @decomp va=0x140529e20 symbol=vgui_Set_140529e20 status=cleaned name=vgui::Bitmap::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void vgui_Set_140529e20(void* self, u32 value)
{
    Field<u32>(self, 0x38) = value;
}

// @decomp va=0x14052a560 symbol=Panel_Set_14052a560 status=cleaned name=shared_vfunc_52a560 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_Set_14052a560(void* self, u64 value)
{
    Field<u64>(self, 0x40) = value;
}

// @decomp va=0x14052b6a0 symbol=Panel_Address_14052b6a0 status=cleaned name=shared_vfunc_52b6a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Panel_Address_14052b6a0(void* self)
{
    return static_cast<byte*>(self) + 8;
}

// @decomp va=0x14052c1e0 symbol=Panel_Read_14052c1e0 status=cleaned name=shared_vfunc_52c1e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 Panel_Read_14052c1e0(const void* self)
{
    return Field<u32>(self, 0x88);
}

// @decomp va=0x14052c300 symbol=VPanelWrapper_Read_14052c300 status=cleaned name=VPanelWrapper::vfunc_86 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 VPanelWrapper_Read_14052c300(void*, const void* self)
{
    return Field<u64>(self, 0x40);
}

// @decomp va=0x14052c750 symbol=VPanelWrapper_Read_14052c750 status=cleaned name=VPanelWrapper::vfunc_37 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u32 VPanelWrapper_Read_14052c750(void*, const void* self)
{
    return Field<u32>(self, 0xc8);
}

// @decomp va=0x1405356f0 symbol=CFont_Read_1405356f0 status=cleaned name=CFont::GetHeight subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CFont_Read_1405356f0(const void* self)
{
    return Field<u8>(self, 0x1c);
}

// @decomp va=0x140535700 symbol=CFont_Read_140535700 status=cleaned name=CFont::GetRequestedHeight subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 CFont_Read_140535700(const void* self)
{
    return Field<u16>(self, 0x12);
}

// @decomp va=0x140535710 symbol=CFont_Read_140535710 status=cleaned name=CFont::GetAscent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CFont_Read_140535710(const void* self)
{
    return Field<u8>(self, 0x1e);
}

// @decomp va=0x140535720 symbol=CFont_Read_140535720 status=cleaned name=CFont::GetMaxCharWidth subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 CFont_Read_140535720(const void* self)
{
    return Field<u8>(self, 0x1d);
}

// @decomp va=0x140535730 symbol=CFont_Read_140535730 status=cleaned name=CFont::GetFlags subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 CFont_Read_140535730(const void* self)
{
    return Field<u16>(self, 0x16);
}
