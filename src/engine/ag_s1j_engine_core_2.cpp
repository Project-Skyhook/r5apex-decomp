// Source Engine: Engine core string cleanup, map material teardown, BSP lump reading,
// raw buffer detachment, COM_Parse tokenizer, hunk info query, and model material checks.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
// ---------------------------------------------------------------------------
// Shared allocator interface (IMemAlloc)
// ---------------------------------------------------------------------------
struct IMemAllocVtbl
{
    void* pad00;
    void* (__fastcall* Alloc)(void* self, size_t n); // +0x08
    void* pad10[3];
    void  (__fastcall* Free)(void* self, void* p);   // +0x28
};

struct IMemAlloc
{
    IMemAllocVtbl* vtbl;
};

struct IMemAllocAlt
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static DECOMP_FORCEINLINE IMemAlloc* GetMemAlloc()
{
    IMemAlloc* m = g_pMemAlloc_14D40B538;
    if (!m)
    {
        m = CreateMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = m;
    }
    return m;
}

static DECOMP_FORCEINLINE void FreeWithGlobalAlloc(void* data)
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    reinterpret_cast<IMemAllocAlt*>(g_pMemAlloc_14D40B538)->Free(data);
}

// ---------------------------------------------------------------------------
// 0x1401e12a0: EngineString_Reset (std::string SSO reset & aligned dealloc)
// ---------------------------------------------------------------------------
struct EngineString
{
    union
    {
        char local[16];
        char* heap;
    };
    size_t length;
    size_t capacity;
};

extern "C" void SizedDelete_14117FCF0(void* ptr, size_t bytes);
extern "C" __declspec(noreturn) void InvalidParameter_1411BABF4();

static DECOMP_FORCEINLINE void DeallocateStringBuffer(void* ptr, size_t bytes)
{
    if (bytes >= 4096)
    {
        const uintptr_t userPtr = reinterpret_cast<uintptr_t>(ptr);
        const uintptr_t containerPtr = reinterpret_cast<uintptr_t*>(userPtr)[-1];
        bytes += 39;
        const uintptr_t backShift = userPtr - containerPtr;
        if (backShift < sizeof(void*) || backShift > 39)
            InvalidParameter_1411BABF4();
        ptr = reinterpret_cast<void*>(containerPtr);
    }
    SizedDelete_14117FCF0(ptr, bytes);
}

// ---------------------------------------------------------------------------
// 0x14024b750 / 0x14024bb50: Map material / render context cleanup
// ---------------------------------------------------------------------------
struct MapRenderBuffer
{
    void* data;
    u8 reserved[0x18];
};

struct MapVertexData
{
    void* handle;
    u8 reserved[0x28];
};

struct MapVertexStream
{
    u8 pad[0x18];
    void* handle;
    u8 reserved[0x10];
};

struct MapBufferEntry
{
    void* reserved;
    void* data;
    u8 pad[0x10];
};

struct IMatRenderContext
{
    struct Methods
    {
        void* addRef;
        void (*Release)(IMatRenderContext*);
        void* reserved0[76];
        void (*ClearVertexData)(IMatRenderContext*, MapVertexData*);
        void* reserved1;
        void (*ClearBuffer)(IMatRenderContext*, MapRenderBuffer*);
    }* methods;
};

struct IMaterialSystem
{
    struct Methods
    {
        void* reserved0[75];
        void* (*GetTransientAllocator)(IMaterialSystem*, int);
        void* reserved1[50];
        IMatRenderContext* (*GetRenderContext)(IMaterialSystem*);
    }* methods;
};

struct CMatRenderContextPtr
{
    IMatRenderContext* ctx;
    DECOMP_FORCEINLINE explicit CMatRenderContextPtr(IMatRenderContext* p) : ctx(p) {}
    DECOMP_FORCEINLINE ~CMatRenderContextPtr()
    {
        if (ctx)
            ctx->methods->Release(ctx);
    }
};

extern "C" IMaterialSystem* g_pMaterialSystem_14D40B378;
extern "C" MapVertexData g_MapVertexData_14B37BD40;
extern "C" MapRenderBuffer g_MapVertexBuffer_14B37BD68;
extern "C" MapVertexStream g_MapVertexStreams_14B37BD80[4];
extern "C" MapVertexData g_MapInstancedData_14B37C3A8;
extern "C" MapVertexData g_MapOverlayData_14B37C4C8;
extern "C" u32 g_MapBufferCount_14B37BF80;
extern "C" MapBufferEntry* g_pMapBuffers_14B37BF88;
extern "C" void* g_pMapBufferStorage_14B37BCB8;
extern "C" void* g_pMapScratch_14B37BD18;
extern "C" u32 g_MapScratchCount_14B37BD24;

// ---------------------------------------------------------------------------
// 0x1401dfed0: BSP lump reader
// ---------------------------------------------------------------------------
struct BspLump
{
    u32 offset;
    u32 length;
    u32 version;
    u32 unpackedLength;
};

struct BspHeader
{
    s32 magic;
    s32 version;
    s32 revision;
    u32 lastLump;
    BspLump lumps[];

    DECOMP_FORCEINLINE BspLump* GetLump(s32 index)
    {
        return static_cast<u32>(index) > lastLump ? nullptr : &lumps[index];
    }
};

struct BspByteBuffer
{
    u8* data;
    u32 count;
    u32 capacity;
    size_t reserved;
    struct Allocator
    {
        void* (*Allocate)(Allocator*, size_t, s32);
        void (*Release)(Allocator*, void*);
    }* allocator;

    DECOMP_FORCEINLINE void Resize(u32 newSize)
    {
        const u32 oldCap = capacity;
        if (newSize > oldCap)
        {
            u8* replacement = static_cast<u8*>(allocator->Allocate(allocator, newSize, alignof(u8)));
            for (u32 i = 0; i < oldCap; ++i)
                replacement[i] = data[i];
            u8* previous = data;
            Allocator* owner = allocator;
            if (previous)
                owner->Release(owner, previous);
            data = replacement;
            capacity = newSize;
        }
        count = newSize;
    }
};

extern "C" BspHeader* g_pBspHeader_14832D538;
extern "C" bool g_BspLumpLoaded_148185490[];
extern "C" void* BSP_DecompressLump_1401DC3F0(void* src, u32 unpackedSize);

// ---------------------------------------------------------------------------
// 0x140269550: RawBufVec_DetachGrow
// ---------------------------------------------------------------------------
struct RawBufVec
{
    void* data;
    size_t size;
    s64 growSize;
};

// ---------------------------------------------------------------------------
// 0x140210750: COM_Parse
// ---------------------------------------------------------------------------
extern "C" u8 g_ComParseAlt_14B37BF84;
extern "C" u8 g_ComSpecialA_1662E24A0[256];
extern "C" u8 g_ComSpecialB_1662C9D00[256];
extern "C" char g_ComToken_14B37B8A0[1024];

// ---------------------------------------------------------------------------
// 0x140205970: CEngineClient_GetHunkInfo
// ---------------------------------------------------------------------------
extern "C" u32 g_HunkSize_14B37BF98;
extern "C" const char* g_HunkName_14B37BF90;
extern "C" s32 g_HunkActive_14B37BE44;
extern "C" u32 Engine_GetHunkSize_1402702D0();

// ---------------------------------------------------------------------------
// 0x140258530: CModelInfoClient_IsUniformMaterial
// ---------------------------------------------------------------------------
struct MaterialInterface
{
    s32 (*IsUniform)(void* self);
};

struct ModelSurfaceMatSlot
{
    void* pad00;
    void* pad08;
    MaterialInterface** material;
};

struct ModelSurfaceMatTable
{
    u8 pad00[0x78];
    ModelSurfaceMatSlot* entries;
};

struct ModelSurfaceInfo
{
    u8 pad00[0x140];
    ModelSurfaceMatTable* table;
    u32 first;
    u32 count;
};
} // namespace

// Releases any heap buffer backing an EngineString and resets it to empty SSO state.
// @decomp va=0x1401e12a0 symbol=EngineString_Reset status=cleaned name=sub_1401e12a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineString_Reset(EngineString* dest)
{
    if (dest->capacity >= 16)
        DeallocateStringBuffer(dest->heap, dest->capacity + 1);
    dest->length = 0;
    dest->capacity = 15;
    dest->local[0] = '\0';
}

// Clears map vertex buffers and vertex stream handles on the active render context.
// @decomp va=0x14024b750 symbol=Map_ClearMaterialData status=cleaned name=sub_14024b750 subsys=engine_core
extern "C" DECOMP_NOINLINE void Map_ClearMaterialData()
{
    CMatRenderContextPtr renderCtx(g_pMaterialSystem_14D40B378->methods->GetRenderContext(g_pMaterialSystem_14D40B378));
    if (g_MapVertexBuffer_14B37BD68.data)
        renderCtx.ctx->methods->ClearBuffer(renderCtx.ctx, &g_MapVertexBuffer_14B37BD68);
    if (g_MapVertexData_14B37BD40.handle)
        renderCtx.ctx->methods->ClearVertexData(renderCtx.ctx, &g_MapVertexData_14B37BD40);
    const bool transient = g_pMaterialSystem_14D40B378->methods->GetTransientAllocator(g_pMaterialSystem_14D40B378, 0) != nullptr;
    for (u32 i = 0; i < 4; ++i)
    {
        if (g_MapVertexStreams_14B37BD80[i].handle)
        {
            if (transient)
                g_MapVertexStreams_14B37BD80[i].handle = nullptr;
            else
                renderCtx.ctx->methods->ClearVertexData(renderCtx.ctx, reinterpret_cast<MapVertexData*>(&g_MapVertexStreams_14B37BD80[i]));
        }
    }
}

// Releases map instanced/overlay vertex data and frees map material buffer allocations.
// @decomp va=0x14024bb50 symbol=Map_FreeMaterialData status=cleaned name=sub_14024bb50 subsys=engine_core
extern "C" DECOMP_NOINLINE void Map_FreeMaterialData()
{
    CMatRenderContextPtr renderCtx(g_pMaterialSystem_14D40B378->methods->GetRenderContext(g_pMaterialSystem_14D40B378));
    if (g_MapInstancedData_14B37C3A8.handle)
        renderCtx.ctx->methods->ClearVertexData(renderCtx.ctx, &g_MapInstancedData_14B37C3A8);
    if (g_MapOverlayData_14B37C4C8.handle)
        renderCtx.ctx->methods->ClearVertexData(renderCtx.ctx, &g_MapOverlayData_14B37C4C8);
    if (g_pMapBuffers_14B37BF88)
    {
        for (u32 i = 0; i < g_MapBufferCount_14B37BF80; ++i)
        {
            if (g_pMapBuffers_14B37BF88[i].data)
                renderCtx.ctx->methods->ClearBuffer(renderCtx.ctx, reinterpret_cast<MapRenderBuffer*>(&g_pMapBuffers_14B37BF88[i]));
        }
        IMemAlloc* alloc = GetMemAlloc();
        alloc->vtbl->Free(alloc, g_pMapBuffers_14B37BF88);
        g_pMapBuffers_14B37BF88 = nullptr;
    }
    g_MapBufferCount_14B37BF80 = 0;
    if (g_pMapBufferStorage_14B37BCB8)
    {
        IMemAlloc* alloc = GetMemAlloc();
        alloc->vtbl->Free(alloc, g_pMapBufferStorage_14B37BCB8);
        g_pMapBufferStorage_14B37BCB8 = nullptr;
    }
    g_pMapScratch_14B37BD18 = nullptr;
    g_MapScratchCount_14B37BD24 = 0;
}

// Reads a BSP lump into the target byte buffer, decompressing it when packed.
// @decomp va=0x1401dfed0 symbol=BSP_ReadLumpBytes status=cleaned name=sub_1401dfed0 subsys=engine_core
extern "C" DECOMP_NOINLINE void BSP_ReadLumpBytes(void*, s32 index, BspByteBuffer* buffer)
{
    BspLump* source = g_pBspHeader_14832D538->GetLump(index);
    buffer->Resize(source->length);
    u8* output = buffer->data;
    g_BspLumpLoaded_148185490[index] = true;
    BspHeader* header = g_pBspHeader_14832D538;
    BspLump* lump = header->GetLump(index);
    u32 len = lump->length;
    u8* bytes = reinterpret_cast<u8*>(header) + lump->offset;
    if (lump->unpackedLength)
    {
        bytes = static_cast<u8*>(BSP_DecompressLump_1401DC3F0(bytes, lump->unpackedLength));
        len = lump->unpackedLength;
    }
    memcpy(output, bytes, len);
    if (lump->unpackedLength)
        FreeWithGlobalAlloc(bytes);
}

// Converts an externally owned raw buffer vector into a heap-allocated growable buffer.
// @decomp va=0x140269550 symbol=RawBufVec_DetachGrow status=cleaned name=sub_140269550 subsys=engine_core
extern "C" DECOMP_NOINLINE void RawBufVec_DetachGrow(RawBufVec* self, s64 newGrow)
{
    if (self->growSize >= 0)
        return;
    const size_t sz = self->size;
    self->growSize = newGrow;
    if (sz)
    {
        IMemAlloc* m = GetMemAlloc();
        void* p = m->vtbl->Alloc(m, sz);
        memcpy(p, self->data, sz);
        self->data = p;
    }
    else
    {
        self->data = nullptr;
    }
}

// Standard Source engine script/config token parser into g_ComToken.
// @decomp va=0x140210750 symbol=COM_Parse status=cleaned name=sub_140210750 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* COM_Parse(const char* data)
{
    const u8* special = !g_ComParseAlt_14B37BF84 ? g_ComSpecialA_1662E24A0 : g_ComSpecialB_1662C9D00;
    s32 len = 0;
    g_ComToken_14B37B8A0[0] = '\0';
    if (!data)
        return nullptr;
skipwhite:
    u8 c;
    while ((c = static_cast<u8>(*data)) <= ' ')
    {
        if (c == 0)
            return nullptr;
        ++data;
    }
    if (c == '/' && data[1] == '/')
    {
        while (*data && *data != '\n')
            ++data;
        goto skipwhite;
    }
    if (c == '"')
    {
        ++data;
        while (true)
        {
            c = static_cast<u8>(*data++);
            if (c == '"' || !c)
            {
                g_ComToken_14B37B8A0[len] = '\0';
                return data;
            }
            g_ComToken_14B37B8A0[len++] = static_cast<char>(c);
        }
    }
    if (special[c])
    {
        g_ComToken_14B37B8A0[0] = static_cast<char>(c);
        g_ComToken_14B37B8A0[1] = '\0';
        return data + 1;
    }
    do
    {
        g_ComToken_14B37B8A0[len++] = static_cast<char>(c);
        c = static_cast<u8>(*++data);
        if (special[c])
            break;
    } while (c > ' ');
    g_ComToken_14B37B8A0[len] = '\0';
    return data;
}

// Populates hunk memory descriptor metadata for engine diagnostics.
// @decomp va=0x140205970 symbol=CEngineClient_GetHunkInfo status=cleaned name=CEngineClient::vfunc_313 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CEngineClient_GetHunkInfo(void*, const void** outInfo)
{
    if (!outInfo)
        return 0;
    const u32 sz = Engine_GetHunkSize_1402702D0();
    g_HunkName_14B37BF90 = "Hunk";
    g_HunkSize_14B37BF98 = sz;
    g_HunkActive_14B37BE44 = 1;
    *outInfo = &g_HunkName_14B37BF90;
    return 1;
}

// Returns non-zero if all surface slots share a single material and it passes its check.
// @decomp va=0x140258530 symbol=CModelInfoClient_IsUniformMaterial status=cleaned name=CModelInfoClient::vfunc_20 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 CModelInfoClient_IsUniformMaterial(void*, const ModelSurfaceInfo* info)
{
    ModelSurfaceMatSlot* base = info->table->entries;
    MaterialInterface** mat = base[info->first].material;
    for (u32 i = 1; i < info->count; ++i)
    {
        if (base[info->first + i].material != mat)
            return 0;
    }
    return (*mat)->IsUniform(mat);
}
