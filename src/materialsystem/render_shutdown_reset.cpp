// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct ShaderRenderTable160
{
    u64 m_nHeader00;             // +0x00
    u8 m_Pad08[0x08];
    u64 m_nCounter10;            // +0x10
    u8* m_pItems18;              // +0x18
};

extern "C" ShaderRenderTable160* g_RenderTable_14C1DF458;
extern "C" u8* g_RenderState_14D3F7D38;
extern "C" u8* g_ShaderState_14D3F7E88;
extern "C" void Render_Shutdown_1404199C0(int);
extern "C" void ClearShaderHandleUsage_1404180C0();

static DECOMP_NOINLINE void ClearSlots_1403F46D0()
{
    ShaderRenderTable160* pTable = g_RenderTable_14C1DF458;
    if (pTable->m_nHeader00)
    {
        pTable->m_nCounter10 = 0;
        for (s32 i = 0; i < 50; ++i)
        {
            *(u64*)(pTable->m_pItems18 + i * 0xA0 + 0x90) = 0;
        }
    }
}
}

// @decomp va=0x14041aaf0 symbol=Render_ShutdownAll status=cleaned name=Render_ShutdownAll subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ShutdownAll()
{
    Render_Shutdown_1404199C0(0);
    ClearShaderHandleUsage_1404180C0();
    ClearSlots_1403F46D0();
    *(u64*)(g_RenderState_14D3F7D38 + 0x58) = 0;
    *(u64*)(g_ShaderState_14D3F7E88 + 0xf0) = 0;
}

// @decomp va=0x1403c0480 symbol=Render_ShutdownAndReset status=cleaned name=Render_ShutdownAndReset subsys=rendering
extern "C" DECOMP_NOINLINE void Render_ShutdownAndReset()
{
    Render_Shutdown_1404199C0(0);
    ClearShaderHandleUsage_1404180C0();
    ClearSlots_1403F46D0();
    *(u64*)(g_RenderState_14D3F7D38 + 0x58) = 0;
    *(u64*)(g_ShaderState_14D3F7E88 + 0xf0) = 0;
    ClearSlots_1403F46D0();
    *(u64*)(g_RenderState_14D3F7D38 + 0x58) = 0;
}
