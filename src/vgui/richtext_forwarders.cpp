// vgui::RichText virtual method forwarding stubs
#include "tier0/platform.h"

namespace vgui
{
struct RichTextThreadSafeLayout;
struct KeyValuesRT;
}

// RichText shares its implementation with the synchronized control.

extern "C" void RichTextCommon_1404DB0D0(vgui::RichTextThreadSafeLayout* self, const char* text); // 0x1404db0d0

// @decomp va=0x1404df9a0 symbol=RichText_Forward_240 status=cleaned name=vgui::RichText::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_240(vgui::RichTextThreadSafeLayout* self, const char* text)
{
    return RichTextCommon_1404DB0D0(self, text);
}

extern "C" void RichTextCommon_1404DB1A0(vgui::RichTextThreadSafeLayout* self, const wchar_t* text); // 0x1404db1a0

// @decomp va=0x1404df9b0 symbol=RichText_Forward_239 status=cleaned name=vgui::RichText::vfunc_239 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_239(vgui::RichTextThreadSafeLayout* self, const wchar_t* text)
{
    return RichTextCommon_1404DB1A0(self, text);
}

extern "C" void RichTextCommon_1404DECC0(vgui::RichTextThreadSafeLayout* self, int offset, wchar_t* buffer, int length); // 0x1404decc0

// @decomp va=0x1404df9c0 symbol=RichText_Forward_242 status=cleaned name=vgui::RichText::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_242(vgui::RichTextThreadSafeLayout* self, int offset, wchar_t* buffer, int length)
{
    return RichTextCommon_1404DECC0(self, offset, buffer, length);
}

extern "C" void RichTextCommon_1404DED50(vgui::RichTextThreadSafeLayout* self, int offset, char* buffer, int length); // 0x1404ded50

// @decomp va=0x1404df9d0 symbol=RichText_Forward_241 status=cleaned name=vgui::RichText::vfunc_241 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_241(vgui::RichTextThreadSafeLayout* self, int offset, char* buffer, int length)
{
    return RichTextCommon_1404DED50(self, offset, buffer, length);
}

extern "C" void RichTextCommon_1404DEDE0(vgui::RichTextThreadSafeLayout* self, int limit); // 0x1404dede0

// @decomp va=0x1404df9e0 symbol=RichText_Forward_243 status=cleaned name=vgui::RichText::vfunc_243 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_243(vgui::RichTextThreadSafeLayout* self, int limit)
{
    return RichTextCommon_1404DEDE0(self, limit);
}

extern "C" void RichTextCommon_InsertChar(vgui::RichTextThreadSafeLayout* self, wchar_t ch); // 0x1404de670

// @decomp va=0x1404df9f0 symbol=RichText_Forward_250 status=cleaned name=vgui::RichText::vfunc_250 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_250(vgui::RichTextThreadSafeLayout* self, wchar_t ch)
{
    return RichTextCommon_InsertChar(self, ch);
}

extern "C" void RichTextCommon_1404DE700(vgui::RichTextThreadSafeLayout* self, const char* text); // 0x1404de700

// @decomp va=0x1404dfa00 symbol=RichText_Forward_252 status=cleaned name=vgui::RichText::vfunc_252 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_252(vgui::RichTextThreadSafeLayout* self, const char* text)
{
    return RichTextCommon_1404DE700(self, text);
}

extern "C" void RichTextCommon_InsertString(vgui::RichTextThreadSafeLayout* self, const char* text); // 0x1404de820

// @decomp va=0x1404dfa10 symbol=RichText_Forward_251 status=cleaned name=vgui::RichText::vfunc_251 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_251(vgui::RichTextThreadSafeLayout* self, const char* text)
{
    return RichTextCommon_InsertString(self, text);
}

extern "C" void RichTextCommon_1404DEA90(vgui::RichTextThreadSafeLayout* self); // 0x1404dea90

// @decomp va=0x1404dfa20 symbol=RichText_Forward_257 status=cleaned name=vgui::RichText::vfunc_257 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_257(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DEA90(self);
}

extern "C" void RichTextCommon_GotoTextEndScroll(vgui::RichTextThreadSafeLayout* self); // 0x1404de3e0

// @decomp va=0x1404dfa30 symbol=RichText_Forward_262 status=cleaned name=vgui::RichText::vfunc_262 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_262(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_GotoTextEndScroll(self);
}

extern "C" void RichTextCommon_1404DE440(vgui::RichTextThreadSafeLayout* self); // 0x1404de440

// @decomp va=0x1404dfa40 symbol=RichText_Forward_263 status=cleaned name=vgui::RichText::vfunc_263 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_263(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DE440(self);
}

extern "C" void RichTextCommon_1404DE4B0(vgui::RichTextThreadSafeLayout* self); // 0x1404de4b0

// @decomp va=0x1404dfa50 symbol=RichText_Forward_264 status=cleaned name=vgui::RichText::vfunc_264 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_264(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DE4B0(self);
}

extern "C" void RichTextCommon_SetVerticalScrollbar(vgui::RichTextThreadSafeLayout* self, bool visible); // 0x1404dd920

// @decomp va=0x1404dfa60 symbol=RichText_Forward_266 status=cleaned name=vgui::RichText::vfunc_266 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_266(vgui::RichTextThreadSafeLayout* self, bool visible)
{
    return RichTextCommon_SetVerticalScrollbar(self, visible);
}

extern "C" void RichTextCommon_1404DC460(vgui::RichTextThreadSafeLayout* self, u32 color); // 0x1404dc460

// @decomp va=0x1404dfa70 symbol=RichText_Forward_268 status=cleaned name=vgui::RichText::vfunc_268 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_268(vgui::RichTextThreadSafeLayout* self, u32 color)
{
    return RichTextCommon_1404DC460(self, color);
}

extern "C" void RichTextCommon_1404DC6E0(vgui::RichTextThreadSafeLayout* self, int indent); // 0x1404dc6e0

// @decomp va=0x1404dfa80 symbol=RichText_Forward_269 status=cleaned name=vgui::RichText::vfunc_269 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_269(vgui::RichTextThreadSafeLayout* self, int indent)
{
    return RichTextCommon_1404DC6E0(self, indent);
}

extern "C" void RichTextCommon_1404DC4D0(vgui::RichTextThreadSafeLayout* self, float delay, float duration); // 0x1404dc4d0

// @decomp va=0x1404dfa90 symbol=RichText_Forward_270 status=cleaned name=vgui::RichText::vfunc_270 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_270(vgui::RichTextThreadSafeLayout* self, float delay, float duration)
{
    return RichTextCommon_1404DC4D0(self, delay, duration);
}

extern "C" void RichTextCommon_1404DC5E0(vgui::RichTextThreadSafeLayout* self, bool hold, bool reset, float duration); // 0x1404dc5e0

// @decomp va=0x1404dfaa0 symbol=RichText_Forward_271 status=cleaned name=vgui::RichText::vfunc_271 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_271(vgui::RichTextThreadSafeLayout* self, bool hold, bool reset, float duration)
{
    return RichTextCommon_1404DC5E0(self, hold, reset, duration);
}

extern "C" void RichTextCommon_1404DF690(vgui::RichTextThreadSafeLayout* self); // 0x1404df690

// @decomp va=0x1404dfab0 symbol=RichText_Forward_272 status=cleaned name=vgui::RichText::vfunc_272 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_272(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DF690(self);
}

extern "C" bool RichTextCommon_RequestInfo(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* output); // 0x1404def20

// @decomp va=0x1404dfac0 symbol=RichText_Forward_14 status=cleaned name=vgui::RichText::vfunc_14 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool RichText_Forward_14(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* output)
{
    return RichTextCommon_RequestInfo(self, output);
}

extern "C" void RichTextCommon_1404DAC80(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings); // 0x1404dac80

// @decomp va=0x1404dfad0 symbol=RichText_Forward_94 status=cleaned name=vgui::RichText::vfunc_94 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_94(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings)
{
    return RichTextCommon_1404DAC80(self, settings);
}

extern "C" void RichTextCommon_1404DF1E0(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings); // 0x1404df1e0

// @decomp va=0x1404dfaf0 symbol=RichText_Forward_95 status=cleaned name=vgui::RichText::vfunc_95 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_95(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings)
{
    return RichTextCommon_1404DF1E0(self, settings);
}

extern "C" void RichTextCommon_1404DF590(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings); // 0x1404df590

// @decomp va=0x1404dfb00 symbol=RichText_Forward_96 status=cleaned name=vgui::RichText::vfunc_96 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_96(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* settings)
{
    return RichTextCommon_1404DF590(self, settings);
}

extern "C" void RichTextCommon_1404DAE40(vgui::RichTextThreadSafeLayout* self); // 0x1404dae40

// @decomp va=0x1404dfb10 symbol=RichText_Forward_104 status=cleaned name=vgui::RichText::vfunc_104 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_104(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DAE40(self);
}

extern "C" void RichTextCommon_1404DDF10(vgui::RichTextThreadSafeLayout* self, int code); // 0x1404ddf10

// @decomp va=0x1404dfb20 symbol=RichText_Forward_129 status=cleaned name=vgui::RichText::vfunc_129 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_129(vgui::RichTextThreadSafeLayout* self, int code)
{
    return RichTextCommon_1404DDF10(self, code);
}

extern "C" void RichTextCommon_1404DEFE0(vgui::RichTextThreadSafeLayout* self, int index); // 0x1404defe0

// @decomp va=0x1404dfb30 symbol=RichText_Forward_282 status=cleaned name=vgui::RichText::vfunc_282 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_282(vgui::RichTextThreadSafeLayout* self, int index)
{
    return RichTextCommon_1404DEFE0(self, index);
}

extern "C" void RichTextCommon_1404DDC10(vgui::RichTextThreadSafeLayout* self, int code); // 0x1404ddc10

// @decomp va=0x1404dfb50 symbol=RichText_Forward_110 status=cleaned name=vgui::RichText::vfunc_110 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_110(vgui::RichTextThreadSafeLayout* self, int code)
{
    return RichTextCommon_1404DDC10(self, code);
}

extern "C" void RichTextCommon_1404DDDB0(vgui::RichTextThreadSafeLayout* self, int code); // 0x1404dddb0

// @decomp va=0x1404dfb60 symbol=RichText_Forward_111 status=cleaned name=vgui::RichText::vfunc_111 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_111(vgui::RichTextThreadSafeLayout* self, int code)
{
    return RichTextCommon_1404DDDB0(self, code);
}

extern "C" void RichTextCommon_1404DAF90(vgui::RichTextThreadSafeLayout* self); // 0x1404daf90

// @decomp va=0x1404dfb70 symbol=RichText_Forward_11 status=cleaned name=vgui::RichText::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_11(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DAF90(self);
}

extern "C" void RichTextCommon_1404DE220(vgui::RichTextThreadSafeLayout* self); // 0x1404de220

// @decomp va=0x1404dfb90 symbol=RichText_Forward_284 status=cleaned name=vgui::RichText::vfunc_284 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_284(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DE220(self);
}

extern "C" void RichTextCommon_1404DE2E0(vgui::RichTextThreadSafeLayout* self); // 0x1404de2e0

// @decomp va=0x1404dfba0 symbol=RichText_Forward_285 status=cleaned name=vgui::RichText::vfunc_285 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_285(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DE2E0(self);
}

extern "C" void RichTextCommon_1404DE520(vgui::RichTextThreadSafeLayout* self, int count); // 0x1404de520

// @decomp va=0x1404dfbb0 symbol=RichText_Forward_286 status=cleaned name=vgui::RichText::vfunc_286 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_286(vgui::RichTextThreadSafeLayout* self, int count)
{
    return RichTextCommon_1404DE520(self, count);
}

extern "C" void RichTextCommon_1404DC2F0(vgui::RichTextThreadSafeLayout* self, int offset); // 0x1404dc2f0

// @decomp va=0x1404dfbf0 symbol=RichText_Forward_291 status=cleaned name=vgui::RichText::vfunc_291 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_291(vgui::RichTextThreadSafeLayout* self, int offset)
{
    return RichTextCommon_1404DC2F0(self, offset);
}

extern "C" void RichTextCommon_1404DD620(vgui::RichTextThreadSafeLayout* self); // 0x1404dd620

// @decomp va=0x1404dfc00 symbol=RichText_Forward_292 status=cleaned name=vgui::RichText::vfunc_292 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_292(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DD620(self);
}

extern "C" void RichTextCommon_1404DE900(vgui::RichTextThreadSafeLayout* self); // 0x1404de900

// @decomp va=0x1404dfc10 symbol=RichText_Forward_293 status=cleaned name=vgui::RichText::vfunc_293 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_293(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DE900(self);
}

extern "C" int RichTextCommon_1404DEC50(vgui::RichTextThreadSafeLayout* self, int* line); // 0x1404dec50

// @decomp va=0x1404dfc30 symbol=RichText_Forward_295 status=cleaned name=vgui::RichText::vfunc_295 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int RichText_Forward_295(vgui::RichTextThreadSafeLayout* self, int* line)
{
    return RichTextCommon_1404DEC50(self, line);
}

extern "C" void RichTextCommon_1404DD990(vgui::RichTextThreadSafeLayout* self); // 0x1404dd990

// @decomp va=0x1404dfc40 symbol=RichText_Forward_298 status=cleaned name=vgui::RichText::vfunc_298 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_298(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DD990(self);
}

extern "C" void RichTextCommon_1404DF790(vgui::RichTextThreadSafeLayout* self); // 0x1404df790

// @decomp va=0x1404dfc50 symbol=RichText_Forward_299 status=cleaned name=vgui::RichText::vfunc_299 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_299(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DF790(self);
}

extern "C" void RichTextCommon_1404DCFA0(vgui::RichTextThreadSafeLayout* self); // 0x1404dcfa0

// @decomp va=0x1404dfc60 symbol=RichText_Forward_300 status=cleaned name=vgui::RichText::vfunc_300 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichText_Forward_300(vgui::RichTextThreadSafeLayout* self)
{
    return RichTextCommon_1404DCFA0(self);
}
