#include "materialsystem/mapped_buffer.h"
#include "materialsystem/render_task_queue.h"
#include <intrin.h>
#include <cstring>

using namespace RenderDevice;

namespace
{
struct Constants
{
    __m128 vectors[8];
};
extern "C" void* g_ConstantBuffer_14D3F7C78;
extern "C" Constants g_Constants_14D3F7C90;
}

// @decomp va=0x1403f5dd0 symbol=UploadRenderConstants_1403F5DD0 status=cleaned name=UploadRenderConstants subsys=rendering
extern "C" DECOMP_NOINLINE void UploadRenderConstants_1403F5DD0()
{
    auto slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    const u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x10));
    if (*reinterpret_cast<const int*>(slots[0] + offset))
    {
        return RenderTaskQueue::Queue(UploadRenderConstants_1403F5DD0);
    }

    ++g_Constants_14D3F7C90.vectors[1].m128_i32[0];
    {
        MapData mapped;
        auto* context = g_DeviceContext_14D3F7F10;
        context->methods->Map(context, g_ConstantBuffer_14D3F7C78, 0, 4, 0, &mapped);
        std::memcpy(mapped.data, &g_Constants_14D3F7C90, sizeof(g_Constants_14D3F7C90));
    }
    return g_DeviceContext_14D3F7F10->methods->Unmap(g_DeviceContext_14D3F7F10, g_ConstantBuffer_14D3F7C78, 0);
}
