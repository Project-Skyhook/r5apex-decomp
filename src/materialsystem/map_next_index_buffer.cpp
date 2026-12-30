// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

extern "C" void __fastcall MatSys_PresentSync_140407BC0(void); // 0x140407bc0

extern "C" u32 g_MatFrameIdx_1671FC8C0;      // 0x1671fc8c0
extern "C" u32 g_MatSyncedIdx_1671FC8C4;     // 0x1671fc8c4
extern "C" void* g_pD3D11Ctx_14d3f7f10;   // 0x14d3f7f10
extern "C" void* g_MatBufTable_1671FC880[];  // 0x1671fc880 (offset +0x20)
extern "C" void* g_DynamicIB_14d3fc5f8;      // 0x14d3fc5f8
extern "C" void* g_MatCurView_1671FC8B8;     // 0x1671fc8b8
extern "C" u32 g_IbMode_163f0f328;     // 0x163f0f328
extern "C" u32 g_MatNullViewCount_1696A9FEC; // 0x1696a9fec
extern "C" u32 g_MatFailViewCount_1696A9FE4; // 0x1696a9fe4

struct MappedResource
{
    void* data;
    u32 rowPitch;
    u32 depthPitch;
};

struct DeviceContextMethods
{
    void* pad[14];
    s32(__fastcall* Map)(void*, void*, u32, u32, u32, MappedResource*); // +0x70
    void(__fastcall* Unmap)(void*, void*, u32);                 // +0x78
};

// @decomp va=0x1403bedd0 symbol=CMaterialSystem_MapNextIndexBuffer status=cleaned name=CMaterialSystem_vfunc_120 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSystem_MapNextIndexBuffer()
{
    void** buffers = g_MatBufTable_1671FC880 + 4;
    void* cur = buffers[g_MatFrameIdx_1671FC8C0];
    g_DynamicIB_14d3fc5f8 = cur;
    DeviceContextMethods* vt = *reinterpret_cast<DeviceContextMethods**>(g_pD3D11Ctx_14d3f7f10);
    vt->Unmap(g_pD3D11Ctx_14d3f7f10, cur, 0);

    if (g_MatFrameIdx_1671FC8C0 != g_MatSyncedIdx_1671FC8C4)
        MatSys_PresentSync_140407BC0();

    u32 next = g_MatFrameIdx_1671FC8C0 + 1;
    if (next == 3)
        next = 0;
    g_MatFrameIdx_1671FC8C0 = next;

    MappedResource mapped;
    s32 flags = (g_IbMode_163f0f328 <= 1u) ? 5 : 4;
    void* buffer = buffers[next];
    auto* context = g_pD3D11Ctx_14d3f7f10;
    vt = *reinterpret_cast<DeviceContextMethods**>(context);
    const auto address = _mm_cvtsi64_si128(reinterpret_cast<s64>(vt));
    vt = reinterpret_cast<DeviceContextMethods*>(_mm_cvtsi128_si64(address));
    s32 hr = vt->Map(context, buffer, 0, flags, 0, &mapped);
    if (hr >= 0)
    {
        if (mapped.data)
        {
            g_MatCurView_1671FC8B8 = mapped.data;
        }
        else
        {
            if (g_MatNullViewCount_1696A9FEC < 60)
                ++g_MatNullViewCount_1696A9FEC;
            g_MatCurView_1671FC8B8 = nullptr;
        }
    }
    else
    {
        if (g_MatFailViewCount_1696A9FE4 < 60)
            ++g_MatFailViewCount_1696A9FE4;
        g_MatCurView_1671FC8B8 = nullptr;
    }
}
