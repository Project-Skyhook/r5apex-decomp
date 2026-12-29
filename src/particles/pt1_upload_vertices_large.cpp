// Source Engine particles: UploadParticleVertices and UploadParticleIndices implementations.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GroupData
{
    byte* vertices;
    int count;
    u32 firstVertex;
};
struct RenderEntry
{
    void* collection;
    GroupData* data;
    u16 renderer, group;
    u32 flags;
};
struct BuildState
{
    void* format;
    u32 stride;
    byte reservedC[8];
    u32 vertexCount;
    int handle;
    byte reserved1C[4];
    RenderEntry* entries;
    bool uploaded;
    byte reserved29[7];
    GroupData* waiting;
};
struct RenderContext
{
    struct Methods
    {
        void* reserved0;
        void (*Release)(RenderContext*);
        void* reserved10[81];
        byte* (*BeginVertices)(RenderContext*, u32, BuildState*, u32);
        void* reserved2A0;
        void (*FinishVertices)(RenderContext*, u32);
    }* methods;
};
struct ScopedContext
{
    RenderContext* value;
    ~ScopedContext()
    {
        if (value)
            value->methods->Release(value);
    }
    RenderContext* operator->() const { return value; }
};

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[126];
        RenderContext* (*GetContext)(MaterialSystem*);
    }* methods;
};

using WaitPredicate = bool (*)();
extern "C" bool ParticleRender_IsValidState();
extern "C" bool Help_14045BAC0(WaitPredicate, void*, u64, u64);
extern "C" void HelpOrSleep_14045A1D0(WaitPredicate, void*, u64, u64, void*, bool);
extern "C" void* memmove_14119e100(void*, const void*, size_t);
extern "C" MaterialSystem* g_Materials_14D40B320;
extern "C" BuildState g_ParticleBuildState_1694B44D8;
extern "C" int g_ParticleIndexBuffers_1694B4510[10];
extern "C" byte* (*g_LockParticleIndexBuffer_14C119AA0)(int);
extern "C" void (*g_UnlockParticleIndexBuffer_14C119AA8)(int);

FORCEINLINE u32 ComputeVertexOffsets(RenderEntry* entries, const RenderEntry* end)
{
    u32 vertexCount = 0;
    for (auto* entry = entries; entry != end; ++entry)
    {
        auto* data = entry->data;
        int size = data->count;
        if (size == -2)
        {
            g_ParticleBuildState_1694B44D8.waiting = data;
            _ReadWriteBarrier();
            if (!Help_14045BAC0(ParticleRender_IsValidState, nullptr, ~0ull, 0))
                HelpOrSleep_14045A1D0(ParticleRender_IsValidState, nullptr, ~0ull, 0, nullptr, true);
            data = entry->data;
            size = data->count;
        }
        data->firstVertex = vertexCount;
        vertexCount += size;
    }
    g_ParticleBuildState_1694B44D8.vertexCount = vertexCount;
    return vertexCount;
}

FORCEINLINE void CopyGroups(byte* vertices, u32 stride, RenderEntry* entries, const RenderEntry* end)
{
    u32 position = 0;
    for (; entries != end; ++entries)
    {
        const GroupData* data = entries->data;
        int size = data->count;
        memmove_14119e100(vertices + position * stride, data->vertices, u32(size) * stride);
        position += size;
    }
}
}

// @decomp va=0x140af4650 symbol=UploadParticleVertices_140AF4650 status=cleaned name=UploadParticleVertices subsys=particles
extern "C" DECOMP_NOINLINE void UploadParticleVertices_140AF4650(void* format, u32 stride,
    RenderEntry* entries, u32 count, u32 flags)
{
    g_ParticleBuildState_1694B44D8.uploaded = false;
    ScopedContext context{g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320)};
    g_ParticleBuildState_1694B44D8.entries = entries;
    g_ParticleBuildState_1694B44D8.format = format;
    auto* end = entries + count;
    g_ParticleBuildState_1694B44D8.stride = stride;
    g_ParticleBuildState_1694B44D8.handle = -1;

    const u32 vertexCount = ComputeVertexOffsets(entries, end);

    if (vertexCount)
    {
        auto* vertices = context->methods->BeginVertices(context.value, vertexCount, &g_ParticleBuildState_1694B44D8, flags);
        if (vertices)
        {
            CopyGroups(vertices, stride, entries, end);
            context->methods->FinishVertices(context.value, g_ParticleBuildState_1694B44D8.vertexCount);
            g_ParticleBuildState_1694B44D8.uploaded = true;
        }
    }
}


// @decomp va=0x140af47e0 symbol=UploadParticleIndices_140AF47E0 status=cleaned name=UploadParticleIndices subsys=particles
extern "C" DECOMP_NOINLINE void UploadParticleIndices_140AF47E0(u32 stride, RenderEntry* entries, u32 count)
{
    auto& state = g_ParticleBuildState_1694B44D8;
    state.uploaded = false;
    ScopedContext context{g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320)};
    state.entries = entries;
    state.format = nullptr;
    auto* end = entries + count;
    state.stride = 0;

    const u32 vertexCount = ComputeVertexOffsets(entries, end);

    if (!vertexCount)
        return;
    if (vertexCount > 2048)
    {
        state.handle = -1;
        return;
    }

    unsigned long highest;
    const int exponent = _BitScanReverse(&highest, vertexCount - 1) ? highest + 1 : 0;
    int slot = exponent - 2;
    slot = slot > 0 ? slot : 0;
    const int handle = g_ParticleIndexBuffers_1694B4510[u32(slot)];
    state.handle = handle;
    if (handle == -1)
        return;
    byte* vertices = g_LockParticleIndexBuffer_14C119AA0(handle);
    if (!vertices)
        return;

    CopyGroups(vertices, stride, entries, end);
    g_UnlockParticleIndexBuffer_14C119AA8(state.handle);
    state.uploaded = true;
}
