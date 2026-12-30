// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <codecvt>

// --- Merged from rd1_clear_masks.cpp ---
namespace src_u0 {
// Source Engine materialsystem: CMatRenderContext::SetRenderClearFlag and CMatRenderContext::SetStencilClearFlags helpers.

extern "C" u16 g_StateWordA_163fe900c;
extern "C" u16 g_StateWordB_163fe900e;
extern "C" u16 g_StencilFlags_163FEA328;
extern "C" u16 g_StencilMask_163FEA32A;

// @decomp va=0x1403d1890 symbol=SetRenderClearFlag_1403D1890 status=cleaned name=CMatRenderContext::SetRenderClearFlag subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderClearFlag_1403D1890(void*, int clear)
{
    g_StateWordA_163fe900c |= 8;
    if (!clear)
    {
        g_StateWordB_163fe900e &= 0xfff7;
        return;
    }
    g_StateWordB_163fe900e |= 8;
    _ReadWriteBarrier();
}

// @decomp va=0x1403d0eb0 symbol=SetStencilClearFlags_1403D0EB0 status=cleaned name=CMatRenderContext::SetStencilClearFlags subsys=rendering
extern "C" DECOMP_NOINLINE void SetStencilClearFlags_1403D0EB0(void*, bool enable, bool full)
{
    const u16 base = g_StencilMask_163FEA32A & 0xffe0;
    g_StencilMask_163FEA32A = base;
    if (!enable)
    {
        g_StencilFlags_163FEA328 &= 0xffe0;
        return;
    }
    g_StencilFlags_163FEA328 |= 0x1f;
    g_StencilMask_163FEA32A = base | 7;
    if (full)
        g_StencilMask_163FEA32A = base | 0x17;
}
} // namespace src_u0

// --- Merged from rd1_codecvt_utf8.cpp ---
namespace src_u1 {
// Source Engine materialsystem: std::codecvt_utf8_utf16::do_out and std::codecvt_utf8_utf16::do_in helpers.

// @decomp va=0x140401a50 symbol=?do_out@?$codecvt@_WDU_Mbstatet@@@std@@MEBAHAEAU_Mbstatet@@PEB_W1AEAPEB_WPEAD3AEAPEAD@Z status=cleaned name=WideCharactersOut subsys=rendering
// @decomp va=0x140401b50 symbol=?do_unshift@?$codecvt@_WDU_Mbstatet@@@std@@MEBAHAEAU_Mbstatet@@PEAD1AEAPEAD@Z status=cleaned name=UnshiftWideCharacters subsys=rendering
// @decomp va=0x140402990 symbol=?do_out@?$codecvt_utf8_utf16@_W$0BAPPPP@$0A@@std@@MEBAHAEAU_Mbstatet@@PEB_W1AEAPEB_WPEAD3AEAPEAD@Z status=cleaned name=std::codecvt_utf8_utf16::do_out subsys=rendering
// @decomp va=0x140402b60 symbol=?do_in@?$codecvt_utf8_utf16@_W$0BAPPPP@$0A@@std@@MEBAHAEAU_Mbstatet@@PEBD1AEAPEBDPEA_W3AEAPEA_W@Z status=cleaned name=std::codecvt_utf8_utf16::do_in subsys=rendering
template class std::codecvt_utf8_utf16<wchar_t>;
} // namespace src_u1

// --- Merged from rd1_color_resource.cpp ---
namespace src_u2 {
// Source Engine materialsystem: CMatRenderContext::SetClearColor and CMaterialSystem::CreateStructuredBuffer helpers.
extern "C" float g_ClearColor_1671FC5D0[4];
// @decomp va=0x1403d16f0 symbol=SetClearColor_1403D16F0 status=cleaned name=CMatRenderContext::SetClearColor subsys=rendering
extern "C" DECOMP_NOINLINE void SetClearColor_1403D16F0(void*, u8 r, u8 g, u8 b)
{
    constexpr float scale = 1.f / 255.f;
    g_ClearColor_1671FC5D0[0] = r * scale;
    g_ClearColor_1671FC5D0[1] = g * scale;
    g_ClearColor_1671FC5D0[3] = 1.0f;
    g_ClearColor_1671FC5D0[2] = b * scale;
}

extern "C" unsigned CreateStructuredBuffer_1403F0640(unsigned stride, unsigned count, const void* data, const char* name, u16 flags);
// @decomp va=0x1403c6730 symbol=CreateStructuredBuffer_1403C6730 status=cleaned name=CMaterialSystem::CreateStructuredBuffer subsys=rendering
extern "C" DECOMP_NOINLINE unsigned CreateStructuredBuffer_1403C6730(void*, unsigned stride, unsigned count, const char* name)
{
    return CreateStructuredBuffer_1403F0640(stride, count, nullptr, name, 0x90);
}
} // namespace src_u2
