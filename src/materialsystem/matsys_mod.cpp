#include "materialsystem/image_format.h"
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstring>
#include <cstddef>
#include <string.h>

// --- Merged from zq2e_wireframe.cpp ---
namespace src_m0 {
namespace
{
struct Shader
{
    void** methods;
    void* constants;
};
struct WireframeParameters
{
    u8 flags;
    u8 reserved[0x47];
    float opacity;
};
struct DrawState
{
    u32 unused;
    u32 shaderFamily;
    u64 flags;
    void* sharedConstants;
    u8 reserved[0x60];
    u8 rasterState[8];
};

struct MappedResource
{
    void* data;
    u32 rowPitch;
    u32 depthPitch;
};
struct Rows { __m128 v[2]; };
struct WireframeConstants
{
    float opacity;
    float highlight;
    u64 padding;
    Rows rows;
};

struct Context
{
    struct Methods
    {
        void* reserved[7];
        void (*SetVertexConstants)(Context*, unsigned, unsigned, void* const*);
        void* psResources;
        void (*SetPixelShader)(Context*, void*, void*, unsigned);
        void* unused[4];
        int (*Map)(Context*, void*, unsigned, unsigned, unsigned, MappedResource*);
        void (*Unmap)(Context*, void*, unsigned);
        void (*SetPixelConstants)(Context*, unsigned, unsigned, void* const*);
    }* methods;
};
extern "C" Context* g_pD3D11Ctx_14D3F7F10;
extern "C" u32 g_DrawFlags_14D3FC740;
extern "C" u32 g_ShaderVariant_14D3FC744;
extern "C" void* g_CurrentPsShader_163F151D0;
extern "C" const Rows* g_WireframeRows_14171AE88;
extern "C" void SetVertexShaderVariant_140418A80(u32);
extern "C" bool SetShaderVariant_1404189A0(u32, u32, void*);
extern "C" void ApplyRasterState_1404132D0(void*, unsigned);
}

// @decomp va=0x14041bf50 symbol=DrawForceWireframe_14041BF50 status=cleaned name=Basic::BasicForceWireframe::CShader::Draw subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawForceWireframe_14041BF50(Shader* shader, void*, WireframeParameters** params, DrawState* state)
{
    const u32 family = state->shaderFamily;
    const u8 features = (state->flags >> 5) & 1;
    auto* material = *params;
    const u32 globalFlags = g_DrawFlags_14D3FC740;
    const u32 variant = ((family + ((globalFlags >> 2) & 1) * 8) * 2 + (globalFlags & 1)) * 6;
    SetVertexShaderVariant_140418A80(variant);
    u32 pixelVariant = 0;
    if (features)
        pixelVariant = g_ShaderVariant_14D3FC744;
    if (SetShaderVariant_1404189A0(0, pixelVariant, nullptr))
    {
        auto* ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->SetPixelShader(ctx, g_CurrentPsShader_163F151D0, nullptr, 0);
    }
    ApplyRasterState_1404132D0(state->rasterState, 1);
    if (state->flags & 0x40)
    {
        const float highlight = (material->flags & 4) ? 0.0f : 1.0f;
        MappedResource mapped;
        auto* ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->Map(ctx, shader->constants, 0, 4, 0, &mapped);
        auto* constants = static_cast<WireframeConstants*>(mapped.data);
        const float opacity = (material->flags & 0x10) ? material->opacity : 0.7f;
        const auto* rows = g_WireframeRows_14171AE88;
        constants->opacity = opacity;
        constants->highlight = highlight;
        constants->padding = 0;
        constants->rows = *rows;
        ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->Unmap(ctx, shader->constants, 0);
        ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->SetPixelConstants(ctx, 1, 1, &shader->constants);
    }
    if (state->flags & 0x5a)
    {
        auto* ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->SetVertexConstants(ctx, 0, 1, &state->sharedConstants);
        ctx = g_pD3D11Ctx_14D3F7F10;
        ctx->methods->SetPixelConstants(ctx, 0, 1, &state->sharedConstants);
    }
    return static_cast<u32>(state->flags);
}
} // namespace src_m0

// --- Merged from zq2r_render_buffer.cpp ---
namespace src_m1 {
namespace
{
struct BufferDesc
{
    byte header[32];
    u64 layout[4];
    const char* name;
    void* data;
    byte pad[40];
    int flags, count;
    byte type, reserved, format, width, height, depth;
};

struct Buffer
{
    BufferDesc desc;
    void* handle;
    void* cache;
    u16 generation;
    bool changed;
};

extern "C" void FreeItem_1403EFA10(void*);
extern "C" void* CreateData_1403EF6E0(int, void*, int);
extern "C" BufferDesc** g_Current_14C1DF458;
extern "C" __declspec(align(16)) BufferDesc g_System_169DEF720;

FORCEINLINE bool IsSystem(const char* name, const char* system)
{
    size_t i = 0;
    do
    {
        const char* text = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(name))));
        char c = text[i];
        i = _mm_cvtsi128_si64(_mm_cvtsi64_si128(i)) + 1;
        if (c != system[i - 1])
            return false;
    } while (i != sizeof("system"));
    return true;
}

FORCEINLINE bool Compatible(const BufferDesc& a, const BufferDesc& b)
{
    return a.flags == b.flags && a.count == b.count &&
        a.type == b.type && a.format == b.format &&
        a.width == b.width && a.height == b.height && a.depth == b.depth &&
        a.layout[0] - b.layout[0] == 0 &&
        a.layout[1] - b.layout[1] == 0 &&
        a.layout[2] - b.layout[2] == 0 &&
        a.layout[3] - b.layout[3] == 0 &&
        strcmp(a.name, b.name) == 0;
}
}

// @decomp va=0x1403f4360 symbol=UpdateBuffer_1403F4360 status=cleaned name=UpdateBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateBuffer_1403F4360(Buffer* self, Buffer* next, Buffer* old)
{
    u64 address;
    _addcarry_u64(0, u64("system"), 0, &address);
    const char* system = reinterpret_cast<const char*>(address);

    if (old && next)
    {
        if (IsSystem(old->desc.name, system))
        {
            *g_Current_14C1DF458 = nullptr;
            return;
        }
        if (Compatible(old->desc, next->desc))
        {
            next->handle = self->handle;
            next->cache = self->cache;
            next->generation = self->generation;
            *self = *next;
            return;
        }
    }
    u16 generation = 0;
    if (old)
    {
        generation = old->generation;
        if (old->handle)
        {
            FreeItem_1403EFA10(old->handle);
            old->handle = nullptr;
        }
    }
    if (!next)
    {
        if (IsSystem(old->desc.name, system))
            *g_Current_14C1DF458 = nullptr;
        return;
    }
    if (IsSystem(next->desc.name, system))
    {
        g_System_169DEF720 = next->desc;
        *g_Current_14C1DF458 = &g_System_169DEF720;
    }
    else
    {
        next->handle = CreateData_1403EF6E0(next->desc.count, next->desc.data, 1);
        next->cache = nullptr;
        next->generation = generation + 1;
        next->changed = true;
    }
    *self = *next;
}
} // namespace src_m1

// --- Merged from zqfr_material_destroy.cpp ---
namespace src_m2 {
// Material system: tears down material system contexts and owned objects.

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" const void* g_MaterialTable_14135A338[];
extern "C" const void* g_BaseTable_141324A78[];

struct Memory
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                Allocator* heap = g_pMemAlloc_14D40B538;
                void* allocation = data;
                if (!heap)
                {
                    heap = CreateGlobalMemAlloc();
                    allocation = data;
                    g_pMemAlloc_14D40B538 = heap;
                }
                heap->Free(allocation);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};

struct Vector
{
    Memory storage;
    int count;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
    }

    FORCEINLINE void Destroy()
    {
        Purge();
        storage.Purge();
    }
};


extern "C" const void* g_MaterialTable_14135B630[];
extern "C" void DestroyContext_1403BB460(void*);
extern "C" void DestroyObject_1403B9D70(void*);
extern "C" void MaterialTables_Destroy_1403BB310(void*);
extern "C" void DestroyObject_1403CABD0(void*);

struct MaterialSystem
{
    const void** methods;
    const void** secondary;
    u8 objects[6][0xa0];
    u8 tables[0xc8];
    u8 state[0x1d0];
    u8 context[0x2b8];
    Vector callbacks[3];
    u8 padding[0x18];
    Vector extra;
};
}

// @decomp va=0x1403bb520 symbol=MaterialSystem_Destroy_1403BB520 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MaterialSystem_Destroy_1403BB520(MaterialSystem* self)
{
    self->methods = g_MaterialTable_14135A338;
    self->secondary = g_MaterialTable_14135B630;
    self->extra.Destroy();
    self->callbacks[2].Destroy();
    self->callbacks[1].Destroy();
    self->callbacks[0].Destroy();
    DestroyContext_1403BB460(self->context);
    DestroyObject_1403B9D70(self->state);
    MaterialTables_Destroy_1403BB310(self->tables);
    DestroyObject_1403CABD0(self->objects[5]);
    DestroyObject_1403CABD0(self->objects[4]);
    DestroyObject_1403CABD0(self->objects[3]);
    DestroyObject_1403CABD0(self->objects[2]);
    DestroyObject_1403CABD0(self->objects[1]);
    DestroyObject_1403CABD0(self->objects[0]);
    self->secondary = g_BaseTable_141324A78;
    self->methods = g_BaseTable_141324A78;
}
} // namespace src_m2

// --- Merged from zqfr_material_proxies.cpp ---
namespace src_m3 {
// Material system: checks material proxy entries.

namespace
{
struct Material
{
    u8 reserved[0x26];
    u8 state;
    u8 padding[9];
    unsigned count;
    int reservedCount;
    void* parameters;
    u8 reserved40[24];
    void** proxies;
};

extern "C" bool LoadVars_1403AD7E0(Material*, void*, void*, void*);

static FORCEINLINE void Prepare(Material* self)
{
    if (!(self->state & 0x18))
        LoadVars_1403AD7E0(self, nullptr, nullptr, nullptr);
}
}

// @decomp va=0x1403aecc0 symbol=Material_CheckProxies status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_CheckProxies(Material* self)
{
    Prepare(self);
    for (unsigned i = 0; i < self->count; ++i)
    {
        using Query = bool (*)(void*);
        void* proxy = self->proxies[i];
        if ((*static_cast<Query**>(proxy))[4](proxy))
            return true;
    }
    return false;
}
} // namespace src_m3

// --- Merged from zqfr_material_query.cpp ---
namespace src_m4 {
// Material system: material flag, filter mode, indexed, and color query helpers.

namespace MaterialLookup
{
struct MaterialThreadState
{
    u8 reserved[0x20];
    int contextIndex;
};

struct Context
{
    u32 flags;
    u32 flags2;
    volatile float color[3];
    float scalar;
    float reserved;
    float tint[3];
};

struct Material
{
    u8 reserved[0x26];
    u8 state;
    u8 reserved2[0x19];
    Context* contexts[2];
};

extern "C" void Prepare_1403AD7E0(Material*, void*, int, int);

static FORCEINLINE Context* Current(Material* self)
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offsetof(MaterialThreadState, contextIndex)));
    u64 table = slots[0];
    int index = *reinterpret_cast<int*>(offset + table);
    return static_cast<volatile Material*>(self)->contexts[index];
}

static FORCEINLINE Context* Prepared(Material* self)
{
    if (!(self->state & 0x18))
        Prepare_1403AD7E0(self, nullptr, 0, 0);
    return Current(self);
}

}

using namespace MaterialLookup;

// @decomp va=0x1403ad0a0 symbol=Material_Query_1403AD0A0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AD0A0(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return (flags >> 4) & 1;
}

// @decomp va=0x1403ae630 symbol=Material_Query_1403AE630 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AE630(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return flags & 1;
}

// @decomp va=0x1403ae680 symbol=Material_Query_1403AE680 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AE680(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return (flags >> 16) & 1;
}

// @decomp va=0x1403ae950 symbol=Material_Query_1403AE950 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AE950(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return (flags & 10) != 0;
}

// @decomp va=0x1403aea10 symbol=Material_Query_1403AEA10 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AEA10(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return (flags >> 2) & 1;
}

// @decomp va=0x1403aeac0 symbol=Material_Query_1403AEAC0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AEAC0(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return !(flags & 0x40000);
}

// @decomp va=0x1403aeb20 symbol=Material_Query_1403AEB20 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AEB20(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags2 : 0;
    return (flags >> 1) & 1;
}

// @decomp va=0x1403ae910 symbol=Material_Query_1403AE910 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AE910(Material* self)
{
    Context* context = Current(self);
    unsigned flags = context ? context->flags : 0;
    return !(flags & 0x8000000);
}

// @decomp va=0x1403ad2a0 symbol=Material_Query_1403AD2A0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AD2A0(Material* self, unsigned mask)
{
    Context* context = Current(self);
    unsigned flags = context ? context->flags : 0;
    return (flags & mask) != 0;
}

// @decomp va=0x1403ae9b0 symbol=Material_QueryIndexed status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_QueryIndexed(Material* self, int index)
{
    if (!(self->state & 0x18))
        Prepare_1403AD7E0(self, nullptr, 0, 0);
    Context* context = self->contexts[index];
    unsigned flags = context ? context->flags : 0;
    return (flags & 10) != 0;
}

// @decomp va=0x1403aea70 symbol=Material_FilterMode status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE unsigned Material_FilterMode(Material* self, unsigned mask)
{
    if (!(self->state & 0x18))
        Prepare_1403AD7E0(self, nullptr, 0, 0);
    Context* context = self->contexts[0];
    unsigned flags = context ? context->flags : 0;
    return (1u << (flags & 15)) & mask;
}

// @decomp va=0x1403ad6d0 symbol=Material_ReadColor status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_ReadColor(Material* self, float* result)
{
    Context* context = Prepared(self);
    result[0] = context->color[0];
    result[1] = context->color[1];
    result[2] = context->color[2];
}

// @decomp va=0x1403ad730 symbol=Material_ReadTintedColor status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_ReadTintedColor(Material* self, float* result)
{
    Context* context = Prepared(self);
    result[0] = context->color[0] * context->tint[0];
    result[1] = context->color[1] * context->tint[1];
    result[2] = context->color[2] * context->tint[2];
}
} // namespace src_m4

// --- Merged from zqfr_registered_render_texture.cpp ---
namespace src_m5 {
// Material system: returns/creates a registered render texture entry.

struct Texture;
extern "C" Texture* CreateRegisteredRenderTexture_1403E5840(const char*, int, int, int, int, int, int);

// @decomp va=0x1403beed0 symbol=Material_CreateRegisteredRenderTexture status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Texture* Material_CreateRegisteredRenderTexture(
    void*, const char* name, int id, int width, int height, int format, int flags)
{
    return CreateRegisteredRenderTexture_1403E5840(name, id, width, height, height, format, flags);
}
} // namespace src_m5

// --- Merged from zqfr_registered_texture.cpp ---
namespace src_m6 {
namespace
{
struct MaterialTree;
extern "C" MaterialTree g_MaterialTree_141986B60;
struct Texture;
extern "C" unsigned short InsertTreeEntry_1403E6A30(MaterialTree*, const char*, Texture**);
struct Texture
{
    void** methods;
    u16 name;
    u16 reserved;
    int id;
    int state;
    u8 padding[8];
    long refCount;
};
struct Allocator
{
    void** methods;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Texture* ConstructTexture_1403D5890(void*);
extern "C" const char* NormalizeTextureName_1403D5380(const char*, char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" void TexAlloc_1403D5A10(Texture*, int, int, int, int, int, int, int);
}

// @decomp va=0x1403beef0 symbol=CreateRegisteredTexture_1403BEEF0 status=cleaned name=CreateRegisteredTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE Texture* CreateRegisteredTexture_1403BEEF0(
    void*, const char* name, int id, int width, int height, int mipLevels, int format, int flags)
{
    Allocator* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    void* memory = reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, 0x90);
    Texture* texture = memory ? ConstructTexture_1403D5890(memory) : nullptr;
    char normalizedName[260];
    InitSymbol_14047FE40(&texture->name, NormalizeTextureName_1403D5380(name, normalizedName));
    flags = (flags & ~0x20) | 0x800;
    const u8 layout = ImageFormat::g_Formats_141716900[format + 1].layout;
    if (layout > 1)
        flags |= 0x2000;
    else if (layout == 1)
        flags |= 0x1000;
    TexAlloc_1403D5A10(texture, width, height, 1, mipLevels, format, flags, 1);
    texture->id = id;
    texture->state = 0;
    _InterlockedIncrement(&texture->refCount);

    void** methods = texture->methods;
    Texture* registered = texture;
    const char* textureName = reinterpret_cast<const char* (*)(Texture*)>(methods[0])(texture);

    InsertTreeEntry_1403E6A30(&g_MaterialTree_141986B60, textureName, &registered);
    Texture* result = registered;
    reinterpret_cast<void (*)(Texture*, int, int, int)>(result->methods[17])(result, 0, 0, 0);
    return result;
}
} // namespace src_m6

// --- Merged from zqnt_buddy_allocate_order.cpp ---
namespace src_m7 {
// Rendering allocator: allocates a block of a given order from a buddy pool.

namespace
{
struct BuddyPool
{
    byte reserved[0x14];
    u32 bitmapWords;
    u32 baseShift;
};

struct FreeBlock
{
    u32 next;
    u32 previous;
};
}

// @decomp va=0x14043c290 symbol=BuddyPool_AllocateOrder_14043C290 status=cleaned name=BuddyPool_AllocateOrder subsys=rendering
extern "C" DECOMP_NOINLINE FreeBlock* BuddyPool_AllocateOrder_14043C290(BuddyPool* pool, u32 order)
{
    auto* base = reinterpret_cast<byte*>(pool);
    u32& first = reinterpret_cast<u32*>(base + 0x1c)[order];
    auto* bitmap = reinterpret_cast<u64*>(base + (size_t(pool->bitmapWords) + 8) * 4);
    u32 index = first;
    if (index)
    {
        const u32 shift = pool->baseShift - order;
        auto* block = reinterpret_cast<FreeBlock*>(base + (index << shift));
        first = block->next;
        if (first)
            reinterpret_cast<FreeBlock*>(base + (first << shift))->previous = 0;
        const u32 bit = (1u << order) - 2 + (index | 1);
        bitmap[bit >> 6] ^= 1ull << (bit & 63);
        return block;
    }
    if (order == 1)
        return nullptr;
    auto* block = BuddyPool_AllocateOrder_14043C290(pool, order - 1);
    if (block)
    {
        const u32 shift = pool->baseShift - order;
        const auto child = static_cast<u32>((reinterpret_cast<byte*>(block) - base) >> shift);
        const u32 bit = (1u << order) - 2 + (child & ~1u);
        bitmap[bit >> 6] |= 3ull << (bit & 63);
        index = child + 1;
        auto* sibling = reinterpret_cast<FreeBlock*>(base + (index << shift));
        sibling->next = 0;
        sibling->previous = 0;
        first = index;
    }
    return block;
}
} // namespace src_m7

// --- Merged from zqnt_shaderload.cpp ---
namespace src_m8 {
namespace
{
struct FileAccess
{
    void** methods;
};
struct FileSystem
{
    void** methods;
    FileAccess files;
};
struct Array
{
    u64* values;
    s64 capacity;
    s64 growth;
    int size;
};
struct ShaderFile
{
    u32 unused;
    u32 version;
    u8 metadata[0x10];
    int stageCount;
    u8 reserved[0x64];
    Array stages;
    Array parameters;
};
struct Allocator
{
    void** methods;
};

extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void Vector_InsertRaw64(Array*, int, int);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

FORCEINLINE void* Open(const char* name, int flags)
{
    auto* fs = &g_FileSystem_14D40B390->files;
    return reinterpret_cast<void* (*)(FileAccess*, const char*, const char*, const char*, int)>(fs->methods[2])(
        fs, name, "rb", "PLATFORM", flags);
}

FORCEINLINE void Read(void* destination, size_t bytes, void* handle)
{
    auto* fs = &g_FileSystem_14D40B390->files;
    reinterpret_cast<void (*)(FileAccess*, void*, size_t, void*)>(fs->methods[0])(fs, destination, bytes, handle);
}

FORCEINLINE void Close(void* handle)
{
    auto* fs = &g_FileSystem_14D40B390->files;
    reinterpret_cast<void (*)(FileAccess*, void*)>(fs->methods[3])(fs, handle);
}

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    return allocator;
}
}

// @decomp va=0x140417300 symbol=LoadShaderFile_140417300 status=cleaned name=LoadShaderFile subsys=rendering
extern "C" DECOMP_NOINLINE void* LoadShaderFile_140417300(const char* name, ShaderFile* shader)
{
    void* file = Open(name, 0);
    if (!file)
        return nullptr;

    Read(&shader->version, 28, file);
    if (shader->version != 6)
    {
        Close(file);
        return nullptr;
    }

    if (shader->stages.size < shader->stageCount)
        Vector_InsertRaw64(&shader->stages, shader->stages.size, shader->stageCount - shader->stages.size);
    Read(shader->stages.values, static_cast<u64>(static_cast<u32>(shader->stageCount)) * 8, file);
    int parameterCount;
    Read(&parameterCount, sizeof(parameterCount), file);
    // Include the 28-byte header and the parameter count stored after the stages.
    const u32 bytes = (_mm_cvtsi128_si32(_mm_cvtsi32_si128(shader->stageCount + parameterCount))) * 8 + 32;
    Close(file);
    file = Open(name, 4);

    auto* allocator = GetAllocator();
    auto* storage = reinterpret_cast<u64* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, bytes);
    Read(storage, bytes, file);
    if (parameterCount)
    {
        if (shader->parameters.size < parameterCount)
            Vector_InsertRaw64(&shader->parameters, shader->parameters.size, _mm_cvtsi128_si32(_mm_cvtsi32_si128(parameterCount - shader->parameters.size)));
        Copy_14119E100(shader->parameters.values, storage + static_cast<u32>(shader->stageCount) + 4,
            static_cast<u64>(static_cast<u32>(parameterCount)) * 8);
    }
    allocator = GetAllocator();
    reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, storage);
    return file;
}
} // namespace src_m8

// --- Merged from zqrd_adapter.cpp ---
namespace src_m9 {
namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* InitAllocator_140462930();
static FORCEINLINE void Copy(char* dst, const char* src)
{
    size_t i = 0;
    do
    {
        dst[i] = src[i];
    } while (src[i++]);
}
struct Settings
{
    char path[260];
    char pathId[68];
    void* output;
    int vendorId, deviceId;
    u64 reserved;
    s64 memory, videoMemory;
    union { __m128i storage; struct { void* data; u64 allocated; }; };
    s64 grow;
    int count;
    void* elements;
    FORCEINLINE void Purge()
    {
        if (grow >= 0)
        {
            if (data)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = InitAllocator_140462930();
                g_Allocator_14D40B538->Free(data);
                data = nullptr;
            }
            allocated = 0;
        }
    }
};
struct Memory { u32 length, load; u64 total, other[6]; };
struct Adapter { byte name[512]; int vendor, device; byte pad[28]; };
struct MaterialSystem { byte pad[0x8f8]; int adapter; };
extern "C" Adapter g_Adapters_163F0EA70[];
extern "C" u64 g_VideoBytes_163F0F300[];
extern "C" u32 g_CurrentAdapter_163F0F324;
extern "C" __declspec(dllimport) int GlobalMemoryStatusEx(Memory*);
extern "C" bool LoadHardwareSettings_1403662E0(Settings*);
}

// @decomp va=0x1403c9b50 symbol=LoadAdapterSettings_1403C9B50 status=cleaned name=LoadAdapterSettings subsys=rendering
extern "C" DECOMP_NOINLINE bool LoadAdapterSettings_1403C9B50(MaterialSystem* self, void*, void* output)
{
    Adapter adapter = g_Adapters_163F0EA70[self->adapter];
    Memory status;
    Settings settings;
    settings.storage = _mm_setzero_si128();
    settings.grow = 0;
    settings.count = 0;
    Copy(settings.path, "..\\cfg\\dxsupport.cfg");
    Copy(settings.pathId, "GAME");
    settings.vendorId = adapter.vendor;
    settings.deviceId = adapter.device;
    settings.output = output;
    status.length = sizeof(status);
    GlobalMemoryStatusEx(&status);
    settings.memory = status.total >> 20;
    settings.videoMemory = int(g_VideoBytes_163F0F300[g_CurrentAdapter_163F0F324] >> 20);
    bool ok = LoadHardwareSettings_1403662E0(&settings);
    settings.count = 0;
    settings.Purge();
    settings.Purge();
    return ok;
}
} // namespace src_m9

// --- Merged from zqrd_alloc.cpp ---
namespace src_m10 {
namespace RenderLinkedList
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_Allocator_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538;
}

template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct ListNode
{
    u8 pad[ElemSize];
    u16& Prev() { return *reinterpret_cast<u16*>(pad + PrevOff); }
    u16& Next() { return *reinterpret_cast<u16*>(pad + NextOff); }
};

template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct LinkedList16
{
    using NodeT = ListNode<ElemSize, PrevOff, NextOff>;
    NodeT* m_pMemory;          // +0x00
    s64    m_nAllocationCount; // +0x08
    s64    m_nGrowSize;        // +0x10
    u16    m_Head;             // +0x18
    u16    m_Tail;             // +0x1a
    u16    m_FirstFree;        // +0x1c
    u16    m_ElementCount;     // +0x1e
    u16    m_TotalElements;    // +0x20
    u16    m_LastAlloc;        // +0x22
    u8     m_pad24[4];
    NodeT* m_pElements;        // +0x28

    struct Iter
    {
        u16 idx;
        FORCEINLINE Iter(u16 i) : idx(i) {}
        FORCEINLINE operator u16() const { return idx; }
    };

    FORCEINLINE bool Valid(u16 i) const { return i < u16(m_nAllocationCount); }
    FORCEINLINE Iter First() const { return Valid(0) ? Iter(0) : Iter(0xffff); }
    FORCEINLINE Iter After(u16 i) const { return Valid(i + 1) ? Iter(i + 1) : Iter(0xffff); }
    FORCEINLINE Iter Next() const { return Valid(m_LastAlloc) ? After(m_LastAlloc) : First(); }

    FORCEINLINE void Grow()
    {
        if (m_nGrowSize < 0) return;
        s64 size = m_nAllocationCount, wanted = m_nAllocationCount + 1;
        if (m_nGrowSize)
            size = (1 + (wanted - 1) / m_nGrowSize) * m_nGrowSize;
        else
        {
            if (!size) size = (31 + s64(ElemSize)) / s64(ElemSize);
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        m_nAllocationCount = size;
        if (m_pMemory)
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        else
        {
            size_t bytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Alloc(bytes));
        }
    }

    FORCEINLINE u16 AllocInternal(int& ovf, int& inv)
    {
        u16 elem;
        if (m_FirstFree == 0xffff)
        {
            Iter it = Next();
            if (!Valid(it))
            {
                Grow();
                m_pElements = m_pMemory;
                it = Next();
                if (!Valid(it))
                {
                    if (ovf < 10) ++ovf;
                    return 0xffff;
                }
            }
            elem = it;
            if (elem == 0xffff)
            {
                if (inv < 10) ++inv;
                return 0xffff;
            }
            m_LastAlloc = it;
            ++m_TotalElements;
        }
        else
        {
            elem = m_FirstFree;
            m_FirstFree = m_pMemory[m_FirstFree].Next();
        }
        m_pMemory[elem].Next() = elem;
        m_pMemory[elem].Prev() = elem;
        return elem;
    }
};

}

extern "C" int g_ListGrowFailures_1696CC564;
extern "C" int g_ListIndexFailures_1696CC568;

// @decomp va=0x140410990 symbol=AllocListNode_140410990 status=cleaned name=AllocListNode subsys=rendering
extern "C" DECOMP_NOINLINE u16 AllocListNode_140410990(RenderLinkedList::LinkedList16<24, 0x10, 0x12>* __restrict list)
{
    return list->AllocInternal(g_ListGrowFailures_1696CC564, g_ListIndexFailures_1696CC568);
}

using RenderCache = RenderLinkedList::LinkedList16<24, 0x10, 0x12>;
extern "C" RenderCache g_RenderCache_141CFACA0;

struct RenderCacheKey
{
    u64 first, second;
};

static FORCEINLINE void UnlinkCacheNode(RenderCache& list, u16 index)
{
    const bool linked = index < u16(list.m_nAllocationCount) && index <= list.m_LastAlloc
        ? list.m_pMemory[index].Prev() != index : false;
    if (linked)
    {
        auto& node = list.m_pMemory[index];
        if (node.Prev() != 0xffff)
            list.m_pMemory[node.Prev()].Next() = node.Next();
        else
            list.m_Head = node.Next();
        if (node.Next() != 0xffff)
            list.m_pMemory[node.Next()].Prev() = node.Prev();
        else
            list.m_Tail = node.Prev();

        node.Next() = index;
        node.Prev() = index;
        --list.m_ElementCount;
    }
}

// @decomp va=0x1403d1250 symbol=RenderCache_Append status=cleaned name=RenderCache_Append subsys=rendering
extern "C" void RenderCache_Append(void*, u64 first, u64 second)
{
    RenderCacheKey key = { first, second };
    RenderCache& list = g_RenderCache_141CFACA0;
    const u16 index = AllocListNode_140410990(&list);
    if (index == 0xffff)
        return;

    UnlinkCacheNode(list, index);

    auto& inserted = list.m_pMemory[index];
    inserted.Next() = 0xffff;
    const u16 previous = list.m_Tail;
    inserted.Prev() = previous;
    list.m_Tail = index;
    if (previous == 0xffff)
        list.m_Head = index;
    else
        list.m_pMemory[previous].Next() = index;

    ++list.m_ElementCount;
    std::memcpy(list.m_pMemory[index].pad, &key, sizeof(key));
}

static FORCEINLINE u16 FindCacheNode(RenderCache& list, u64 first, u64 second)
{
    u16 index = list.m_Head;
    while (index != 0xffff)
    {
        const auto& key = *reinterpret_cast<const RenderCacheKey*>(list.m_pMemory[index].pad);
        if (key.second == second && key.first == first)
            return index;
        index = list.m_pMemory[index].Next();
    }
    return 0xffff;
}

// @decomp va=0x1403d1390 symbol=RenderCache_Remove status=cleaned name=RenderCache_Remove subsys=rendering
extern "C" void RenderCache_Remove(void*, u64 first, u64 second)
{
    RenderCache& list = g_RenderCache_141CFACA0;
    // The caller owns a live entry for this key.
    const u16 index = FindCacheNode(list, first, second);
    UnlinkCacheNode(list, index);
    list.m_pMemory[index].Next() = list.m_FirstFree;
    list.m_FirstFree = index;
}
} // namespace src_m10

// --- Merged from zqrd_alloc64.cpp ---
namespace src_m11 {
namespace
{
struct Record
{
    void* data[6];
    Record* prev;
    Record* next;
};
struct Block
{
    Block* next;
    ptrdiff_t count;
    Record records[1];
};
struct Iterator
{
    Block* block;
    ptrdiff_t index;
    FORCEINLINE Iterator(Block* b = nullptr, ptrdiff_t i = -1): block(b), index(i) {}
    FORCEINLINE bool operator==(const Iterator& rhs) const
    {
        return block == rhs.block && index == rhs.index;
    }
    FORCEINLINE bool Valid() const
    {
        return block && index >= 0 && index < block->count;
    }
    FORCEINLINE static Iterator First(Block* b)
    {
        return b ? Iterator(b, 0) : Iterator();
    }
    FORCEINLINE Iterator Next() const
    {
        if (index + 1 < block->count)
            return Iterator(block, index + 1);
        return First(block->next);
    }
};
}

namespace
{
struct Store
{
    Block* head;
    void* pad[2];
    Record* first;
    Record* last;
    Record* free;
    size_t count;
    size_t reserved;
    Iterator end;
    Record* cached;

    FORCEINLINE Iterator Next() const
    {
        return end.Valid() ? end.Next()
            : (head ? Iterator(reinterpret_cast<Block*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)head))), 0) : Iterator());
    }
};
}


extern "C" __declspec(align(16)) Store g_Store_1635A70B0;
extern "C" void Expand_1403DE210(int);
extern "C" int g_RecordFailures_1696A9FC8;
extern "C" int g_BlockFailures_1696A9FC4;

// @decomp va=0x1403ddf30 symbol=AllocRecord_1403DDF30 status=cleaned name=AllocRecord subsys=rendering
extern "C" DECOMP_NOINLINE Record* AllocRecord_1403DDF30()
{
    Store* self = &g_Store_1635A70B0;
    Record* record = self->free;
    if (!record)
    {
        Iterator next = self->Next();
        if (!next.Valid())
        {
            Expand_1403DE210(1);
            self->cached = nullptr;
            next = self->Next();
            if (!next.Valid())
            {
                if (g_BlockFailures_1696A9FC4 < 10)
                    ++g_BlockFailures_1696A9FC4;
                return nullptr;
            }
        }
        if (reinterpret_cast<uintptr_t>(next.block) + offsetof(Block, records) + next.index * sizeof(Record) == 0)
        {
            if (g_RecordFailures_1696A9FC8 < 10)
                ++g_RecordFailures_1696A9FC8;
            return nullptr;
        }
        self->end = next;
        record = !self->end.Valid() ? nullptr : &self->end.block->records[self->end.index];
        ++self->reserved;
    }
    else
    {
        self->free = record->next;
    }
    record->next = record;
    record->prev = record;
    _ReadWriteBarrier();
    return record;
}
} // namespace src_m11

// --- Merged from zqrd_callbacks.cpp ---
namespace src_m12 {
// Rendering: drains and executes queued render-thread callbacks.

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
};
union CommitTail
{
    s64 atomicValue;
    u32 low;
};
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void PlayStreamingCommand_14026AA50(CommandBuffer*);
extern "C" u32 g_nCommitHead_1635a7310;
extern "C" CommitTail g_nCommitTail_1635a7318;
extern "C" u8 g_RenderCallbackCount_14D3F143E;
extern "C" void (*g_CbListA_1671fc7e0[])();
}

// @decomp va=0x1404036c0 symbol=RunRenderCallbacks_1404036C0 status=cleaned name=RunRenderCallbacks subsys=rendering
extern "C" DECOMP_NOINLINE void RunRenderCallbacks_1404036C0()
{
    auto slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    const u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0x14));
    if (*reinterpret_cast<const int*>(slots[0] + offset) == 1)
    {
        const u32 size = sizeof(&RunRenderCallbacks_1404036C0);
        auto* buffer = Reserve_1403DE660(PlayStreamingCommand_14026AA50, size, size - 1);
        *reinterpret_cast<void (**)()>(buffer->data + buffer->writeOffset) = RunRenderCallbacks_1404036C0;
        const u32 head = g_nCommitHead_1635a7310 + size;
        const u32 tail = g_nCommitTail_1635a7318.low;
        const s64 delta = static_cast<s64>(head) - tail;
        g_nCommitHead_1635a7310 = head;
        _InterlockedExchangeAdd64(&g_nCommitTail_1635a7318.atomicValue, delta);
        return;
    }

    for (size_t i = 0; i < g_RenderCallbackCount_14D3F143E; ++i)
        g_CbListA_1671fc7e0[i]();
}
} // namespace src_m12

// --- Merged from zqrd_capjob.cpp ---
namespace src_m13 {
namespace
{
struct Rect { u32 x,y,w,h; };
struct Mapping { void* data; u32 pitch, depthPitch; };
struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, u32, u32, u32, Mapping*);
    }* methods;
};
struct State
{
    void* source;
    u32 sw, sh;
    void* output;
    u32 dw, dh;
    void* pixels;
    u32 pitch, xStep, xRemainder, yStep, yRemainder, size;
};
struct Job
{
    u64 height;
    void (*callback)();
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};
extern "C" State g_Capture_1671FB930;
extern "C" Context* g_Context_14D3F7F10;
extern "C" void* g_CaptureTexture_14D3FC4B8;
extern "C" bool g_GdiCapture_14C1DB0DF;
extern "C" byte g_Queue_14D40B3FE;
extern "C" u32 g_CaptureJob_14D3FC4C0;
extern "C" Job g_Jobs_167EE3E00[];
extern "C" u32 AllocJob_14045CDF0();
extern "C" void QueueJob_14045A9D0(byte, u32);
extern "C" void SignalQueue_14045A700(byte, int);
extern "C" void CaptureMapped_140404DF0(u64 count);
extern "C" void CaptureGdiScreen_140404ED0();

static FORCEINLINE u32 Submit(u32 height, void (*callback)())
{
    byte queue = g_Queue_14D40B3FE;
    u32 index = AllocJob_14045CDF0();
    Job& job = g_Jobs_167EE3E00[index];
    job.height = height;
    job.callback = callback;
    job.queue = queue;
    job.flags = 0;
    job.reserved = 0;
    job.count = 1;
    job.start = 0;
    job.end = 0;
    job.next = nullptr;
    u32 serial = u32(job.state >> 32);
    _ReadWriteBarrier();
    QueueJob_14045A9D0(queue, index);
    SignalQueue_14045A700(queue, 1);
    return (serial & 0xfffff000) | index | 0x3000;
}
}

// @decomp va=0x140405470 symbol=ComplexRender_140405470 status=cleaned name=QueueScreenCapture subsys=rendering
extern "C" DECOMP_NOINLINE void ComplexRender_140405470(Rect* source, Rect* dest, void* output)
{
    void* texture = g_CaptureTexture_14D3FC4B8;
    if (texture)
    {
        u32 dh = dest->h, dw = dest->w;
        u32 sh = source->h, sw = source->w;
        Mapping map;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, texture, 0, 1, 0, &map);
        g_Capture_1671FB930.pixels = map.data;
        g_Capture_1671FB930.pitch = map.pitch;
        g_Capture_1671FB930.xStep = sw / dw;
        g_Capture_1671FB930.xRemainder = sw % dw;
        g_Capture_1671FB930.yStep = sh / dh;
        g_Capture_1671FB930.yRemainder = sh % dh;
        g_Capture_1671FB930.source = texture;
        g_Capture_1671FB930.sw = sw;
        g_Capture_1671FB930.sh = sh;
        g_Capture_1671FB930.output = output;
        g_Capture_1671FB930.dw = dw;
        g_Capture_1671FB930.dh = dh;
        g_Capture_1671FB930.size = sw * sh;
        g_CaptureJob_14D3FC4C0 = Submit(dh, reinterpret_cast<void (*)()>(CaptureMapped_140404DF0));
    }
    else if (g_GdiCapture_14C1DB0DF)
    {
        u32 dh = dest->h;
        g_Capture_1671FB930.sw = source->w;
        g_Capture_1671FB930.sh = source->h;
        g_Capture_1671FB930.dw = dest->w;
        g_Capture_1671FB930.source = nullptr;
        g_Capture_1671FB930.output = output;
        g_Capture_1671FB930.dh = dh;
        g_CaptureJob_14D3FC4C0 = Submit(dh, CaptureGdiScreen_140404ED0);
    }
}
} // namespace src_m13

// --- Merged from zqrd_capture.cpp ---
namespace src_m14 {
namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        short (*GetHandle)(Texture*, int);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots[111];
        Texture* (*FindTexture)(MaterialSystem*, const char*, bool);
    }* methods;
};
struct TextureDesc
{
    u32 width, height, mipLevels, arraySize, format, samples, quality;
    u32 usage, bindFlags, cpuAccess, miscFlags;
};
struct Resource
{
    struct Methods
    {
        void* slots[10];
        void (*GetDesc)(Resource*, TextureDesc*);
    }* methods;
};
struct Entry
{
    byte reserved[16];
    Resource* texture;
    byte pad[64];
};
struct Box
{
    u32 left, top, front, right, bottom, back;
};
struct Device
{
    struct Methods
    {
        void* slots[5];
        int (*CreateTexture2D)(Device*, TextureDesc*, void*, Resource**);
    }* methods;
};
struct Context
{
    struct Methods
    {
        void* slots[46];
        void (*CopySubresourceRegion)(Context*, Resource*, u32, u32, u32, u32, Resource*, u32, Box*);
    }* methods;
};
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" Resource* g_FrameBuffer_1671FC5A0;
extern "C" short g_TextureBase_141322F68;
extern "C" Entry** g_TexturePages_167200588;
extern "C" Device* g_Device_14D3F7F08;
extern "C" Context* g_Context_14D3F7F10;
extern "C" u32 MapSrgbFormat_140410C70(s32, u32);
}

// @decomp va=0x140404470 symbol=CaptureRT_140404470 status=cleaned name=CaptureRT subsys=rendering
extern "C" DECOMP_NOINLINE void* CaptureRT_140404470(u32 x, u32 y, u32 w, u32 h, u8 flag)
{
    Resource* result = nullptr;
    try
    {
        u32 format = 29;
        // Keep the source in its stack slot across calls within the exception region.
        Resource* storage;
        Resource*& ref = storage;
        Resource* src = ref = g_FrameBuffer_1671FC5A0;
        if (flag)
        {
            Texture* tex = g_MaterialSystem_14D40B378->methods->FindTexture(g_MaterialSystem_14D40B378, "_rt_FullFrameFB", true);
            short handle = tex->methods->GetHandle(tex, 0);
            u32 index = handle - g_TextureBase_141322F68;
            u32 page = index >> 7;
            u32 slot = index & 127;
            src = ref = g_TexturePages_167200588[page][slot].texture;
            format = MapSrgbFormat_140410C70(24, 0);
        }
        TextureDesc info;
        src->methods->GetDesc(src, &info);
        TextureDesc desc = {w, h, 1, 1, format, 1, 0, 3, 0, 0x20000, 0};
        g_Device_14D3F7F08->methods->CreateTexture2D(g_Device_14D3F7F08, &desc, nullptr, &result);
        Box box = {x, y, 0, x+w, y+h, 1};
        g_Context_14D3F7F10->methods->CopySubresourceRegion(g_Context_14D3F7F10, result, 0, 0, 0, 0, src, 0, &box);
    }
    catch (...)
    {
    }
    return result;
}
} // namespace src_m14

// --- Merged from zqrd_clip.cpp ---
namespace src_m15 {
// CUtlMemory / CUtlVector growth and insertion helpers.


namespace
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct TailStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                   // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }

};

struct ClipPlane { float x, y, z, w; };

extern "C" void UpdateClip_1403D2FF0(u8*);

}

// @decomp va=0x1403d2e80 symbol=PushClip_1403D2E80 status=cleaned name=PushClip subsys=rendering
extern "C" DECOMP_NOINLINE void PushClip_1403D2E80(u8* __restrict self, const ClipPlane* plane)
{
    auto* vector = reinterpret_cast<TailVector<16>*>(self + 0x100);
    ClipPlane value = *plane;
    int index = vector->m_Size;
    vector->AddMultipleToTail(1);
    reinterpret_cast<ClipPlane*>(vector->m_Memory.m_pMemory)[index] = value;
    UpdateClip_1403D2FF0(self);
}
} // namespace src_m15

// --- Merged from zqrd_constants.cpp ---
namespace src_m16 {
// Rendering: updates shader constants and active texture handles.

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[43];
        u16 (*GetHandle)(Texture*, int);
    }* methods;
};
struct MapData
{
    void* data;
    u32 rowPitch, depthPitch;
};
struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, unsigned, unsigned, unsigned, MapData*);
        void (*Unmap)(Context*, void*, unsigned);
    }* methods;
};
struct DrawState
{
    byte reserved[16];
    void* buffer;
    byte reserved2[96];
    u16 handle, secondHandle;
};
struct Pair
{
    float x, y;
};
struct Parameters
{
    byte reserved[24];
    int frame;
    byte padding[12];
    Texture* texture;
    Pair transform[3];
    Texture* secondTexture;
    u32 constants[7];
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots[111];
        Texture* (*FindTexture)(MaterialSystem*, const char*, bool);
    }* methods;
};
struct TextureEntry
{
    byte reserved[24];
    void* view;
    byte padding[56];
};
extern "C" Context* g_Context_14D3F7F10;
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" s16 g_TexBase_141322F68;
extern "C" s16 g_CurTex_14D3F7F30;
extern "C" u16 g_FullFrameHandleBase_141322DF8;
extern "C" TextureEntry** g_TexturePages_167200588;
}

// @decomp va=0x14041ed80 symbol=UpdateShaderConstants_14041ED80 status=cleaned name=UpdateShaderConstants subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateShaderConstants_14041ED80(void*, const Parameters* params, DrawState* __restrict state)
{
    const u64 relative = static_cast<u32>(g_CurTex_14D3F7F30 - g_TexBase_141322F68);
    if (g_TexturePages_167200588[relative >> 7][relative & 127].view &&
        params->texture == g_MaterialSystem_14D40B378->methods->FindTexture(g_MaterialSystem_14D40B378, "_rt_FullFrameFB", true))
    {
        state->handle = static_cast<u16>(g_FullFrameHandleBase_141322DF8 + 32);
    }
    else
    {
        Texture* texture = params->texture;
        state->handle = texture->methods->GetHandle(texture, 0);
    }

    state->secondHandle = params->secondTexture->methods->GetHandle(params->secondTexture, 0);
    {
        MapData mapped;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, state->buffer, 0, 4, 0, &mapped);
        u32* constants = static_cast<u32*>(mapped.data);
        constants[1] = params->constants[1];
        constants[0] = params->constants[2];
        constants[2] = params->constants[5];
        constants[3] = params->constants[6];
        constants[4] = params->constants[3];
    }
    return g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, state->buffer, 0);
}
} // namespace src_m16

// --- Merged from zqrd_crc.cpp ---
namespace src_m17 {
// Rendering: computes a 64-bit CRC over a byte buffer.

extern "C" u64 g_CrcTable_14130e9c0[];
extern "C" u64 HashTail_140436180(const u8*, size_t, u64);

static FORCEINLINE size_t minsize(size_t a, size_t b) { return b < a ? b : a; }
static FORCEINLINE u64 CrcStep(u64 crc)
{
    const u64* t = g_CrcTable_14130e9c0;
    return t[0x700 + (crc >> 56)] ^
           t[0x600 + ((crc >> 48) & 255)] ^
           t[0x500 + ((crc >> 40) & 255)] ^
           t[0x400 + ((crc >> 32) & 255)] ^
           t[0x300 + ((crc >> 24) & 255)] ^
           t[0x200 + ((crc >> 16) & 255)] ^
           t[0x100 + ((crc >> 8) & 255)] ^
           t[crc & 255];
}

// @decomp va=0x1403ef520 symbol=Crc64_1403EF520 status=cleaned name=Crc64 subsys=rendering
extern "C" DECOMP_NOINLINE u64 Crc64_1403EF520(const u8* src, size_t count)
{
    size_t len = count;
    const u8* data = src;
    size_t prefix = minsize(-reinterpret_cast<size_t>(data) & 7, len);
    u64 crc = ~u64(0);
    if (prefix)
    {
        crc = HashTail_140436180(data, prefix, crc);
        data += prefix;
        len -= prefix;
    }
    while (len >= 8)
    {
        crc = CrcStep(crc) ^ *reinterpret_cast<const u64*>(data);
        data += 8;
        len -= 8;
    }
    if (len)
        crc = HashTail_140436180(data, len, crc);
    return CrcStep(crc);
}
} // namespace src_m17

// --- Merged from zqrd_display.cpp ---
namespace src_m18 {
// Rendering: removes a display entry.

namespace
{
struct CallbackList
{
    void** entries;
    u8 reserved[16];
    int count;
};
struct RenderState
{
    byte reserved[0x998];
    CallbackList displays;
};

extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

static FORCEINLINE int Find(const CallbackList& list, void* callback)
{
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == callback)
            return i;
    return -1;
}

static FORCEINLINE void Remove(CallbackList& list, void* callback)
{
    int index = Find(list, callback);
    if (index != -1)
    {
        s64 tail = list.count - index - 1;
        if (tail > 0)
            MoveBytes_14119E100(list.entries + index, list.entries + (index + 1), tail * sizeof(void*));
        --list.count;
    }
}
}

// @decomp va=0x1403c9a80 symbol=RemoveDisplay_1403C9A80 status=cleaned name=RemoveDisplay subsys=rendering
extern "C" DECOMP_NOINLINE void RemoveDisplay_1403C9A80(RenderState* self, void* display)
{
    Remove(self->displays, display);
}
} // namespace src_m18

// --- Merged from zqrd_draw.cpp ---
namespace src_m19 {
// Rendering: dispatches four-texture and downsample draw passes.

namespace
{
struct DrawState
{
    byte reserved[8];
    u64 combo;
    void* constantBuffer;
    byte padding2[96];
    u16 textureHandles[4];
};

struct HandleNode
{
    u16 reserved;
    u16 option;
    u32 padding;
    void** shader;
    u8 flags;
    byte padding2[15];
};

struct ShaderRecord
{
    u16 handle;
    u16 variants[23];
};

struct Context
{
    struct Methods
    {
        void* reserved[9];
        void (*SetPsShader)(Context*, void*, void*, u32);
        void* slot10;
        void (*SetVsShader)(Context*, void*, void*, u32);
        void* slots12[4];
        void (*SetPsConstants)(Context*, u32, u32, void* const*);
    }* methods;
};

extern "C" s16 g_ActiveShaderRecord_163FE9008;
extern "C" ShaderRecord g_ShaderRecords_163F18FCE[];
extern "C" HandleNode** g_ShaderPages_163F15228;
extern "C" u64 g_ShaderPageMeta_163F15234;
extern "C" void* g_CurrentVsShader_163F151D8;
extern "C" void* g_CurrentPsShader_163F151D0;
extern "C" u8 g_ShaderVariant_14171A08A;
extern "C" u64 g_ShaderVariantMask_14171AE78;
extern "C" Context* g_Context_14D3F7F10;
extern "C" bool Shader_SelectPS_1404189A0(int, int, u8*);
extern "C" void Shader_BindTextures_1404132D0(const u16*, size_t);
}

extern "C" void* g_ActiveBuffer_14D3F7F40;
extern "C" void* g_PendingBuffer_14D403150;
extern "C" volatile u32 g_PendingCount_14D403210;

static FORCEINLINE void BindShaderPair()
{
    const u16 handle = g_ShaderRecords_163F18FCE[g_ActiveShaderRecord_163FE9008].handle;
    u8 variant = 0xff;
    void* shader;
    if (handle == 0xffff)
    {
        shader = nullptr;
    }
    else
    {
        const u64 meta = g_ShaderPageMeta_163F15234;
        const int shift = static_cast<s32>(meta) >> 27;
        const s64 mask = static_cast<s64>(static_cast<s32>(static_cast<u32>(meta) << 5)) >> 5;
        const HandleNode& node = g_ShaderPages_163F15228[static_cast<u64>(handle) >> shift][static_cast<u64>(mask) & handle];
        void** shaders = node.shader;
        shader = shaders[0];
        if (node.flags & 2)
            shader = nullptr;
        else
            variant = *reinterpret_cast<u8*>(shaders + node.option);
    }

    if (g_CurrentVsShader_163F151D8 != shader)
    {
        g_CurrentVsShader_163F151D8 = shader;
        g_Context_14D3F7F10->methods->SetVsShader(g_Context_14D3F7F10, shader, nullptr, 0);
    }
    if (variant != g_ShaderVariant_14171A08A)
    {
        g_ShaderVariant_14171A08A = variant;
        g_ShaderVariantMask_14171AE78 = ~0ull;
    }
    if (Shader_SelectPS_1404189A0(0, 0, nullptr))
        g_Context_14D3F7F10->methods->SetPsShader(g_Context_14D3F7F10, g_CurrentPsShader_163F151D0, nullptr, 0);
}

// @decomp va=0x14041eba0 symbol=DrawDownsample4x4_14041EBA0 status=cleaned name=DrawDownsample4x4 subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawDownsample4x4_14041EBA0(void*, void*, void*, DrawState* state)
{
    BindShaderPair();
    Shader_BindTextures_1404132D0(state->textureHandles, 1);
    return static_cast<u32>(state->combo);
}

// @decomp va=0x14041c3c0 symbol=DrawFourTextures_14041C3C0 status=cleaned name=DrawFourTextures subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawFourTextures_14041C3C0(void*, void*, void*, DrawState* state)
{
    Shader_BindTextures_1404132D0(state->textureHandles, 4);
    BindShaderPair();
    return static_cast<u32>(state->combo);
}

// @decomp va=0x14041f200 symbol=DrawDownsample_14041F200 status=cleaned name=DrawDownsample subsys=rendering
extern "C" DECOMP_NOINLINE u64 DrawDownsample_14041F200(void*, void*, void*, DrawState* state)
{
    BindShaderPair();
    Shader_BindTextures_1404132D0(state->textureHandles, 1);
    const u64 combo = state->combo;
    if (combo & 1)
    {
        g_PendingBuffer_14D403150 = g_ActiveBuffer_14D3F7F40;
        const u32 count = g_PendingCount_14D403210;
        g_PendingCount_14D403210 = count <= 1 ? 1 : count;
    }
    return combo;
}
} // namespace src_m19

// --- Merged from zqrd_end.cpp ---
namespace src_m20 {
namespace
{
struct MappedResource
{
    byte* data;
    u32 pitch, depthPitch;
};
struct Context
{
    struct Methods
    {
        void* pad[14];
        int (*Map)(Context*, void*, u32, u32, u32, MappedResource*);
        void (*Unmap)(Context*, void*, u32);
    }* methods;
};
using Callback = void (*)(u32*, u32, void*);
struct Request
{
    Callback callback;
    void* user;
    u32 offset, size;
};
struct Readback
{
    u32 pixels[2][1024];
    Request requests[2][16];
    u32 sizes[2], counts[2], current;
    byte pad[28];
    void* textures[2];
};
struct Setting { byte pad[108]; int enabled; };
struct CommandBuffer { void* reserved; byte* data; u32 writeOffset; };
struct Command
{
    Callback execute;
    u32* data;
    u32 count;
    void* user;
};
extern "C" Setting* g_Disabled_141F036D8;
extern "C" Readback g_Readback_167206650;
extern "C" Context* g_Context_14D3F7F10;
extern "C" CommandBuffer* Reserve_1403DE660(void (*)(CommandBuffer*), u32, u32);
extern "C" void Play_14026AAC0(CommandBuffer*);
extern "C" u32 g_CommitHead_1635A7310;
extern "C" s64 g_CommitTail_1635A7318;
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

static FORCEINLINE u32 CounterAt(const u32* values, u64 indexBytes)
{
    return *reinterpret_cast<const u32*>(reinterpret_cast<const byte*>(values) + indexBytes);
}

static FORCEINLINE void Queue(Callback callback, u32* data, u32 count, void* user)
{
    auto* buffer = Reserve_1403DE660(Play_14026AAC0, sizeof(Command), alignof(Command) - 1);
    auto* cmd = reinterpret_cast<Command*>(buffer->data + buffer->writeOffset);
    memset(cmd, 0, sizeof(*cmd));
    cmd->execute = callback;
    cmd->data = data;
    cmd->count = count;
    cmd->user = user;
    u32 head = g_CommitHead_1635A7310 + sizeof(Command);
    u32 tail = u32(g_CommitTail_1635A7318);
    s64 delta = s64(head) - s64(tail);
    g_CommitHead_1635A7310 = head;
    _InterlockedExchangeAdd64(&g_CommitTail_1635A7318, delta);
}
}

// @decomp va=0x140415d70 symbol=EndFrame_140415D70 status=cleaned name=EndFrameReadback subsys=rendering
extern "C" DECOMP_NOINLINE void EndFrame_140415D70()
{
    auto& state = g_Readback_167206650;
    state.current = 1 - state.current;
    if (!g_Disabled_141F036D8->enabled)
    {
        if (state.sizes[state.current])
        {
            MappedResource mapped;
            auto* ctx = g_Context_14D3F7F10;
            if (ctx->methods->Map(ctx, state.textures[state.current], 0, 1, 0, &mapped) >= 0)
            {
                u32 offset = 0;
                byte* source = mapped.data;
                u32 pitch = mapped.pitch;
                u32 rows = state.sizes[state.current] / 32;
                for (u32 row = 0; row < rows; ++row)
                {
                    memcpy(state.pixels[state.current] + offset, source, 32 * sizeof(u32));
                    source += pitch;
                    offset += 32;
                }
                u32 remaining = state.sizes[state.current] - offset;
                if (remaining)
                    MoveBytes_14119E100(state.pixels[state.current] + offset, source, remaining * sizeof(u32));
                ctx = g_Context_14D3F7F10;
                ctx->methods->Unmap(ctx, state.textures[state.current], 0);
            }
        }

        u64 indexBytes = u64(state.current) * sizeof(u32);
        for (u32 i = 0; i < CounterAt(state.counts, indexBytes); ++i)
        {
            Request& item = state.requests[state.current][i];
            u64 address = reinterpret_cast<u64>(state.pixels[state.current]) + sizeof(u32) * item.offset;
            u32* data = reinterpret_cast<u32*>(address);
            if (item.offset == ~0u)
            {
                // Missing results are delivered as zeroes after the valid readback data.
                data = state.pixels[state.current] + CounterAt(state.sizes, indexBytes);
                memset(data, 0, item.size * sizeof(u32));
            }
            Queue(item.callback, data, item.size, item.user);
            indexBytes = u64(state.current) * sizeof(u32);
        }
    }
    state.counts[state.current] = 0;
    state.sizes[state.current] = 0;
}
} // namespace src_m20

// --- Merged from zqrd_entries.cpp ---
namespace src_m21 {
// CUtlMemory / CUtlVector growth and insertion helpers.


namespace
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct TailStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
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

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                   // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(need);
        m_Size += num;
    }

};

extern "C" TailVector<8> g_RenderEntries_163F0F330;

}

// @decomp va=0x1403c97a0 symbol=AddRenderEntry_1403C97A0 status=cleaned name=AddRenderEntry subsys=rendering
extern "C" DECOMP_NOINLINE void AddRenderEntry_1403C97A0(void*, void* value)
{
    int index = g_RenderEntries_163F0F330.m_Size;
    g_RenderEntries_163F0F330.AddMultipleToTail(1);
    reinterpret_cast<void**>(g_RenderEntries_163F0F330.m_Memory.m_pMemory)[index] = value;
}
} // namespace src_m21

// --- Merged from zqrd_finish.cpp ---
namespace src_m22 {
namespace
{
struct QueryData { u64 frequency; int disjoint; };
struct Context
{
    struct Methods
    {
        void* slots[29];
        int (*GetData)(Context*, void*, void*, u32, u32);
    }* methods;
};
struct Settings { byte pad[108]; int mode; };
extern "C" void* g_Frames_1671FC660[];
extern "C" u32 g_Frame_1671FC768;
extern "C" void Render_EndFrameFence_140407BC0();
extern "C" void RecordFrameTime_140403770();
extern "C" void EndFrame_140415D70();
extern "C" Context* g_Context_14D3F7F10;
struct QueryState { u32 counts[2]; u32 index; };
extern "C" QueryState g_State_14D3FD058;
extern "C" void* g_DisjointQueries_14D3FC848[2];
extern "C" void* g_Timestamps_14D3FC858[2][64];
extern "C" u64* g_Results_14D3FCC58[2][64];
extern "C" Settings* g_Settings_141985BE8;
extern "C" void RenderImpl_1403DE820();
extern "C" u32 g_FrameCount_1635A728C;
extern "C" volatile long g_Pending_1635A7290;
extern "C" volatile s64 g_Signal_167F4B600;
extern "C" void Notify_14045A160(int);
}

// @decomp va=0x1403de970 symbol=FinishFrame_1403DE970 status=cleaned name=FinishFrame subsys=rendering
extern "C" DECOMP_NOINLINE void FinishFrame_1403DE970()
{
    if (g_Frames_1671FC660[g_Frame_1671FC768])
    {
        Render_EndFrameFence_140407BC0();
        RecordFrameTime_140403770();
        EndFrame_140415D70();

        // Read timestamps from the previous frame and convert ticks to microseconds.
        u32 index = g_State_14D3FD058.index ^ 1;
        if (g_State_14D3FD058.counts[index])
        {
            QueryData data;
            int status = g_Context_14D3F7F10->methods->GetData(g_Context_14D3F7F10,
                g_DisjointQueries_14D3FC848[index], &data, sizeof(data), 1);
            if (!data.disjoint && status >= 0 && data.frequency)
            {
                auto* queries = g_Timestamps_14D3FC858[index];
                for (u32 i = 0; i < g_State_14D3FD058.counts[index]; ++i)
                {
                    u64 time;
                    g_Context_14D3F7F10->methods->GetData(g_Context_14D3F7F10,
                        queries[i], &time, sizeof(time), 1);
                    *g_Results_14D3FCC58[index][i] = time * 1000000 / data.frequency;
                }
            }
            else
            {
                for (u32 i = 0; i < g_State_14D3FD058.counts[index]; ++i)
                    *g_Results_14D3FCC58[index][i] = 0;
            }
            g_State_14D3FD058.counts[index] = 0;
        }
        g_State_14D3FD058.index ^= 1;
    }
    if (g_Settings_141985BE8->mode == 1)
        RenderImpl_1403DE820();
    ++g_FrameCount_1635A728C;
    if (_InterlockedExchange(&g_Pending_1635A7290, 0))
    {
        if (_InterlockedAnd64(&g_Signal_167F4B600, ~1ll) & 1)
            Notify_14045A160(1);
    }
}
} // namespace src_m22

// --- Merged from zqrd_global.cpp ---
namespace src_m23 {
// Rendering: removes a global display entry.

namespace
{
struct CallbackList
{
    void** entries;
    u8 reserved[16];
    int count;
};
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

static FORCEINLINE int Find(const CallbackList& list, void* callback)
{
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == callback)
            return i;
    return -1;
}

static FORCEINLINE void Remove(CallbackList& list, void* callback)
{
    int index = Find(list, callback);
    if (index != -1)
    {
        s64 tail = list.count - index - 1;
        if (tail > 0)
            MoveBytes_14119E100(list.entries + index, list.entries + (index + 1), tail * sizeof(void*));
        --list.count;
    }
}
}

extern "C" CallbackList g_Displays_163F0F330;

// @decomp va=0x1403c9900 symbol=RemoveGlobalDisplay_1403C9900 status=cleaned name=RemoveGlobalDisplay subsys=rendering
extern "C" DECOMP_NOINLINE void RemoveGlobalDisplay_1403C9900(void*, void* display)
{
    Remove(g_Displays_163F0F330, display);
}
} // namespace src_m23
