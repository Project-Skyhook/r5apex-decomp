// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cfloat>
#include <cstring>

// --- Merged from rd1_dispatch_queued_render.cpp ---
namespace src_u0 {
// Source Engine materialsystem: DispatchQueuedRender implementation.

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;
    volatile s64 progress;
};
extern "C" void Mat_AdvanceLinkCursor(CommandBuffer*);
}

// @decomp va=0x1403deb90 symbol=DispatchQueuedRender_1403DEB90 status=cleaned name=DispatchQueuedRender subsys=rendering
extern "C" DECOMP_NOINLINE void DispatchQueuedRender_1403DEB90(CommandBuffer* buffer)
{
    using Playback = void (*)(CommandBuffer*);
    auto progress = static_cast<u64>(buffer->progress);
    u32 read = static_cast<u32>(progress >> 32);
    if (read != static_cast<u32>(progress))
    {
        do
        {
            _ReadWriteBarrier();
            const u64 offset = buffer->readOffset;
            const auto playback = *reinterpret_cast<Playback*>(buffer->data + offset);
            buffer->readOffset = offset + sizeof(Playback);
            playback(buffer);
            if (playback != Mat_AdvanceLinkCursor)
            {
                const auto advanced = static_cast<u64>(buffer->readOffset) << 32;
                const auto previous = static_cast<u64>(read) << 32;
                progress = static_cast<u64>(_InterlockedExchangeAdd64(&buffer->progress, advanced - previous));
                read = buffer->readOffset;
            }
        } while (read != static_cast<u32>(progress));
    }
}
} // namespace src_u0

// --- Merged from rd1_execute_render_flush.cpp ---
namespace src_u1 {
// Source Engine materialsystem: ExecuteRenderFlush implementation.

namespace
{
struct DeviceContext
{
    void** methods;
};
struct RenderConfig
{
    u8 reserved[0x6c];
    int enabled;
};
extern "C" void* g_Query_1671fc760;
extern "C" DeviceContext* g_pD3D11Ctx_14d3f7f10;
extern "C" RenderConfig* g_SyncQueryWait_141985C88;
extern "C" RenderConfig* g_SyncQueryHelpJobs_141F075A8;
extern "C" bool D3D11_IsSyncQueryComplete();
extern "C" bool Help_14045BAC0(bool (*)(), void*, u64, u64);
}

// @decomp va=0x1404079f0 symbol=ExecuteRenderFlush_1404079F0 status=cleaned name=ExecuteRenderFlush subsys=rendering
extern "C" DECOMP_NOINLINE void ExecuteRenderFlush_1404079F0()
{
    void* query = g_Query_1671fc760;
    if (!query)
        return;

    using End = void (*)(DeviceContext*, void*);
    using GetData = int (*)(DeviceContext*, void*, void*, u32, u32);
    auto* context = g_pD3D11Ctx_14d3f7f10;
    reinterpret_cast<End>(context->methods[0xe0 / 8])(context, query);
    context = g_pD3D11Ctx_14d3f7f10;
    if (reinterpret_cast<GetData>(context->methods[0xe8 / 8])(context, g_Query_1671fc760, nullptr, 0, 0) != 1)
        return;

    if (!g_SyncQueryWait_141985C88->enabled)
    {
        _mm_pause();
        return;
    }

    while (!Help_14045BAC0(D3D11_IsSyncQueryComplete, nullptr, ~0ULL,
        -static_cast<u64>(g_SyncQueryHelpJobs_141F075A8->enabled != 0)))
    {
        context = g_pD3D11Ctx_14d3f7f10;
        if (reinterpret_cast<GetData>(context->methods[0xe8 / 8])(context, g_Query_1671fc760, nullptr, 0, 0) != 1)
            break;
        _mm_pause();
    }
}
} // namespace src_u1

// --- Merged from rd1_filter_vector.cpp ---
namespace src_u2 {
// Source Engine materialsystem: NormalizeFilterVector implementation.

struct TextureVector2D
{
    float x, y;
};

// @decomp va=0x14041f910 symbol=NormalizeFilterVector_14041F910 status=cleaned name=NormalizeFilterVector subsys=rendering
extern "C" DECOMP_NOINLINE float NormalizeFilterVector_14041F910(TextureVector2D* vector)
{
    const float y = vector->y;
    const float x = vector->x;
    const float sum = y * y + x * x;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sum)));
    const float inverse = 1.0f / (length + FLT_MIN);
    vector->x *= inverse;
    vector->y *= inverse;
    return length;
}
} // namespace src_u2

// --- Merged from rd1_flush_batches_large.cpp ---
namespace src_u3 {
// Source Engine materialsystem: FlushRenderBatches implementation.

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};
using Playback = void (*)(CommandBuffer*);
extern "C" CommandBuffer* Reserve_1403DE660(Playback, u32, u32);
extern "C" void Commit_1403DF1B0(u32);
struct Batch
{
    byte reserved[0x1a8];
    int first, second;
    byte padding[0x1c890];
    unsigned start, end;
};
struct State
{
    byte reserved[0x74];
    int first, second;
    unsigned start;
};
struct Command
{
    void (*apply)(State*, unsigned, unsigned, int, int, int, int, bool);
    State* state;
    unsigned start, end;
    int x, y, x2, y2;
    bool final;
};
extern "C" Batch* g_Batches_14D3F7D10[4];
extern "C" State* g_State_14D3F7D38;
static unsigned g_Count_14C1DF3BC;
static int g_Enabled_14D3F1438;
extern "C" void Play_1403F8B40(CommandBuffer*);
extern "C" void Apply_1403F7A30(State*, unsigned, unsigned, int, int, int, int, bool);
}

// @decomp va=0x1403f7f00 symbol=FlushRenderBatches_1403F7F00 status=cleaned name=FlushRenderBatches subsys=rendering
extern "C" DECOMP_NOINLINE void FlushRenderBatches_1403F7F00()
{
    if (!g_Count_14C1DF3BC)
        return;
    State* state = g_State_14D3F7D38;
    int x = state->first = g_Batches_14D3F7D10[0]->first;
    int y = state->second = g_Batches_14D3F7D10[0]->second;
    state->start = g_Batches_14D3F7D10[0]->start;
    if (g_Enabled_14D3F1438)
    {
        Batch* last = g_Batches_14D3F7D10[g_Count_14C1DF3BC - 1];
        unsigned end = last->end + 1;
        unsigned start = last->start;
        CommandBuffer* buffer = Reserve_1403DE660(Play_1403F8B40, sizeof(Command), alignof(Command) - 1);
        u64 address;
        _addcarry_u64(0, buffer->writeOffset, reinterpret_cast<u64>(buffer->data), &address);
        Command* cmd = reinterpret_cast<Command*>(address);
        memset(cmd, 0, sizeof(Command));
        cmd->apply = Apply_1403F7A30;
        cmd->state = state;
        cmd->start = start;
        cmd->end = end;
        cmd->x = x;
        cmd->y = y;
        cmd->x2 = x;
        cmd->y2 = y;
        cmd->final = false;
        Commit_1403DF1B0(sizeof(Command));
    }
    memset(g_Batches_14D3F7D10, 0, sizeof(g_Batches_14D3F7D10));
    g_Count_14C1DF3BC = 0;
    g_Enabled_14D3F1438 = 0;
}
} // namespace src_u3

// --- Merged from rd1_free_stream_buffers.cpp ---
namespace src_u4 {
// Source Engine materialsystem: FreeTextureStreamingBuffers implementation.

namespace
{
struct Allocator
{
    void** methods;
};
struct StreamBuffer
{
    void* data;
    u8 reserved[16];
};
struct StreamingFlags
{
    u8 request;
    u8 active;
    u8 pending;
};

extern "C" uintptr_t g_StreamLock_1635C7940;
extern "C" StreamingFlags g_StreamingFlags_1635A7590;
extern "C" void* g_StreamScratch_1635A76A0;
extern "C" void* g_StreamIndex_1635A7830;
extern "C" void* g_StreamOffsets_1635A7838;
extern "C" void* g_StreamMetadata_1635A7840;
extern "C" StreamBuffer g_StreamBuffers_1635A7858[4];
extern "C" int g_StreamFile_1635A7698;
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void ReleaseFile_140439400(int);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(uintptr_t*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(uintptr_t*);

FORCEINLINE void FreeStreamMemory(void* memory)
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, memory);
}
}

// @decomp va=0x1403e9720 symbol=FreeTextureStreamingBuffers_1403E9720 status=cleaned name=FreeTextureStreamingBuffers subsys=rendering
extern "C" DECOMP_NOINLINE void FreeTextureStreamingBuffers_1403E9720()
{
    AcquireSRWLockExclusive(&g_StreamLock_1635C7940);
    const bool active = g_StreamingFlags_1635A7590.active != 0;
    g_StreamingFlags_1635A7590.request = 0;
    if (active)
    {
        FreeStreamMemory(g_StreamIndex_1635A7830);
        g_StreamIndex_1635A7830 = nullptr;
        FreeStreamMemory(g_StreamOffsets_1635A7838);
        g_StreamOffsets_1635A7838 = nullptr;
        FreeStreamMemory(g_StreamMetadata_1635A7840);
        g_StreamMetadata_1635A7840 = nullptr;
        FreeStreamMemory(g_StreamScratch_1635A76A0);
        g_StreamScratch_1635A76A0 = nullptr;
        size_t count = 4;
        auto* buffer = g_StreamBuffers_1635A7858;
        do
        {
            FreeStreamMemory(buffer->data);
            buffer->data = nullptr;
            ++buffer;
        } while (--count);
        if (g_StreamFile_1635A7698 != -1)
        {
            ReleaseFile_140439400(g_StreamFile_1635A7698);
            g_StreamFile_1635A7698 = -1;
        }
        g_StreamingFlags_1635A7590.active = 0;
        g_StreamingFlags_1635A7590.pending = 0;
    }
    ReleaseSRWLockExclusive(&g_StreamLock_1635C7940);
}
} // namespace src_u4

// --- Merged from rd1_gaussian_shaders.cpp ---
namespace src_u5 {
// Source Engine materialsystem: ResolveGaussianBlurShaders implementation.

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};
using Playback = void (*)(CommandBuffer*);
using Work = void (*)();
using AssetKeyFn = void* (*)(const char*);

extern "C" CommandBuffer* (*g_pfnReserve_14C1DF318)(Playback, u32, u32);
extern "C" void (*g_pfnCommit_14C1DF328)(u32);
extern "C" void IssueQueuedCall_14026AA50(CommandBuffer*);
extern "C" void* FindAlignedAssetKey_14046CD60(const char*);
extern "C" void* FindUnalignedAssetKey_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup(void*);

extern "C" int g_BlurShaderMode_14C1DF3B4;
extern "C" u32 g_ResourceGeneration_14D3FC840;
extern "C" u32 g_BlurCacheIndex_14C1DF450;
extern "C" u32 g_BlurCacheGeneration_14C1DF454;
extern "C" void* g_Blur1_14C1DF3C0;
extern "C" void* g_Blur2_14C1DF3C8;
extern "C" void* g_Blur4_14C1DF3D0;
extern "C" void* g_DepthBlur1_14C1DF3D8;
extern "C" void* g_DepthBlur2_14C1DF3E0;
extern "C" void* g_DepthBlur4_14C1DF3E8;

FORCEINLINE bool IsRenderQueueActive()
{
    const auto slots = reinterpret_cast<const u64*>(__readgsqword(0x58));
    const auto offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x10));
    return *reinterpret_cast<const u32*>(slots[0] + offset) != 0;
}

FORCEINLINE void* FindShader(const char* name)
{
    const auto findKey = (reinterpret_cast<uintptr_t>(name) & 3) ? FindUnalignedAssetKey_14046CD70 : FindAlignedAssetKey_14046CD60;
    void* key = findKey(name);
    if (!key)
        return nullptr;
    return Pak_HashTableLookup(key);
}
}

// @decomp va=0x1403ec530 symbol=ResolveGaussianBlurShaders_1403EC530 status=cleaned name=ResolveGaussianBlurShaders subsys=rendering
extern "C" DECOMP_NOINLINE void ResolveGaussianBlurShaders_1403EC530()
{
    if (IsRenderQueueActive())
    {
        auto* buffer = g_pfnReserve_14C1DF318(IssueQueuedCall_14026AA50, sizeof(Work), sizeof(Work) - 1);
        *reinterpret_cast<Work*>(buffer->data + buffer->writeOffset) = ResolveGaussianBlurShaders_1403EC530;
        return g_pfnCommit_14C1DF328(sizeof(Work));
    }
    const u32 generation = g_ResourceGeneration_14D3FC840;
    g_BlurCacheIndex_14C1DF450 = 0;
    g_BlurCacheGeneration_14C1DF454 = generation;
    if (g_BlurShaderMode_14C1DF3B4 < 2)
    {
        g_Blur1_14C1DF3C0 = FindShader("shader/blur_gaussian_1.rpak");
        g_Blur2_14C1DF3C8 = FindShader("shader/blur_gaussian_2.rpak");
        g_Blur4_14C1DF3D0 = FindShader("shader/blur_gaussian_4.rpak");
        g_DepthBlur1_14C1DF3D8 = FindShader("shader/blur_gaussian_1_depthdependent.rpak");
        g_DepthBlur2_14C1DF3E0 = FindShader("shader/blur_gaussian_2_depthdependent.rpak");
        g_DepthBlur4_14C1DF3E8 = FindShader("shader/blur_gaussian_4_depthdependent.rpak");
        g_BlurShaderMode_14C1DF3B4 = 2;
    }
}
} // namespace src_u5
