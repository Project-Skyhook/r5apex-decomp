// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include <cstring>
#include <utility>
#include <stdlib.h>
#include <process.h>
#include <windows.h>
#include <timeapi.h>
#include <xmmintrin.h>

// --- Merged from ec2_model_lighting_large.cpp ---
namespace src_u0 {
// Source Engine engine: CModelRender::SetModelLightingState implementation.

namespace
{
struct PackedLighting
{
    __m128i coefficients[2];
    __m128 extra;
};
struct LightingState
{
    __m128 coefficients[4];
    __m128 extra;
};
struct RenderData
{
    byte reserved0[0x110];
    const PackedLighting* entries;
    byte reserved1[0x60];
    const void* handles;
};
struct Context
{
    struct Methods
    {
        void* addRef;
        void (*Release)(Context*);
        void (*SetLightingHandle)(Context*, const void*, u16);
        void* reserved[25];
        void (*SetLightingState)(Context*, const LightingState*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[126];
        Context* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};
extern "C" RenderData* g_RenderData_141740D58;
extern "C" MaterialSystem* g_Materials_14D40B320;
extern "C" __m128 g_LightingScale_1415BD210;
extern "C" __m128 g_LightingAdjust_1415BD830;
extern "C" unsigned FindLightingIndex_140256720(const void*, int*, u16*);

static FORCEINLINE void UnpackLighting(const PackedLighting* packed, LightingState& state)
{
    const __m128 scale = g_LightingScale_1415BD210;
    __m128i first = _mm_loadu_si128(&packed->coefficients[0]);
    __m128i second = _mm_loadu_si128(&packed->coefficients[1]);
    state.coefficients[0] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(first, first), 16)), scale);
    state.coefficients[1] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpackhi_epi16(first, first), 16)), scale);
    state.coefficients[2] = _mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpacklo_epi16(second, second), 16)), scale);
    state.coefficients[3] = _mm_mul_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_srai_epi32(_mm_unpackhi_epi16(second, second), 16)), scale), g_LightingAdjust_1415BD830);
    state.extra = _mm_loadu_ps(reinterpret_cast<const float*>(&packed->extra));
}
}

// @decomp va=0x140243930 symbol=SetModelLightingState_140243930 status=cleaned name=CModelRender::SetModelLightingState subsys=engine_core
extern "C" DECOMP_NOINLINE void SetModelLightingState_140243930(void*, const void* model)
{
    int unusedIndex = -1;
    u16 handle = 0xffff;
    unsigned index = FindLightingIndex_140256720(model, &unusedIndex, &handle);
    LightingState state;
    UnpackLighting(g_RenderData_141740D58->entries + index, state);
    Context* context = g_Materials_14D40B320->methods->GetRenderContext(g_Materials_14D40B320);
    context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(context))));
    context->methods->SetLightingState(context, &state);
    if (handle != 0xffff)
        context->methods->SetLightingHandle(context, g_RenderData_141740D58->handles, handle);
    context->methods->Release(context);
}
} // namespace src_u0

// --- Merged from ec2_model_loader.cpp ---
namespace src_u1 {
// Source Engine engine: CModelLoader::ClearModels and CModelLoader::PurgeUnusedModels helpers.

struct PoolNode_GS;
void Pool_FreeBlobs_140479530(PoolNode_GS*);

namespace
{
struct Model
{
    byte reserved[0x108];
    unsigned flags;
};
struct ModelEntry
{
    byte reserved[0x10];
    Model* model;
};
struct ModelLoader
{
    byte reserved[0x10];
    ModelEntry* entries;
    byte padding[0x12];
    u16 count;
    byte mapState[0x38 - 0x2c];
    byte modelPool[0x30];
};
extern "C" void UnloadModel_140256480(ModelLoader*, Model*);

}

// @decomp va=0x140253480 symbol=ClearModels_140253480 status=cleaned name=CModelLoader::ClearModels subsys=engine_core
extern "C" DECOMP_NOINLINE void ClearModels_140253480(ModelLoader* loader)
{
    u16 count = loader->count;
    size_t index = 0;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = loader->entries[index].model;
            model->flags &= ~2u;
            if (model->flags & 1)
                UnloadModel_140256480(loader, model);
            ++index;
        } while (--remaining != 0);
    }
    Pool_FreeBlobs_140479530(reinterpret_cast<PoolNode_GS*>(loader->modelPool));
}

// @decomp va=0x140254460 symbol=PurgeUnusedModels_140254460 status=cleaned name=CModelLoader::PurgeUnusedModels subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeUnusedModels_140254460(ModelLoader* loader)
{
    u16 count = loader->count;
    size_t index = 0;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = loader->entries[index].model;
            if (!(model->flags & 2) && (model->flags & 1))
                UnloadModel_140256480(loader, model);
            ++index;
        } while (--remaining != 0);
    }
}
} // namespace src_u1

// --- Merged from ec2_network_compress_large.cpp ---
namespace src_u2 {
// Source Engine engine: NET_BufferToBufferCompress implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
        void* reserved2[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
struct CompressionState
{
    byte reserved[0x10];
    int bufferSize;
};
extern "C" void* CompressLZSS_140479180(CompressionState*, const void*, size_t, void*, size_t*);

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140268220 symbol=CompressNetworkBuffer_140268220 status=cleaned name=NET_BufferToBufferCompress subsys=engine_core
extern "C" DECOMP_NOINLINE bool CompressNetworkBuffer_140268220(void* out, size_t* outSize, const void* in, size_t inSize)
{
    CompressionState state;
    state.bufferSize = 4096;
    auto* allocator = GetAllocator();
    void* buffer = allocator->methods->Allocate(allocator, inSize);
    size_t size = inSize;
    if (CompressLZSS_140479180(&state, in, inSize, buffer, &size))
    {
        if (!buffer)
            goto copy;
        if (size && size <= *outSize)
        {
            memcpy(out, buffer, size);
            *outSize = size;
            allocator = GetAllocator();
            allocator->methods->Free(allocator, buffer);
            return true;
        }
    }
    allocator = GetAllocator();
    allocator->methods->Free(allocator, buffer);
copy:
    memcpy(out, in, inSize);
    *outSize = inSize;
    return false;
}
} // namespace src_u2

// --- Merged from ec2_number_table_updates.cpp ---
namespace src_u3 {
// Source Engine engine: CNetworkU64Table::WriteNumberTableUpdates implementation.

namespace
{
struct BitWriter
{
    unsigned* data;
    int bytes;
    int bits;
    int position;
    bool overflow;

    FORCEINLINE void WriteBit(bool bit)
    {
        if (position + 1 > bits)
            overflow = true;
        if (overflow)
            return;
        auto* target = reinterpret_cast<byte*>(data) + (position >> 3);
        unsigned mask = 1u << (position & 7);
        if (bit)
            *target |= mask;
        else
            *target &= ~mask;
        ++position;
    }
};

struct Entry
{
    u64 value;
    int tick;
};

struct NumberTable
{
    byte reserved0[0x10];
    const char* name;
    byte reserved1[12];
    int indexBits;
    int count;
    int capacity;
    const Entry* entries;
};

struct TraceChannel
{
    byte reserved[0x48750];
    int trace;
};

extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
extern "C" void WriteCheckedBits_1401F9620(BitWriter*, unsigned, int);
extern "C" void NetChannel_Trace_140306D70(TraceChannel*, int, const char*, ...);

static FORCEINLINE void WriteIndex(BitWriter* writer, unsigned value, int bits)
{
    if (writer->position + bits > writer->bits)
    {
        writer->position = writer->bits;
        writer->overflow = true;
        return;
    }

    unsigned word = writer->position >> 5;
    unsigned offset = writer->position & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        unsigned& next = writer->data[word + 1];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->position += bits;
}
}

// @decomp va=0x14025b580 symbol=WriteNumberTableUpdates_14025B580 status=cleaned name=CNetworkU64Table::WriteNumberTableUpdates subsys=engine_core
extern "C" DECOMP_NOINLINE int WriteNumberTableUpdates_14025B580(
    NumberTable* table, TraceChannel* channel, BitWriter* writer, int tick)
{
    int updated = 0;
    int previous = -1;
    int index = 0;
    ptrdiff_t remaining = table->count;
    if (remaining > 0)
    {
        do
        {
            const Entry& entry = table->entries[index];
            if (entry.tick > tick)
            {
                const u64 value = entry.value;
                unsigned words[2];
                memcpy(words, &value, sizeof(words));
                const int start = writer->position;
                if (index == previous + 1)
                    writer->WriteBit(true);
                else
                {
                    writer->WriteBit(false);
                    WriteIndex(writer, index, table->indexBits);
                }
                WriteCheckedBits_1401F9620(writer, static_cast<unsigned>(value), 32);
                WriteCheckedBits_1401F9620(writer, words[1], 32);
                ++updated;
                previous = index;
                if (channel && channel->trace)
                    NetChannel_Trace_140306D70(channel, writer->position - start, " [%s] %d:%llu ", table->name, index, value);
            }
            ++index;
        } while (--remaining != 0);
    }
    return updated;
}
} // namespace src_u3

// --- Merged from ec2_paint_frame_large.cpp ---
namespace src_u4 {
// Source Engine engine: PaintFrame implementation.

namespace
{
struct Context
{
    struct Methods
    {
        void* addRef;
        void (*Release)(Context*);
        void* reserved1[6];
        void (*SetTarget)(Context*, void*);
        void* reserved2[17];
        void (*ClearBuffers)(Context*, bool, bool, bool);
        void* reserved3[44];
        void (*SetMode)(Context*, int);
        void* reserved4[37];
        void (*ClearColor)(Context*, float, float, float, float);
        void* reserved5[33];
        void (*Begin)(Context*);
        void (*End)(Context*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[126];
        Context* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* reserved[85];
        void (*BeginFrame)(Game*);
        void (*EndFrame)(Game*);
    }* methods;
};
struct Interface
{
    struct Methods
    {
        void* reserved[25];
        void (*Paint)(Interface*, int);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" Game* g_Game_14B37C3C0;
extern "C" Interface g_Overlay_141741310;
extern "C" void Prepare_14024AE00();
extern "C" void BeginPaint_14027AC00();
extern "C" void EndPaint_14027AE80();
}

// @decomp va=0x140285b60 symbol=PaintFrame_140285B60 status=cleaned name=PaintFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void PaintFrame_140285B60()
{
    Prepare_14024AE00();
    Context* ctx = g_Materials_14D40B378->methods->GetRenderContext(g_Materials_14D40B378);
    ctx = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->SetMode(ctx, 0);
    ctx->methods->Begin(ctx);
    ctx->methods->SetTarget(ctx, nullptr);
    ctx->methods->ClearColor(ctx, 0, 0, 0, 0);
    ctx->methods->ClearBuffers(ctx, true, true, false);
    if (g_Game_14B37C3C0)
        g_Game_14B37C3C0->methods->BeginFrame(g_Game_14B37C3C0);
    BeginPaint_14027AC00();
    g_Overlay_141741310.methods->Paint(&g_Overlay_141741310, 2);
    g_Overlay_141741310.methods->Paint(&g_Overlay_141741310, 1);
    EndPaint_14027AE80();
    if (g_Game_14B37C3C0)
        g_Game_14B37C3C0->methods->EndFrame(g_Game_14B37C3C0);
    ctx->methods->End(ctx);
    ctx->methods->Release(ctx);
}
} // namespace src_u4

// --- Merged from ec2_purge_model_tables_large.cpp ---
namespace src_u5 {
// Source Engine engine: PurgeModelTables implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots0[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

struct Storage
{
    void* data;
    size_t capacity;
    ptrdiff_t grow;
};
struct Tree
{
    void* compare;
    Storage nodes;
};
struct List
{
    Storage memory;
    size_t count;
};
struct Vector
{
    Storage memory;
    int count;
};
struct SymbolTable;
extern "C" List g_List_160686860;
extern "C" Tree g_Tree_160686828;
extern "C" Tree g_Tree_1606867F0;
extern "C" Tree g_Tree_160686760;
extern "C" SymbolTable g_Symbols_160686790;
extern "C" SymbolTable g_Symbols_160686700;
extern "C" SymbolTable g_Symbols_160686618;
extern "C" Vector g_Vector_1606865E8;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ClearTree_14026A680(Tree*);
extern "C" void ClearLookup_14026A4F0(Tree*);
extern "C" void ClearSymbols_1404800A0(SymbolTable*);

static FORCEINLINE void Purge(Storage& memory)
{
    if (memory.grow < 0)
        return;
    if (memory.data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, memory.data);
        memory.data = nullptr;
    }
    memory.capacity = 0;
}
}

// @decomp va=0x1402451a0 symbol=PurgeModelTables_1402451A0 status=cleaned name=PurgeModelTables subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeModelTables_1402451A0()
{
    g_List_160686860.count = 0;
    Purge(g_List_160686860.memory);
    ClearTree_14026A680(&g_Tree_160686828);
    Purge(g_Tree_160686828.nodes);
    ClearTree_14026A680(&g_Tree_1606867F0);
    Purge(g_Tree_1606867F0.nodes);
    ClearSymbols_1404800A0(&g_Symbols_160686790);
    ClearLookup_14026A4F0(&g_Tree_160686760);
    Purge(g_Tree_160686760.nodes);
    ClearSymbols_1404800A0(&g_Symbols_160686700);
    ClearSymbols_1404800A0(&g_Symbols_160686618);
    g_Vector_1606865E8.count = 0;
    Purge(g_Vector_1606865E8.memory);
    Purge(g_Vector_1606865E8.memory);
}
} // namespace src_u5

// --- Merged from ec2_render_instance_entity.cpp ---
namespace src_u6 {
// Source Engine engine: CModelRender::SetInstanceRenderable implementation.

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        const void* (*GetModel)(Renderable*);
    }* methods;
};
struct Instance
{
    Renderable* renderable;
    const void* model;
    void* lighting;
    unsigned previous, next;
};
struct ModelRender
{
    void* methods;
    Instance* entries;
    byte padding[0x18];
    unsigned firstFree;
};
}

// @decomp va=0x140244e60 symbol=SetInstanceRenderable_140244E60 status=cleaned name=CModelRender::SetInstanceRenderable subsys=engine_core
extern "C" DECOMP_NOINLINE bool SetInstanceRenderable_140244E60(ModelRender* render, unsigned index, Renderable* renderable)
{
    if (index == ~0u || !renderable)
        return false;
    Instance& entry = render->entries[index];
    if (entry.model != renderable->methods->GetModel(renderable))
        return false;
    entry.renderable = renderable;
    return true;
}
} // namespace src_u6

// --- Merged from ec2_render_settings.cpp ---
namespace src_u7 {
// Source Engine engine: CVRenderView::GetRenderSettings implementation.

namespace
{
extern "C" float g_RenderDistance_14B37D97C;
extern "C" int g_RenderSetting_14B383380;
extern "C" volatile float g_RenderScale_141718568[3];

}

// @decomp va=0x140285f70 symbol=GetRenderSettings_140285F70 status=cleaned name=CVRenderView::GetRenderSettings subsys=engine_core
extern "C" DECOMP_NOINLINE void GetRenderSettings_140285F70(void*, float* scale, float* distance, int* setting)
{
    const float renderDistance = g_RenderDistance_14B37D97C;
    const int renderSetting = g_RenderSetting_14B383380;
    *distance = renderDistance;
    *setting = renderSetting;
    _ReadWriteBarrier();
    scale[0] = g_RenderScale_141718568[0];
    scale[1] = g_RenderScale_141718568[1];
    scale[2] = g_RenderScale_141718568[2];
}
} // namespace src_u7

// --- Merged from ec2_search_match_median.cpp ---
namespace src_u8 {
// Source Engine engine: OrderSearchMatchMedian implementation.

namespace
{
struct Search
{
    const char* needle;
    const char* entries;
};
}

extern "C" bool CompareSearchMatches_14026D140(const Search**, const size_t*, const size_t*);

// @decomp va=0x14026fc90 symbol=OrderSearchMatchMedian_14026FC90 status=cleaned name=OrderSearchMatchMedian subsys=engine_core
extern "C" DECOMP_NOINLINE void OrderSearchMatchMedian_14026FC90(size_t* first, size_t* middle, size_t* last, const Search* search)
{
    if (CompareSearchMatches_14026D140(&search, middle, first))
        std::swap(*middle, *first);
    if (CompareSearchMatches_14026D140(&search, last, middle))
    {
        const size_t oldMiddle = *middle;
        const size_t newMiddle = *last;
        *last = oldMiddle;
        *middle = newMiddle;
        if (CompareSearchMatches_14026D140(&search, middle, first))
        {
            *middle = *first;
            *first = newMiddle;
        }
    }
}
} // namespace src_u8

// --- Merged from ec2_set_material_gamma.cpp ---
namespace src_u9 {
// Source Engine engine: SetMaterialGamma implementation.

namespace
{
struct Command
{
    int reserved, count;
    byte storage[0x408];
    const char* args[64];
};
struct MaterialConfig
{
    byte reserved0[0x1c];
    float gamma;
    byte reserved1[0x1c];
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[48];
        const MaterialConfig* (*GetConfig)(MaterialSystem*);
        void (*ApplyConfig)(MaterialSystem*, const MaterialConfig*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" const float g_MaxGamma_1415BBEB4;

}

// @decomp va=0x14024a290 symbol=SetMaterialGamma_14024A290 status=cleaned name=SetMaterialGamma subsys=engine_core
extern "C" DECOMP_NOINLINE void SetMaterialGamma_14024A290(const Command* command)
{
    if (command->count < 2)
        return;
    float gamma = static_cast<float>(atof(command->args[1]));
    if (gamma >= 0.1f && g_MaxGamma_1415BBEB4 >= gamma)
    {
        MaterialConfig config = *g_Materials_14D40B378->methods->GetConfig(g_Materials_14D40B378);
        config.gamma = gamma;
        g_Materials_14D40B378->methods->ApplyConfig(g_Materials_14D40B378, &config);
    }
}
} // namespace src_u9

// --- Merged from ec2_sprite_info_large.cpp ---
namespace src_u10 {
// Source Engine engine: GetSpriteInfo implementation.

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved0[5];
        int (*GetWidth)(Material*);
        int (*GetHeight)(Material*);
        int (*GetFrameCount)(Material*);
        void* reserved1[4];
        void (*AddRef)(Material*);
        void* reserved2[73];
        void (*FinishLoading)(Material*);
    }* methods;
};
struct Video
{
    struct Methods
    {
        void* reserved0[8];
        u16 (*CreateBik)(Video*, const char*, const char*, const char*, int);
        void (*DestroyBik)(Video*, u16);
        void* reserved1[3];
        u16 (*CreateAvi)(Video*, const char*, const char*, const char*);
        void (*DestroyAvi)(Video*, u16);
        void* reserved2;
        Material* (*GetAviMaterial)(Video*, u16);
        void* reserved3;
        void (*GetAviSize)(Video*, u16, int*, int*);
        void* reserved4;
        int (*GetAviFrameCount)(Video*, u16);
        void* reserved5[15];
        Material* (*GetBikMaterial)(Video*, u16);
        void* reserved6;
        void (*GetBikSize)(Video*, u16, int*, int*);
        void* reserved7[13];
        int (*GetBikFrameCount)(Video*, u16);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[103];
        Material* (*Find)(MaterialSystem*, const char*, u8, int, bool, void*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* reserved[11];
        void (*Flush)(VGui*, int, int);
    }* methods;
};
extern "C" Video* g_Avi_14C119A60;
extern "C" Video* g_Bik_14C119A68;
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" VGui g_EngineVGui_141741310;
}

// @decomp va=0x140256040 symbol=GetSpriteInfo_140256040 status=cleaned name=GetSpriteInfo subsys=engine_core
extern "C" DECOMP_NOINLINE void GetSpriteInfo_140256040(const char* name, bool avi, bool bik, int* width, int* height, int* frames, Material** output)
{
    Material* material = nullptr;
    u16 aviHandle = 0xffff;
    u16 bikHandle = 0xffff;
    *frames = 1;
    *height = 1;
    *width = 1;
    if (avi)
    {
        aviHandle = g_Avi_14C119A60->methods->CreateAvi(g_Avi_14C119A60, name, name, "GAME");
        g_Avi_14C119A60->methods->GetAviSize(g_Avi_14C119A60, aviHandle, width, height);
        *frames = g_Avi_14C119A60->methods->GetAviFrameCount(g_Avi_14C119A60, aviHandle);
        if (aviHandle != 0xffff)
            material = g_Avi_14C119A60->methods->GetAviMaterial(g_Avi_14C119A60, aviHandle);
    }
    else if (bik)
    {
        bikHandle = g_Bik_14C119A68->methods->CreateBik(g_Bik_14C119A68, name, name, "GAME", 0);
        if (bikHandle != 0xffff)
        {
            g_Bik_14C119A68->methods->GetBikSize(g_Bik_14C119A68, bikHandle, width, height);
            int frameCount = g_Bik_14C119A68->methods->GetBikFrameCount(g_Bik_14C119A68, bikHandle);
            Video* video = g_Bik_14C119A68;
            *frames = frameCount;
            material = video->methods->GetBikMaterial(video, bikHandle);
        }
    }
    else
    {
        g_EngineVGui_141741310.methods->Flush(&g_EngineVGui_141741310, -1, 0);
        material = g_Materials_14D40B378->methods->Find(g_Materials_14D40B378, name, 0, 10, true, nullptr);
        Material* found = material;
        material = reinterpret_cast<Material*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(material))));
        if (found)
            found->methods->AddRef(material);
        material = reinterpret_cast<Material*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(material))));
        if (material)
        {
            *width = material->methods->GetWidth(material);
            *height = material->methods->GetHeight(material);
            *frames = material->methods->GetFrameCount(material);
            *output = material;
        }
    }
    material->methods->FinishLoading(material);
    if (aviHandle != 0xffff)
        g_Avi_14C119A60->methods->DestroyAvi(g_Avi_14C119A60, aviHandle);
    if (bikHandle != 0xffff)
        g_Bik_14C119A68->methods->DestroyBik(g_Bik_14C119A68, bikHandle);
}
} // namespace src_u10

// --- Merged from ec2_string_table_queries.cpp ---
namespace src_u11 {
// Source Engine engine: CNetworkStringTable::FindStringTableIndex and CNetworkStringTable::VisitStringTableIndices helpers.

namespace
{
struct StringDictionary
{
    struct Methods
    {
        void* reserved0;
        int (*Count)(StringDictionary*);
        void* reserved1[2];
        bool (*IsValidIndex)(StringDictionary*, int);
        void* reserved2;
        int (*Find)(StringDictionary*, const char*);
        void* reserved3[2];
        void* (*GetData)(StringDictionary*, int);
    }* methods;
};
struct StringTable
{
    struct Methods
    {
        void (*Destroy)(StringTable*, unsigned);
    }* methods;
    byte reserved0[0x18];
    int tick;
    byte reserved1[0x24];
    StringDictionary* names;
    StringDictionary* localNames;
};
}

// @decomp va=0x14025df30 symbol=FindStringTableIndex_14025DF30 status=cleaned name=CNetworkStringTable::FindStringTableIndex subsys=engine_core
extern "C" DECOMP_NOINLINE int FindStringTableIndex_14025DF30(StringTable* table, const char* value)
{
    int index = table->names->methods->Find(table->names, value);
    if (table->names->methods->IsValidIndex(table->names, index))
        return index;
    if (table->localNames)
    {
        index = table->localNames->methods->Find(table->localNames, value);
        if (table->localNames->methods->IsValidIndex(table->localNames, index))
            return -index;
    }
    return 0xffff;
}

// @decomp va=0x14025dfd0 symbol=VisitStringTableIndices_14025DFD0 status=cleaned name=CNetworkStringTable::VisitStringTableIndices subsys=engine_core
extern "C" DECOMP_NOINLINE void VisitStringTableIndices_14025DFD0(StringTable* table)
{
    for (int index = 0; index < table->names->methods->Count(table->names); ++index)
    {
    }
    if (table->localNames)
    {
        for (int index = 0; index < table->localNames->methods->Count(table->localNames); ++index)
        {
        }
    }
}
} // namespace src_u11

// --- Merged from ec2_u64_table_init_large.cpp ---
namespace src_u12 {
// Source Engine engine: InitU64Table implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots0[1];
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

struct Table
{
    void* methods;
    int id;
    char* name;
    int capacity, count, reserved, bits, tick;
    void* entries;
    unsigned used, size;
    u64* keys;
    unsigned* buckets;
    unsigned first, last, prev, next;
    unsigned mask;
    u64* keyStorage;
    unsigned* indexStorage;
};
extern "C" char g_Methods_14132B660[];
extern "C" char* Duplicate_1401B3310(const char*);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}

static FORCEINLINE unsigned LeadingZeros(unsigned value)
{
    unsigned long index;
    return _BitScanReverse(&index, value) ? 31 - index : 32;
}
}

// @decomp va=0x14025b090 symbol=InitU64Table_14025B090 status=cleaned name=InitU64Table subsys=engine_core
extern "C" DECOMP_NOINLINE Table* InitU64Table_14025B090(Table* table, bool indexed, int id, const char* name, int capacity)
{
    table->methods = g_Methods_14132B660;
    table->capacity = capacity;
    table->id = id;
    int bits = 0;
    for (unsigned value = capacity - 1; value >>= 1;)
        ++bits;
    table->bits = bits + 1;
    table->tick = 0;
    table->name = Duplicate_1401B3310(name);
    unsigned bytes = capacity * 16u;
    table->entries = Allocate(bytes);
    memset(table->entries, 0, bytes);
    if (indexed)
    {
        table->keyStorage = static_cast<u64*>(Allocate(capacity * sizeof(u64)));
        memset(table->keyStorage, 0, capacity * sizeof(u64));
        unsigned target = capacity + 1 + (unsigned(capacity - 1) >> 2);
        unsigned leading = LeadingZeros(target);
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        size_t size = size_t(0x80000000u) >> (leading - 1);
        table->indexStorage = static_cast<unsigned*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size * sizeof(unsigned)));
        table->used = 0;
        table->size = capacity;
        table->keys = table->keyStorage;
        table->buckets = table->indexStorage;
        unsigned count = 0x80000000u >> (LeadingZeros(target) - 1);
        table->mask = count - 1;
        memset(table->buckets, -1, count * sizeof(unsigned));
        table->first = table->last = 0;
        table->prev = table->next = 0;
    }
    else
    {
        table->keyStorage = nullptr;
        table->indexStorage = nullptr;
        table->used = 0;
    }
    table->count = 0;
    return table;
}
} // namespace src_u12

// --- Merged from ec2_unload_brush_model.cpp ---
namespace src_u13 {
// Source Engine engine: UnloadBrushModel implementation.

namespace
{
struct Model
{
    byte reserved[0x108];
    unsigned flags;
};
struct Sprite
{
    struct Methods
    {
        void* reserved[13];
        void (*Unload)(Sprite*);
    }* methods;
};
struct BrushResource
{
    Sprite* sprite;
    byte reserved[24];
};
struct ModelLoader
{
    byte reserved[0x1b8];
    BrushResource* resources;
    unsigned count;
};
}

// @decomp va=0x140255fc0 symbol=UnloadBrushModel_140255FC0 status=cleaned name=UnloadBrushModel subsys=engine_core
extern "C" DECOMP_NOINLINE void UnloadBrushModel_140255FC0(ModelLoader* loader, Model* model)
{
    if (model->flags & 4)
    {
        for (unsigned i = 0; i < loader->count; ++i)
        {
            auto* sprite = loader->resources[i].sprite;
            if (sprite)
                sprite->methods->Unload(sprite);
        }
        model->flags &= ~4u;
    }
}
} // namespace src_u13

// --- Merged from ec2_unload_model_data.cpp ---
namespace src_u14 {
// Source Engine engine: CModelLoader::UnloadModelData implementation.

namespace
{
struct Sprite
{
    struct Methods
    {
        void* reserved[13];
        void (*Unload)(Sprite*);
    }* methods;
};
struct Model
{
    byte reserved[4];
    char name[0x104];
    unsigned flags;
    int checkedFrame;
    int type;
    byte data[0x2c];
    union
    {
        u16 handle;
        Sprite* sprite;
    };
};
struct ModelEntry
{
    byte reserved[0x10];
    Model* model;
};
struct ModelLoader
{
    byte reserved[0x10];
    ModelEntry* entries;
    byte padding[0x12];
    u16 count;
};
struct ModelCache
{
    struct Methods
    {
        void* reserved[41];
        void (*UnloadStudioModel)(ModelCache*, u16);
    }* methods;
};
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" void UnloadBrushModel_140255FC0(ModelLoader*, Model*);
}

// @decomp va=0x140254380 symbol=UnloadModelData_140254380 status=cleaned name=CModelLoader::UnloadModelData subsys=engine_core
extern "C" DECOMP_NOINLINE void UnloadModelData_140254380(ModelLoader* loader)
{
    u16 count = loader->count;
    size_t index = 0;
    if (u16(index) < count)
    {
        size_t remaining = count;
        do
        {
            Model* model = loader->entries[index].model;
            switch (model->type)
            {
            case 1:
                UnloadBrushModel_140255FC0(loader, model);
                break;
            case 2:
                if (model->flags & 4)
                {
                    if (model->sprite)
                    {
                        model->sprite->methods->Unload(model->sprite);
                        model->sprite = nullptr;
                    }
                    model->flags &= ~4u;
                }
                break;
            case 3:
                g_ModelCache_14D40B328->methods->UnloadStudioModel(g_ModelCache_14D40B328, model->handle);
                break;
            }
            ++index;
        } while (--remaining != 0);
    }
}
} // namespace src_u14

// --- Merged from ec2_unload_model_large.cpp ---
namespace src_u15 {
// Source Engine engine: CModelLoader__UnloadModel implementation.

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(Material*);
    }* methods;
};
struct BrushResource
{
    struct Methods
    {
        void* reserved[15];
        void (*Release)(BrushResource*, int);
    }* methods;
};
struct BrushData
{
    byte reserved[0x178];
    BrushResource* resource;
};
struct Model
{
    byte reserved0[4];
    char name[0x104];
    unsigned flags;
    int checkedFrame, type;
    byte reserved1[0x24];
    void* keyValues;
    union
    {
        Material* sprite;
        BrushData* brush;
        u16 handle;
    };
    int spriteFrames;
    byte reserved2[12];
    void* spriteData;
};
struct ModelLoader
{
    byte reserved0[0x68];
    void* models;
    size_t capacity;
    ptrdiff_t grow;
    int modelCount;
    void* lastModel;
    byte reserved1[0x70];
    byte brushResources[0x188];
};
struct ModelCache
{
    struct Methods
    {
        void* reserved[11];
        void (*Release)(ModelCache*, u16);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* reserved[46];
        void (*ReleaseSprite)(Game*, void*);
    }* methods;
};
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[124];
        void (*ReleaseBrushData)(MaterialSystem*);
    }* methods;
};
struct ModelRenderer
{
    struct Methods
    {
        void* reserved[31];
        void (*ClearInstances)(ModelRenderer*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved[13];
        void (*Invalidate)(FileSystem*, const char*, const char*);
    }* methods;
};
struct KeySystem
{
    struct Methods
    {
        void* reserved[2];
        void (*Free)(KeySystem*, void*);
    }* methods;
};
extern "C" ModelCache* g_ModelCache_14D40B328;
extern "C" Game* g_Game_14B37C3C0;
static Allocator* g_Allocator_14D40B538;
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" ModelRenderer* g_ModelRenderer_14D40B330;
extern "C" void* g_MapMaterialData_14B37DA68;
extern "C" byte g_MapLoadState_14B37D980[0xe8];
extern "C" FileSystem* g_FileSystem_14171A598;
extern "C" KeySystem g_Keys_141F105C0;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void ClearBrushResources_14027B910(void*);
extern "C" void UnloadBrushModel_140255FC0(ModelLoader*, Model*);
extern "C" void ClearMapMaterialData_14024B750();
extern "C" void FreeMapMaterialData_14024BB50();
extern "C" void DestroyKeyValues_140473210(void*);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140256480 symbol=UnloadModel_140256480 status=cleaned name=CModelLoader__UnloadModel subsys=engine_core
extern "C" DECOMP_NOINLINE void UnloadModel_140256480(ModelLoader* loader, Model* model)
{
    switch (model->type)
    {
    case 1:
    {
        model->flags &= ~1u;
        model->brush->resource->methods->Release(model->brush->resource, -1);
        MaterialSystem* materials = g_Materials_14D40B378;
        model->brush->resource = nullptr;
        materials->methods->ReleaseBrushData(materials);
        {
            void* storage = loader->brushResources;
            if (storage)
                ClearBrushResources_14027B910(storage);
        }
        g_ModelRenderer_14D40B330->methods->ClearInstances(g_ModelRenderer_14D40B330);
        UnloadBrushModel_140255FC0(loader, model);
        if (g_MapMaterialData_14B37DA68)
        {
            ClearMapMaterialData_14024B750();
            FreeMapMaterialData_14024BB50();
            g_MapMaterialData_14B37DA68 = nullptr;
        }
        loader->lastModel = nullptr;
        loader->modelCount = 0;
        if (loader->grow >= 0)
        {
            if (loader->models)
            {
                Allocator* allocator = GetAllocator();
                allocator->methods->Free(allocator, loader->models);
                loader->models = nullptr;
            }
            loader->capacity = 0;
        }
        memset(loader->brushResources, 0, sizeof(loader->brushResources));
        memset(g_MapLoadState_14B37D980, 0, sizeof(g_MapLoadState_14B37D980));
        {
            char path[260];
            if (model->name != path)
            {
                CopyText_1411BD6D0(path, model->name, sizeof(path));
                path[sizeof(path) - 1] = 0;
            }
            g_FileSystem_14171A598->methods->Invalidate(g_FileSystem_14171A598, path, "GAME");
        }
        break;
    }
    case 2:
        model->flags &= ~1u;
        if (model->flags & 4)
        {
            if (model->sprite)
            {
                model->sprite->methods->Release(model->sprite);
                model->sprite = nullptr;
            }
            model->flags &= ~4u;
        }
        if (g_Game_14B37C3C0 && model->spriteData)
            g_Game_14B37C3C0->methods->ReleaseSprite(g_Game_14B37C3C0, model->spriteData);
        {
            void* data = model->spriteData;
            Allocator* allocator = GetAllocator();
            allocator->methods->Free(allocator, data);
        }
        model->spriteData = nullptr;
        model->spriteFrames = 0;
        break;
    case 3:
        model->flags &= ~1u;
        g_ModelCache_14D40B328->methods->Release(g_ModelCache_14D40B328, model->handle);
        model->type = 4;
        model->handle = 0xffff;
        break;
    }

    if (void* keyValues = model->keyValues)
    {
        DestroyKeyValues_140473210(keyValues);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, keyValues);
        model->keyValues = nullptr;
    }
    model->checkedFrame = 0;
}
} // namespace src_u15

// --- Merged from ec2_valid_map_large.cpp ---
namespace src_u16 {
// Source Engine engine: CModelLoader__Map_IsValid implementation.

namespace
{
struct MapHeader
{
    unsigned signature, version;
    byte lumps[0x808];
};
struct FileReader
{
    struct Methods
    {
        int (*Read)(FileReader*, void*, int, void*);
        void* reserved[2];
        void (*Close)(FileReader*, void*);
    }* methods;
};
struct FileSystem
{
    struct Methods
    {
        void* reserved0[59];
        void* (*Open)(FileSystem*, const char*, const char*, unsigned, const char*, void*);
        void* reserved1[39];
        bool (*FindMap)(FileSystem*, const char*);
    }* methods;
    FileReader files;
};
struct CommandLine
{
    struct Methods
    {
        void* reserved[4];
        const char* (*CheckParm)(CommandLine*, const char*, const char**);
    }* methods;
};
extern "C" FileSystem* g_FileSystem_14171A598;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" char g_ValidMapName_16992CF08[32];
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void AppendCommand_14020D370(int, const char*, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x1402562f0 symbol=MapIsValid_1402562F0 status=cleaned name=CModelLoader__Map_IsValid subsys=engine_core
extern "C" DECOMP_NOINLINE bool MapIsValid_1402562F0(void*, const char* map)
{
    if (!map || !*map)
        return false;
    char path[260];
    Format_14047CBE0(path, sizeof(path), "maps/%s.bsp", map);
    if (g_FileSystem_14171A598->methods->FindMap(g_FileSystem_14171A598, map))
        return true;
    void* file = g_FileSystem_14171A598->methods->Open(g_FileSystem_14171A598, path, "rb", 0, "GAME", nullptr);
    if (file)
    {
        MapHeader header;
        memset(&header, 0, sizeof(header));
        g_FileSystem_14171A598->files.methods->Read(&g_FileSystem_14171A598->files, &header, sizeof(header), file);
        g_FileSystem_14171A598->files.methods->Close(&g_FileSystem_14171A598->files, file);
        if (header.signature == 0x50534272 && header.version - 44u <= 3)
        {
            CopyText_1411BD6D0(g_ValidMapName_16992CF08, map, sizeof(g_ValidMapName_16992CF08));
            g_ValidMapName_16992CF08[31] = 0;
            return true;
        }
    }
    CommandLine* args = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    if (args->methods->CheckParm(args, "-dumpvidmemstats", nullptr))
        AppendCommand_14020D370(0, "quit\n", 0);
    return false;
}
} // namespace src_u16

// --- Merged from ec2_vgui_dispatch_input_large.cpp ---
namespace src_u17 {
// Source Engine engine: CEngineVGui::DispatchVGuiInput implementation.

namespace
{
struct InputEvent
{
    unsigned type;
    int time;
    int code;
};
struct ClientState
{
    byte reserved[0x3d1];
    bool inputDisabled;
};
struct Game
{
    struct Methods
    {
        void* reserved[163];
        const ClientState* (*GetInputState)(Game*);
    }* methods;
};
struct VGuiInput
{
    struct Methods
    {
        void* reserved[206];
        bool (*Dispatch)(VGuiInput*, const InputEvent*);
    }* methods;
};
struct InputSystem
{
    struct Methods
    {
        void* reserved[18];
        bool (*IsDown)(InputSystem*, int);
    }* methods;
};
struct CommandClient
{
    struct Methods
    {
        void* reserved[23];
        void (*RunCommand)(CommandClient*, const char*);
    }* methods;
};
extern "C" const int g_AlwaysForwardKeys_1412FF7E0[9];
extern "C" const char* const g_AllowedBindings_1412FE558[1];
extern "C" Game* g_Game_14B37C3C0;
extern "C" VGuiInput* g_VGuiInput_14D40B360;
extern "C" InputSystem* g_InputSystem_14D40B3B8;
extern "C" CommandClient* g_CommandClient_14D415040;
extern "C" bool IsInputActive_1406F4CE0();
extern "C" const char* GetKeyBinding_140241F00(int, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x140283680 symbol=DispatchVGuiInput_140283680 status=cleaned name=CEngineVGui::DispatchVGuiInput subsys=engine_core
extern "C" DECOMP_NOINLINE bool DispatchVGuiInput_140283680(void*, const InputEvent* event)
{
    const int code = event->code;
    unsigned index = 0;
    for (; index < 9; ++index)
    {
        if (code == g_AlwaysForwardKeys_1412FF7E0[index])
            goto dispatch;
    }
    if (g_Game_14B37C3C0)
    {
        const ClientState* state = g_Game_14B37C3C0->methods->GetInputState(g_Game_14B37C3C0);
        if (state && state->inputDisabled && !IsInputActive_1406F4CE0())
            return false;
    }
dispatch:
    if (!g_VGuiInput_14D40B360 || !g_VGuiInput_14D40B360->methods->Dispatch(g_VGuiInput_14D40B360, event))
        return false;
    if (code == 0x39)
    {
        if (!g_InputSystem_14D40B3B8)
            return false;
        if (g_InputSystem_14D40B3B8->methods->IsDown(g_InputSystem_14D40B3B8, code + 0x18))
            goto handled;
        if (g_InputSystem_14D40B3B8->methods->IsDown(g_InputSystem_14D40B3B8, code + 0x19))
            goto handled;
        if (!g_InputSystem_14D40B3B8)
            return false;
        if (g_InputSystem_14D40B3B8->methods->IsDown(g_InputSystem_14D40B3B8, code + 0x1a))
            goto handled;
        if (g_InputSystem_14D40B3B8->methods->IsDown(g_InputSystem_14D40B3B8, code + 0x1b))
            goto handled;
        return false;
    }
    if (!IsInputActive_1406F4CE0() && event->type <= 1)
    {
        const char* command = GetKeyBinding_140241F00(code, 0);
        for (unsigned i = 0; i < 1; ++i)
        {
            const char* allow = g_AllowedBindings_1412FE558[i];
            if (strcmp(command, allow) != 0)
                continue;

            char binding[64];
            CopyText_1411BD6D0(binding, command, sizeof(binding));
            binding[sizeof(binding) - 1] = 0;
            if (event->type != 0)
            {
                if (binding[0] != '+' || event->type != 1)
                    break;
                binding[0] = '-';
            }
            g_CommandClient_14D415040->methods->RunCommand(g_CommandClient_14D415040, binding);
            break;
        }
    }
handled:
    return true;
}
} // namespace src_u17

// --- Merged from ec2_vgui_run_frame_large.cpp ---
namespace src_u18 {
// Source Engine engine: CEngineVGui::EngineVGui_RunFrame implementation.

namespace
{
struct Context
{
    struct Methods
    {
        void* slots0[1];
        void (*Release)(Context*);
        void* slots2[60];
        void (*Viewport)(Context*, int, int, int, int);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots0[57];
        void (*GetScreenSize)(MaterialSystem*, int*, int*);
        void* slots58[68];
        Context* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};
struct FrameSystem
{
    struct Methods
    {
        void* slots0[6];
        void (*RunFrame)(FrameSystem*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots0[69];
        void (*SetCursor)(Surface*, int);
        void* slots70[49];
        void (*RunFrame)(Surface*);
        void* slots120[11];
        bool (*IsCursorVisible)(Surface*);
    }* methods;
};
struct Input
{
    struct Methods
    {
        void* slots0[11];
        void (*RunFrame)(Input*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* slots0[65];
        void (*Update)(Panel*);
    }* methods;
};
struct Focus
{
    struct Methods
    {
        void* slots0[4];
        void* (*GetFocus)(Focus*);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* slots0[17];
        void (*SetCursor)(Game*, bool);
        void (*ReleaseCursor)(Game*, bool);
        void* slots19[76];
        void (*Activate)(Game*);
        void (*Deactivate)(Game*);
        bool (*IsActive)(Game*);
    }* methods;
};
struct Interface
{
    struct Methods
    {
        void* slots0[4];
        bool (*IsVisible)(Interface*);
        void* slots5[48];
        bool (*IsLoading)(Interface*);
        void* slots54[2];
        bool (*IsPaused)(Interface*);
    }* methods;
};
struct WindowSystem
{
    struct Methods
    {
        void* slots0[9];
        void (*Update)(WindowSystem*, void**);
    }* methods;
};

struct EngineVGui
{
    byte reserved[0x88];
    Panel* panel;
};
struct Timer
{
    byte reserved[0x27c];
    float time;
    byte data[0x88];
    int state;
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
extern "C" double Time_140466C00();
extern "C" Timer* GetTimer_1404847A0();
extern "C" bool Enabled_1404875A0(Timer*);
extern "C" void SetActive_140486BD0(Timer*, bool);
extern "C" void SetVisible_140487110(Timer*, bool);
extern "C" void Tick_140484EE0(Timer*);
extern "C" void UpdatePanels_1402855E0(EngineVGui*);
extern "C" void UpdateFocus_1402889D0();
extern "C" void UpdateCursor_1402CD890();
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" FrameSystem* g_Frames_14B383138;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Input* g_Input_14D40B3C0;
extern "C" Focus* g_Focus_14D40B3B8;
extern "C" void* g_FocusPanel_14B3833B8;
extern "C" Game* g_Game_14B37C3C0;
extern "C" ConVar* g_Show_141743908;
extern "C" bool g_InGame_141741E88;
extern "C" Interface g_UI_141741310;
extern "C" WindowSystem* g_Windows_14D40B350;
extern "C" void* g_Window_14D4108C0;
}

// @decomp va=0x140283950 symbol=EngineVGui_RunFrame_140283950 status=cleaned name=CEngineVGui::EngineVGui_RunFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineVGui_RunFrame_140283950(EngineVGui* self)
{
    float time = float(Time_140466C00());
    Timer* timer = GetTimer_1404847A0();
    timer->time = time;
    if (Enabled_1404875A0(timer) && timer->state)
    {
        SetActive_140486BD0(timer, true);
        SetVisible_140487110(timer, true);
        Tick_140484EE0(timer);
    }
    SetActive_140486BD0(timer, false);
    SetVisible_140487110(timer, false);

    int width, height;
    g_Materials_14D40B378->methods->GetScreenSize(g_Materials_14D40B378, &width, &height);
    Context* ctx = g_Materials_14D40B378->methods->GetRenderContext(g_Materials_14D40B378);
    ctx = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->Viewport(ctx, 0, 0, width, height);
    ctx->methods->Release(ctx);
    g_Frames_14B383138->methods->RunFrame(g_Frames_14B383138);
    g_Surface_14D40B3B0->methods->RunFrame(g_Surface_14D40B3B0);
    g_Input_14D40B3C0->methods->RunFrame(g_Input_14D40B3C0);
    UpdatePanels_1402855E0(self);
    if (g_Show_141743908->value)
    {
            self->panel->methods->Update(self->panel);
        g_FocusPanel_14B3833B8 = g_Focus_14D40B3B8->methods->GetFocus(g_Focus_14D40B3B8);
    }
    UpdateFocus_1402889D0();
    UpdateCursor_1402CD890();

    if (!g_Game_14B37C3C0)
        return;
    bool inGame = g_InGame_141741E88;
    if (!inGame)
    {
        g_Game_14B37C3C0->methods->Deactivate(g_Game_14B37C3C0);
        g_Game_14B37C3C0->methods->ReleaseCursor(g_Game_14B37C3C0, false);
    }
    else if (g_UI_141741310.methods->IsVisible(&g_UI_141741310) ||
        g_UI_141741310.methods->IsPaused(&g_UI_141741310) ||
        g_UI_141741310.methods->IsLoading(&g_UI_141741310))
        g_Game_14B37C3C0->methods->Deactivate(g_Game_14B37C3C0);
    else if (g_Surface_14D40B3B0->methods->IsCursorVisible(g_Surface_14D40B3B0) &&
        !g_Game_14B37C3C0->methods->IsActive(g_Game_14B37C3C0))
    {
        g_Game_14B37C3C0->methods->Deactivate(g_Game_14B37C3C0);
        g_Game_14B37C3C0->methods->SetCursor(g_Game_14B37C3C0, inGame);
        if (g_Window_14D4108C0)
        {
            g_Windows_14D40B350->methods->Update(g_Windows_14D40B350, &g_Window_14D4108C0);
            g_Surface_14D40B3B0->methods->SetCursor(g_Surface_14D40B3B0, 0);
        }
    }
    else
    {
        g_Game_14B37C3C0->methods->Activate(g_Game_14B37C3C0);
        g_Game_14B37C3C0->methods->ReleaseCursor(g_Game_14B37C3C0, inGame);
    }
}
} // namespace src_u18

// --- Merged from ec3_connect_interfaces_large.cpp ---
namespace src_u19 {
// Source Engine engine: CEngineAPI__Connect implementation.

namespace
{
struct Interface
{
    void** vtable;

    template<int Slot, class R, class... A>
    FORCEINLINE R Call(A... args)
    {
        return reinterpret_cast<R (*)(Interface*, A...)>(vtable[Slot])(this, args...);
    }
};

extern "C"
{
    extern void* g_Factory_14B383530;
    extern void* g_Log_14D40B300;
    extern byte g_DefaultLog_141F0EC60[8];
    extern int g_Connections_14D40B2D4;
    extern void* g_FileSystem_14D40B390;
    extern void* g_FullFileSystem_14171A598;
    extern Interface* g_Materials_14D40B378;
    extern u64 g_Config_14C1DF2F0;
    extern Interface g_CommandLine_141F07600;
    extern bool g_CommandLineReady_167208B0D;
    extern byte g_Callback_141731228[8];
    extern void* g_Hardware_14D40B340;
    extern void* g_DebugTextures_14D40B2E8;
    extern void* g_Interface_14D40B330;
    extern void* g_Interface_14D40B368;
    extern void* g_Interface_14D40B328;
    extern void* g_Interface_14D40B360;
    extern void* g_Interface_14D40B380;
    extern void* g_Engine_14C119B88;
    extern void* g_Client_14C119A60;
    extern void* g_Server_14C119A68;
    extern byte g_EngineImpl_141F0E6D0[8];
    extern byte g_ClientImpl_141746EE0[8];
    extern byte g_ServerImpl_160735450[8];
    extern Interface* g_Registry_14D40B320;
    extern byte g_Listener_14C119A70[8];
    void Sys_Error(const char*, ...);
    void Init_1402F4010();
}

FORCEINLINE void ConnectInterfaces()
{
    void* log = g_Log_14D40B300;
    if (!log)
        log = g_DefaultLog_141F0EC60;
    ++g_Connections_14D40B2D4;
    g_Log_14D40B300 = log;
}

FORCEINLINE Interface* CommandLine()
{
    Interface* commandLine = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        commandLine = nullptr;
    return commandLine;
}
}

// @decomp va=0x140342ba0 symbol=EngineAPI_Connect status=cleaned name=CEngineAPI__Connect subsys=engine_core
extern "C" DECOMP_NOINLINE bool EngineAPI_Connect(void*, void* factory)
{
    g_Factory_14B383530 = factory;
    ConnectInterfaces();
    g_FullFileSystem_14171A598 = g_FileSystem_14D40B390;
    if (!g_FullFileSystem_14171A598 || !g_Materials_14D40B378)
        return false;

    g_Config_14C1DF2F0 = 4;
    g_Materials_14D40B378->Call<21, void>(&g_Config_14C1DF2F0);
    int adapter = CommandLine()->Call<8, int>("-adapter", 0);
    int flags = 0;
    if (CommandLine()->Call<11, int>("-ref"))
        flags |= 4;
    g_Materials_14D40B378->Call<14, void>(adapter, flags);
    g_Materials_14D40B378->Call<91, void>(g_Callback_141731228);

    if (!g_Hardware_14D40B340)
        Sys_Error("Could not get the material system hardware config interface! (2)");
    if (!g_DebugTextures_14D40B2E8)
        Sys_Error("Could not get the debug texture info interface!");
    if (!g_Hardware_14D40B340 || !g_DebugTextures_14D40B2E8)
        return false;

    g_Engine_14C119B88 = g_EngineImpl_141F0E6D0;
    g_Client_14C119A60 = g_ClientImpl_141746EE0;
    g_Server_14C119A68 = g_ServerImpl_160735450;
    if (!g_Interface_14D40B330 || !g_Interface_14D40B368 || !g_Interface_14D40B328 ||
        !g_Interface_14D40B360 || !g_Interface_14D40B380)
        return false;
    g_Registry_14D40B320->Call<18, void>(g_Listener_14C119A70);
    Init_1402F4010();
    return true;
}
} // namespace src_u19

// --- Merged from ec3_exe_paths_large.cpp ---
namespace src_u20 {
// Source Engine engine: SetExecutablePath, GetFileSystemDLL, and LaunchVConfig helpers.
#define WIN32_LEAN_AND_MEAN

namespace
{
struct FileSystem
{
    void** vtable;
};
extern "C" bool g_UseProjectPath_14D40B2D0;
extern "C" const char* GetProject_140448E00();
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" int SetupError_140448E50(bool, int, const char*, ...);

FORCEINLINE void FixSlashes(char* path)
{
    for (char* p = path; *p; ++p)
        if (*p == '/' || *p == '\\')
            *p = '\\';
}

template<size_t N>
FORCEINLINE void StripSuffix(char* path, const char (&suffix)[N])
{
    size_t length = strlen(path);
    if (length >= N - 1)
    {
        char* tail = path + length - (N - 1);
        if (!memcmp(tail, suffix, N - 1))
            *tail = 0;
    }
}

FORCEINLINE bool GetExecutableDir(char (&path)[MAX_PATH])
{
    path[0] = 0;
    if (g_UseProjectPath_14D40B2D0)
    {
        const char* project = GetProject_140448E00();
        if (!project)
            project = getenv("VProject");
        if (!project)
            return false;
        Format_14047CBE0(path, MAX_PATH, "%s%c..%cbin%c%s", project, '\\', '\\', '\\', "x64_retail");
        return true;
    }
    if (!GetModuleFileNameA(GetModuleHandleA(nullptr), path, MAX_PATH))
        return false;
    ptrdiff_t index = strlen(path) - 1;
    if (index > 0)
    {
        while (index > 0 && path[index] != '\\' && path[index] != '/')
            --index;
        path[index] = 0;
    }
    FixSlashes(path);
    StripSuffix(path, "\\x64_retail");
    StripSuffix(path, "\\bin");
    size_t length = strlen(path);
    size_t append = 15;
    if (length + append >= MAX_PATH)
        append = MAX_PATH - 1 - length;
    if (append)
        strncat(path, "\\bin\\x64_retail", append)[MAX_PATH - 1] = 0;
    FixSlashes(path);
    return true;
}
}

// @decomp va=0x14044a440 symbol=SetExecutablePath status=cleaned name=SetExecutablePath subsys=engine_core
extern "C" DECOMP_NOINLINE int SetExecutablePath(FileSystem* fs)
{
    using Remove = void (*)(FileSystem*, const char*);
    using Add = void (*)(FileSystem*, const char*, const char*, int);
    reinterpret_cast<Remove>(fs->vtable[15])(fs, "EXECUTABLE_PATH");
    char path[MAX_PATH];
    if (!GetExecutableDir(path))
        return SetupError_140448E50(false, 3, "FileSystem_GetExecutableDir failed.");
    reinterpret_cast<Add>(fs->vtable[12])(fs, path, "EXECUTABLE_PATH", 1);
    return 0;
}

// @decomp va=0x14044a680 symbol=GetFileSystemDLL status=cleaned name=GetFileSystemDLL subsys=engine_core
extern "C" DECOMP_NOINLINE int GetFileSystemDLL(char* out, int capacity, bool* __restrict steam)
{
    *steam = false;
    char path[MAX_PATH];
    if (!GetExecutableDir(path))
        return SetupError_140448E50(false, 3, "FileSystem_GetExecutableDir failed.");
    Format_14047CBE0(out, capacity, "%s%cfilesystem_stdio.dll", path, '\\');
    return 0;
}

extern "C" void Error_140464C60(const char*, ...);

// @decomp va=0x140448b30 symbol=LaunchVConfig status=cleaned name=LaunchVConfig subsys=engine_core
extern "C" DECOMP_NOINLINE void LaunchVConfig()
{
    char path[MAX_PATH];
    GetExecutableDir(path);
    ptrdiff_t len = strlen(path);
    if (len > 0 && path[len - 1] != '\\' && path[len - 1] != '/')
    {
        if (len + 1 >= MAX_PATH)
            Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
        path[len] = '\\';
        path[len + 1] = 0;
    }
    size_t length = strlen(path);
    size_t append = 11;
    if (length + append >= MAX_PATH)
        append = MAX_PATH - 1 - length;
    if (append)
        strncat(path, "vconfig.exe", append)[MAX_PATH - 1] = 0;
    const char* args[] = { path, "-allowdebug", nullptr };
    _spawnv(_P_NOWAIT, path, args);
}
} // namespace src_u20

// --- Merged from ec3_fixed_vector_large.cpp ---
namespace src_u21 {
// Source Engine engine: GrowFixedVector implementation.

struct IMemAlloc_External
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_External* g_pMemAlloc;
extern "C" IMemAlloc_External* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_External* GetMemAlloc_External()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

static FORCEINLINE s64 CalcNewAlloc_External(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    if (nGrowSize)
    {
        nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = (31 + nBytesItem) / nBytesItem;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

template <size_t ElemSize>
struct UtlMemExt_External
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10
    s64 m_nSavedGrowSize;    // +0x18

    FORCEINLINE void ConvertToGrowableMemory(s64 nGrowSize)
    {
        if (m_nGrowSize >= 0)
            return;
        m_nGrowSize = nGrowSize;
        if (m_nAllocationCount)
        {
            size_t nNumBytes = m_nAllocationCount * ElemSize;
            u8* pMemory = (u8*)GetMemAlloc_External()->Alloc(nNumBytes);
            memcpy(pMemory, m_pMemory, nNumBytes);
            m_pMemory = pMemory;
        }
        else
        {
            m_pMemory = nullptr;
        }
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            ConvertToGrowableMemory(m_nSavedGrowSize);
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc_External(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (_mm_cvtsi128_si64(_mm_cvtsi64_si128(nNew)) + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc_External()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
            return;
        }
        size_t nBytes = m_nAllocationCount * ElemSize;
        m_pMemory = (u8*)GetMemAlloc_External()->Alloc(nBytes);
    }
};


struct FixedVector
{
    UtlMemExt_External<148> storage;
    byte local[64][148];
    s64 count;
};

// @decomp va=0x1402a42f0 symbol=GrowFixedVector_1402A42F0 status=cleaned name=GrowFixedVector subsys=engine_core
extern "C" DECOMP_NOINLINE void GrowFixedVector_1402A42F0(FixedVector* __restrict self, s64 extra)
{
    s64 need = self->count + extra - self->storage.m_nAllocationCount;
    if (need > 0)
        self->storage.Grow(need);
    self->count += extra;
}
} // namespace src_u21

// --- Merged from ec3_install_progress_large.cpp ---
namespace src_u22 {
// Source Engine engine: PollInstallProgress implementation.
#define WIN32_LEAN_AND_MEAN

namespace
{
struct Progress
{
    byte reserved[24];
    int state;
    float fraction;
    u64 size;
    u64 reserved2;
};
extern "C"
{
    extern float g_InstallProgress_14B383420;
    extern bool g_TimerActive_1696CC5B9;
    int IsInstalling_1410A31A0(unsigned, byte*, int);
    void SetRate_1410A3B30(float, int);
    int GetChunks_1410A32F0(unsigned, void**, int, void**);
    int ReadProgress_1410A3700(void*, Progress*, unsigned, unsigned, void*, u64*);
    void Release_1410A2BE0(void*);
}
}

// @decomp va=0x1402952f0 symbol=PollInstallProgress status=cleaned name=PollInstallProgress subsys=engine_core
extern "C" DECOMP_NOINLINE int PollInstallProgress(void*)
{
    const int timeout = 15000;
    byte installing = 0;
    int result = IsInstalling_1410A31A0(0, &installing, timeout);
    float rate = 1.0f;
    if (result != 0)
    {
        g_InstallProgress_14B383420 = rate;
        return 0;
    }
    if (!installing)
    {
        g_InstallProgress_14B383420 = 1.0f;
        return 0;
    }

    SetRate_1410A3B30(rate, timeout);
    for (;;)
    {
        void* handle;
        void* chunks;
        Progress progress[2];
        u64 count;
        if (!GetChunks_1410A32F0(0, &chunks, timeout, &handle) &&
            !ReadProgress_1410A3700(handle, progress, sizeof(progress), 0, chunks, &count))
        {
            if (progress[1].state == 6)
            {
                g_InstallProgress_14B383420 = 1.0f;
                return 0;
            }

            float fraction = (progress[0].size * progress[0].fraction +
                              progress[1].size * progress[1].fraction) /
                             (progress[0].size + progress[1].size);
            g_InstallProgress_14B383420 = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fraction), _mm_set_ss(0.99f)));
            Release_1410A2BE0(handle);
        }

        if (!g_TimerActive_1696CC5B9)
        {
            g_TimerActive_1696CC5B9 = true;
            timeBeginPeriod(1);
        }
        Sleep(1000);
    }
}
} // namespace src_u22

// --- Merged from ec3_material_unlink_large.cpp ---
namespace src_u23 {
// Source Engine engine: UnlinkMaterial implementation.

namespace
{
struct Node
{
    void* item;
    u16 prev, next;
};

struct List
{
    Node* nodes;
    u16 capacity;
    byte pad[14];
    u16 head, tail, freeHead, count, allocated, last;
};
}

// @decomp va=0x1402aca30 symbol=UnlinkMaterial_1402ACA30 status=cleaned name=UnlinkMaterial subsys=engine_core
extern "C" DECOMP_NOINLINE void UnlinkMaterial_1402ACA30(List* list, u16 index)
{
    const u16 invalid = 0xffff;
    if (index >= list->capacity || index > list->last)
        return;

    if (list->nodes[index].prev == index)
        return;
    Node& node = list->nodes[index];

    if (node.prev != invalid)
        list->nodes[node.prev].next = node.next;
    else
        list->head = node.next;
    if (node.next != invalid)
        list->nodes[node.next].prev = node.prev;
    else
        list->tail = node.prev;

    node.prev = node.next = index;
    --list->count;
}
} // namespace src_u23
