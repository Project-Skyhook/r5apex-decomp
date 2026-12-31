#include "tier0/platform.h"

namespace
{
struct ScratchDesc
{
    u64 data;      // +0x00
    u32 stride;  // +0x08
    s32 bank;    // +0x0c
    u32 offset;  // +0x10
    s32 count;   // +0x14
};
static_assert(sizeof(ScratchDesc) == 24, "Vertex allocation descriptor");
struct ID3D11Resource;
extern "C" byte __ImageBase[];
extern "C" void* LockVertexBuffer_140407DE0(ID3D11Resource*, u32, u8);
extern "C" u32 g_ActiveScratchIdx_1671FCFF8;
extern "C" u32 g_ScratchMode_163F0F328;
extern "C" ID3D11Resource* g_pCurBuf_14d3fc5e8;
extern "C" s32 g_nBufType_14d3fc5b8;
extern "C" __declspec(align(16)) ScratchDesc g_LastScratch_14D3FC5C0;
}

// @decomp va=0x140408d00 symbol=Render_AllocScratch status=cleaned name=Render_AllocScratch subsys=rendering
extern "C" DECOMP_NOINLINE void* Render_AllocScratch(s32 count, ScratchDesc* __restrict desc, s32 tag)
{
    auto* banks = reinterpret_cast<const s32*>(__ImageBase + 0x271fcfb8);
    auto* remaining = reinterpret_cast<const u32*>(__ImageBase + 0xd3fc4d0);
    auto* overflow = __ImageBase + 0xd3fc4e0;
    auto* failedBytes = reinterpret_cast<u32*>(__ImageBase + 0xd3fc4fc);

    const s32 bank = banks[g_ActiveScratchIdx_1671FCFF8];
    const u32 bytes = (desc->stride * count + 15u) & ~15u;
    if (bytes > remaining[bank])
    {
        overflow[bank] = 1;
        failedBytes[static_cast<s64>(bank) * 23 + tag] += bytes;
        return nullptr;
    }

    void* ptr = LockVertexBuffer_140407DE0(g_pCurBuf_14d3fc5e8, g_LastScratch_14D3FC5C0.offset, g_ScratchMode_163F0F328 > 1);
    if (ptr)
    {
        desc->offset = g_LastScratch_14D3FC5C0.offset;
        desc->bank = bank;
        desc->count = count;
        g_nBufType_14d3fc5b8 = tag;

        g_LastScratch_14D3FC5C0 = *desc;
    }
    return ptr;
}

// @decomp va=0x140408dd0 symbol=Render_AllocRemainingScratch status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void* Render_AllocRemainingScratch(ScratchDesc* desc, s32 tag)
{
    auto* banks = reinterpret_cast<const s32*>(__ImageBase + 0x271fcfb8);
    auto* remaining = reinterpret_cast<const u32*>(__ImageBase + 0xd3fc4d0);
    auto* overflow = __ImageBase + 0xd3fc4e0;
    auto* tagOverflow = __ImageBase + 0xd3fc4e4;
    const s64 index = tag;
    const s64 bank = banks[g_ActiveScratchIdx_1671FCFF8];
    const u32 count = remaining[bank] / desc->stride;
    if (count == 0)
    {
        overflow[bank] = 1;
        tagOverflow[index] = 1;
        return nullptr;
    }
    return Render_AllocScratch(static_cast<s32>(count), desc, tag);
}
