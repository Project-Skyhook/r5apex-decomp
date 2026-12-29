// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// --- Merged from zqrd_handles.cpp ---
namespace src_m0 {
namespace
{
struct Page { byte data[0x2c10]; };
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, size_t);
    void (*Free)(Allocator*, void*);
};
extern "C" Allocator g_Allocator_14171C180;
extern "C" Page** g_TexturePages_167200588;
extern "C" u32 g_Used_167200560, g_PageCount_167200564;
extern "C" u64 g_Available_167200568[4];
extern "C" u64 AllocateFromPage_140412C50(u16*, u64, u64);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140412d40 symbol=AllocateHandles_140412D40 status=cleaned name=AllocateHandles subsys=rendering
extern "C" DECOMP_NOINLINE void AllocateHandles_140412D40(u16* out, u64 count)
{
    g_Used_167200560 += u32(count);
    u64 done = 0;
    for (size_t word = 0; word < 4; ++word)
    {
        while (u64 bits = g_Available_167200568[word])
        {
            // Count the zeroes below the first available page bit.
            u64 index = 64 * word + u32(__popcnt64((bits - 1) & ~bits));
            done += AllocateFromPage_140412C50(out + done, count - done, index);
            if (done == count)
                return;
        }
    }
    auto& alloc = g_Allocator_14171C180;
    do
    {
        if (!(g_PageCount_167200564 & 31))
        {
            u64 capacity;
            _addcarry_u64(0, 0, g_PageCount_167200564 + 32, &capacity);
            auto** pages = static_cast<Page**>(alloc.Allocate(&alloc,
                capacity * sizeof(Page*), alignof(Page*)));
            if (g_TexturePages_167200588)
            {
                MoveBytes_14119E100(pages, g_TexturePages_167200588, g_PageCount_167200564 * sizeof(Page*));
                if (g_TexturePages_167200588)
                    alloc.Free(&alloc, g_TexturePages_167200588);
            }
            g_TexturePages_167200588 = pages;
        }
        Page* page = static_cast<Page*>(alloc.Allocate(&alloc, sizeof(Page), 0));
        memset(page, 0, sizeof(Page));
        u64 index = g_PageCount_167200564++;
        g_TexturePages_167200588[index] = page;
        g_Available_167200568[index >> 6] |= 1ull << (index & 63);
        done += AllocateFromPage_140412C50(out + done, count - done, index);
    } while (done != count);
}
} // namespace src_m0

// --- Merged from zqrd_highlight.cpp ---
namespace src_m1 {
namespace
{
extern "C" int g_TexFreeCounter_14D403070;
extern "C" void AllocTexHandles_140412D40(u16* out, s32 count);
extern "C" void CreateTex_1404126D0(u16 handle, u32 w, u32 h, u32 depth, u32 fmt, u32 mip, u32 a7, u32 a8, u32 flags, void* a10, s32 a11, const char* name, u8 a13);
extern "C" void ClearRTSlot_140411680(int slot, u16 val);

static FORCEINLINE u16 CreateTarget(u32 w, u32 h, u32 fmt, u32 flags, const char* name, u8 mode)
{
    ++g_TexFreeCounter_14D403070;
    u16 tex;
    AllocTexHandles_140412D40(&tex, 1);
    const u16 handle = tex;
    CreateTex_1404126D0(handle, w, h, 1, fmt, 1, 0, 1, flags, nullptr, -1, name, mode);
    return handle;
}
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* slots[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Entry { byte pad[78]; u16 flags; byte tail[8]; };
struct Highlight
{
    void *header, *objects, *objectsView, *tiles, *tilesView, *tilesWrite, *ids, *idsView;
    u16 id, color, depth, horizontal, vertical, width, height, columns, rows;
};
struct BufferDesc { u32 bytes, usage, flags, access, misc, stride; };
struct ViewDesc { u32 format, dimension, start, count, flags; };
struct Data { void* data; u32 pitch, depth; };
struct Device
{
    struct Methods
    {
        void* slots[3];
        int (*Create)(Device*, BufferDesc*, Data*, void**);
        void* slots2[3];
        int (*Read)(Device*, void*, ViewDesc*, void**);
        int (*Write)(Device*, void*, ViewDesc*, void**);
    }* methods;
};
extern "C" Device* g_Device_14D3F7F08;
extern "C" Entry** g_TexturePages_167200588;
extern "C" short g_TextureBase_141322F68;
extern "C" u32 g_Width_14D3F7F50, g_Height_14D3F7F54;
extern "C" void* AllocHlBuf_1403EF6E0(u32,u32,u32);

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

}

// @decomp va=0x1403f63c0 symbol=InitHighlight_1403F63C0 status=cleaned name=InitHighlight subsys=rendering
extern "C" DECOMP_NOINLINE void InitHighlight_1403F63C0(Highlight* out, bool doubleSize)
{
    u32 w = _mm_cvtsi128_si32(_mm_cvtsi32_si128(g_Width_14D3F7F50)) * (1 + doubleSize), h = _mm_cvtsi128_si32(_mm_cvtsi32_si128(g_Height_14D3F7F54)) * (1 + doubleSize);
    out->width = w;
    out->height = h;
    out->columns = (w+31)/32;
    out->rows = (h+31)/32;
    out->header = AllocHlBuf_1403EF6E0(160,0,2);
    out->id = CreateTarget(w,h,62,0x80080002,"highlight_IDBuffer",13);
    out->color = CreateTarget(w,h,0,0x800a0002,"highlight_ColorBuffer",13);
    out->depth = CreateTarget(w,h,49,0x80080008,"highlight_ZBuffer",22);
    out->horizontal = CreateTarget(w,h,62,0x80080002,"highlight_GatherHorizontalBuffer",13);
    out->vertical = CreateTarget(w,h,64,0x80080002,"highlight_GatherVerticalBuffer",13);
    ClearRTSlot_140411680(37,out->depth);
    u64 index = u32(s16(out->color)-g_TextureBase_141322F68);
    auto& flags = g_TexturePages_167200588[index >> 7][index & 127].flags;
    flags &= ~2;
    flags |= 1;
    u32 count = _mm_cvtsi128_si32(_mm_cvtsi32_si128(out->columns)) * out->rows;
    Memory();
    u32* ids = static_cast<u32*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538,count*sizeof(u32)));
    // Pack x and the vertically flipped tile row into a 32-bit index.
    for (u32 i=0; i<count; ++i)
    {
        u16 rows = out->rows;
        u16 y = i/out->columns;
        u16 x = u16(i) - u16(y*out->columns);
        ids[i] = (((rows<<16) - ((u32(y)<<16)+65536u))) | x;
    }
    // Reuse two descriptor slots across buffer and view creation.
    union Description { BufferDesc buffer; ViewDesc view; Data data; };
    struct { Description first, second; } scratch;
    scratch.first.buffer.bytes = count*4;
    scratch.first.buffer.usage = 0;
    scratch.first.buffer.flags = 136;
    scratch.first.buffer.access = 0;
    scratch.first.buffer.misc = 0;
    scratch.first.buffer.stride = 0;
    g_Device_14D3F7F08->methods->Create(g_Device_14D3F7F08,&scratch.first.buffer,nullptr,&out->tiles);
    scratch.second.view.format = 42;
    scratch.second.view.dimension = 1;
    scratch.second.view.start = 0;
    scratch.second.view.count = count;
    scratch.second.view.flags = 0;
    g_Device_14D3F7F08->methods->Read(g_Device_14D3F7F08,out->tiles,&scratch.second.view,&out->tilesView);
    scratch.first.view.format = 42;
    scratch.first.view.dimension = 1;
    scratch.first.view.start = 0;
    scratch.first.view.count = count;
    scratch.first.view.flags = 0;
    g_Device_14D3F7F08->methods->Write(g_Device_14D3F7F08,out->tiles,&scratch.first.view,&out->tilesWrite);
    scratch.second.buffer.bytes = count*4;
    scratch.second.buffer.usage = 1;
    scratch.second.buffer.flags = 8;
    scratch.second.buffer.access = 0;
    scratch.second.buffer.misc = 0;
    scratch.second.buffer.stride = 0;
    scratch.first.data.data = ids;
    scratch.first.data.pitch = count*4;
    scratch.first.data.depth = count*4;
    g_Device_14D3F7F08->methods->Create(g_Device_14D3F7F08,&scratch.second.buffer,&scratch.first.data,&out->ids);
    scratch.second.view.format = 42;
    scratch.second.view.dimension = 1;
    scratch.second.view.start = 0;
    scratch.second.view.count = u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(out->columns)))*out->rows;
    scratch.second.view.flags = 0;
    g_Device_14D3F7F08->methods->Read(g_Device_14D3F7F08,out->ids,&scratch.second.view,&out->idsView);
    Memory();
    g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538,ids);
    scratch.second.buffer.bytes = 0x3000;
    scratch.second.buffer.usage = 2;
    scratch.second.buffer.flags = 8;
    scratch.second.buffer.access = 0x10000;
    scratch.second.buffer.misc = 64;
    scratch.second.buffer.stride = 48;
    g_Device_14D3F7F08->methods->Create(g_Device_14D3F7F08,&scratch.second.buffer,nullptr,&out->objects);
    scratch.second.view.format = 0;
    scratch.second.view.dimension = 1;
    scratch.second.view.start = 0;
    scratch.second.view.count = 256;
    scratch.second.view.flags = 0;
    g_Device_14D3F7F08->methods->Read(g_Device_14D3F7F08,out->objects,&scratch.second.view,&out->objectsView);
}
} // namespace src_m1

// --- Merged from zqrd_input_layout.cpp ---
namespace src_m2 {
// Rendering: looks up and binds a cached vertex input layout.
#define NOMINMAX

namespace
{
struct LayoutCache
{
    void* inputElements[256];
    void* inputBytecode[256];
    u8 reserved[0x400];
    s16 first[256];
    s16 next[1024];
    void* shaders[1024];
    void* layouts[1024];
};
struct DeviceContext
{
    void** methods;
};
extern "C" LayoutCache g_LayoutCache_163F0F3D0;
extern "C" u8 g_ShaderLayout_14171A08A;
extern "C" void* g_ActiveShader_14171AE78;
extern "C" int g_NextLayout_163F1537C;
extern "C" void* g_ActiveLayout_14D3FC738;
extern "C" DeviceContext* g_pD3D11Ctx_14d3f7f10;
extern "C" void* CreateInputLayout_1404184D0(ptrdiff_t, void*, void*);
}

// @decomp va=0x140418ae0 symbol=BindCachedInputLayout_140418AE0 status=cleaned name=BindCachedInputLayout subsys=rendering
extern "C" DECOMP_NOINLINE void BindCachedInputLayout_140418AE0(void* shader)
{
    const size_t format = g_ShaderLayout_14171A08A;
    g_ActiveShader_14171AE78 = shader;
    s16* link = &g_LayoutCache_163F0F3D0.first[format];
    s16 index = *link;
    while (index != -1)
    {
        if (g_LayoutCache_163F0F3D0.shaders[index] == shader)
        {
            auto* context = g_pD3D11Ctx_14d3f7f10;
            void* inputLayout = g_LayoutCache_163F0F3D0.layouts[index];
            g_ActiveLayout_14D3FC738 = inputLayout;
            return reinterpret_cast<void (*)(DeviceContext*, void*)>(context->methods[0x88 / 8])(context, inputLayout);
        }
        link = &g_LayoutCache_163F0F3D0.next[index];
        index = *link;
    }

    const s16 slot = *reinterpret_cast<volatile s16*>(&g_NextLayout_163F1537C);
    ++g_NextLayout_163F1537C;
    *link = slot;
    g_LayoutCache_163F0F3D0.shaders[slot] = shader;
    g_LayoutCache_163F0F3D0.next[slot] = -1;
    void* inputLayout = CreateInputLayout_1404184D0(slot, g_LayoutCache_163F0F3D0.inputElements[format],
        g_LayoutCache_163F0F3D0.inputBytecode[format]);
    auto* context = g_pD3D11Ctx_14d3f7f10;
    g_LayoutCache_163F0F3D0.layouts[slot] = inputLayout;
    g_ActiveLayout_14D3FC738 = inputLayout;
    return reinterpret_cast<void (*)(DeviceContext*, void*)>(context->methods[0x88 / 8])(context, inputLayout);
}
} // namespace src_m2

// --- Merged from zqrd_material.cpp ---
namespace src_m3 {
// Rendering: updates a material record.

namespace
{
struct Material
{
    struct Methods
    {
        void* slots[11];
        void* (*GetId)(Material*);
    }* methods;
};
struct Context
{
    struct Methods
    {
        void* slots[191];
        Material* (*GetMaterial)(Context*);
    }* methods;
    byte pad[16];
    void* selection;
};
extern "C" Material* g_Material_141989BE0;
}

// @decomp va=0x1403d3c90 symbol=UpdateMaterial_1403D3C90 status=cleaned name=UpdateMaterial subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateMaterial_1403D3C90(Context* self, void* selection)
{
    if (self->selection != selection)
        self->selection = selection;
    Material* current = self->methods->GetMaterial(self);
    if (g_Material_141989BE0 == current)
        return;
    if (g_Material_141989BE0 && current)
    {
        void* id = current->methods->GetId(current);
        if (g_Material_141989BE0->methods->GetId(g_Material_141989BE0) == id)
            return;
    }
    g_Material_141989BE0 = current;
}
} // namespace src_m3

// --- Merged from zqrd_material_tree.cpp ---
namespace src_m4 {
// Rendering: inserts a named entry into the material tree.


namespace
{
struct Entry { const char* key; void* value; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    long long grow;
    u16 root, count, free, last;
};
extern "C" Node* LookupEntry_1403E7710(Tree*, u16);
extern "C" u16 Allocate_1401B5280(Tree*);
extern "C" char* CopyString_1401B3310(const char*);
extern "C" void Tree_InsertRebalanceShort_1403E8290(Tree*, u16);
}

// @decomp va=0x1403e6a30 symbol=InsertTreeEntry_1403E6A30 status=cleaned name=InsertTreeEntry subsys=rendering
extern "C" DECOMP_NOINLINE u16 InsertTreeEntry_1403E6A30(Tree* tree, const char* key, void* const* value)
{
    constexpr u16 invalid = 0xffff;
    Entry entry = {CopyString_1401B3310(key), *value};
    u16 parent = invalid;
    bool left = false;
    u16 i = tree->root;
    while (i != invalid)
    {
        parent = i;
        const bool less = tree->less(&entry, &tree->nodes[i].entry);
        Node* links = LookupEntry_1403E7710(tree, i);
        if (less)
        {
            i = links->left;
            left = true;
        }
        else
        {
            i = links->right;
            left = false;
        }
    }
    i = Allocate_1401B5280(tree);
    Node& node = tree->nodes[i];
    node.parent = parent;
    node.left = node.right = invalid;
    node.color = 0;
    if (parent != invalid)
    {
        if (left)
            tree->nodes[parent].left = i;
        else
            tree->nodes[parent].right = i;
    }
    else
        tree->root = i;
    Tree_InsertRebalanceShort_1403E8290(tree, i);
    ++tree->count;
    Entry& target = tree->nodes[i].entry;
    target.key = entry.key;
    target.value = entry.value;
    return i;
}
} // namespace src_m4

// --- Merged from zqrd_modulate.cpp ---
namespace src_m5 {
// Source Engine materialsystem: sub_14041d4d0 implementation.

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
    byte reserved[8];
    u64 combo;
    void* buffer;
    byte reserved2[96];
    volatile u16 handle;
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
    int enabled;
};
extern "C" Context* volatile g_Context_14D3F7F10;
}

// @decomp va=0x14041d4d0 symbol=Modulate_14041D4D0 status=cleaned name=sub_14041d4d0 subsys=rendering
extern "C" DECOMP_NOINLINE void Modulate_14041D4D0(void*, const Parameters* params, DrawState* __restrict state)
{
    state->combo &= ~1ull;
    state->combo |= params->enabled != 0;
    Texture* texture = params->texture;
    state->handle = texture ? texture->methods->GetHandle(texture, params->frame) : 0;
    {

        MapData mapped;
        Context* ctx = g_Context_14D3F7F10;
        ctx->methods->Map(ctx, state->buffer, 0, 4, 0, &mapped);
        auto* out = static_cast<Pair*>(mapped.data);
        union
        {
            Pair pair;
            u64 bits;
        } packed;
        packed.pair = params->transform[0];
        reinterpret_cast<volatile u64*>(out)[0] = packed.bits;
        packed.pair = params->transform[1];
        reinterpret_cast<volatile u64*>(out)[1] = packed.bits;
        packed.pair = params->transform[2];
        reinterpret_cast<volatile u64*>(out)[2] = packed.bits;
        reinterpret_cast<volatile u64*>(out)[3] = 0x3f800000ull;
        reinterpret_cast<volatile u32*>(out)[8] = 0;
    }
    Context* ctx = g_Context_14D3F7F10;
    ctx->methods->Unmap(ctx, state->buffer, 0);
}
} // namespace src_m5

// --- Merged from zqrd_pass.cpp ---
namespace src_m6 {
namespace
{
struct Context
{
    struct Methods
    {
        void* slots[41];
        void (*Dispatch)(Context*, u32, u32, u32);
        void* pad[25];
        void (*Resources)(Context*, u32, u32, void**);
        void* pad2;
        void (*Shader)(Context*, void*, void*, u32);
        void (*Samplers)(Context*, u32, u32, void**);
    }* methods;
};
struct Entry
{
    byte pad[24];
    void *srv, *uav;
    byte pad2[40];
    u16 srvArray,uavArray;
    u32 tail;
};
struct Pass { u16 input, output; byte pad[220]; void* sampler; };
struct Shader { byte pad[16]; void** code; };
struct Config { byte pad[248]; u32 a,b,c,d; Shader* shader; };
struct Cache { byte pad[40]; void* shader; };
extern "C" Context* g_Context_14D3F7F10;
extern "C" Entry** g_TexturePages_167200588;
extern "C" short g_TextureBase_141322F68;
extern "C" Pass* g_Pass_14D3F7D88;
extern "C" Config* g_Config_14D3F7E88;
extern "C" void* g_Output_14D4031D0;
extern "C" u32 g_Count_14D403218;
extern "C" Cache* g_Cache_14171AC68;
extern "C" void FlushViews_1403FDC70();

static FORCEINLINE Entry& Lookup(u16 handle)
{
    u64 index=u32(s16(handle)-g_TextureBase_141322F68);
    return g_TexturePages_167200588[index>>7][index&127];
}
static FORCEINLINE void* Read(u16 handle)
{
    void* p=Lookup(handle).srv;
    return Lookup(handle).srvArray ? *static_cast<void**>(p) : p;
}
}

// @decomp va=0x1403fe1c0 symbol=DispatchPass_1403FE1C0 status=cleaned name=DispatchPass subsys=rendering
extern "C" DECOMP_NOINLINE void DispatchPass_1403FE1C0(u32 x,u32 y,u16 texture)
{
    u16 input=g_Pass_14D3F7D88->input;
    Config* config=g_Config_14D3F7E88;
    u16 d=config->d,c=config->c,a=config->a,b=config->b;
    void* views[64];
    views[0]=Read(texture);
    views[1]=Read(input);
    views[2]=Read(d);
    views[3]=Read(c);
    views[4]=Read(a);
    views[5]=Read(b);
    g_Context_14D3F7F10->methods->Resources(g_Context_14D3F7F10,0,6,views);
    void* sampler=g_Pass_14D3F7D88->sampler;
    g_Context_14D3F7F10->methods->Samplers(g_Context_14D3F7F10,0,1,&sampler);
    u16 output=g_Pass_14D3F7D88->output;
    void* p=Lookup(output).uav;
    g_Output_14D4031D0=Lookup(output).uavArray ? *static_cast<void**>(p) : p;
    g_Count_14D403218=1>=g_Count_14D403218 ? 1 : g_Count_14D403218;
    FlushViews_1403FDC70();
    void* shader=*g_Config_14D3F7E88->shader->code;
    g_Context_14D3F7F10->methods->Shader(g_Context_14D3F7F10,shader,nullptr,0);
    g_Cache_14171AC68->shader=shader;
    g_Context_14D3F7F10->methods->Dispatch(g_Context_14D3F7F10,x,y,1);
}
} // namespace src_m6

// --- Merged from zqrd_pipe.cpp ---
namespace src_m7 {
// Rendering: implements HashRenderDescription, HashPipelineKey.

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 HashKey(const void* buffer)
{
    size_t length = 48;
    u32 crc = ~u32(0);
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            return ~crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return ~crc;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}

// @decomp va=0x140400d30 symbol=HashRenderDescription_140400D30 status=cleaned name=HashRenderDescription subsys=rendering
extern "C" DECOMP_NOINLINE u32 HashRenderDescription_140400D30(const void* buffer)
{
    return HashKey(buffer);
}

// @decomp va=0x140401140 symbol=HashPipelineKey_140401140 status=cleaned name=HashPipelineKey subsys=rendering
extern "C" DECOMP_NOINLINE u32 HashPipelineKey_140401140(const void* buffer)
{
    return HashKey(buffer);
}
} // namespace src_m7

// --- Merged from zqrd_play.cpp ---
namespace src_m8 {
namespace QueuedRender
{
struct CommandBuffer;
struct Vector3 { float x, y, z; };

// Playback reads the cursor immediately after the producer write offset.
struct ReadView
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;

    // Use the low 64 bits of the unsigned address sum.
    FORCEINLINE u64 Current() const
    {
        u64 address;
        _addcarry_u64(0, readOffset, reinterpret_cast<u64>(data), &address);
        return address;
    }
};
}

using namespace QueuedRender;

// @decomp va=0x14054c4d0 symbol=Play_14054C4D0 status=cleaned name=Play subsys=physics
extern "C" DECOMP_NOINLINE void Play_14054C4D0(CommandBuffer* buffer)
{
    struct Command
    {
        void (*execute)(const void*, u32, u32, u32, float, float, float, float, float);
        byte payload[40];
        u32 arg2, arg3, arg4;
        float arg5, arg6, arg7, arg8, arg9;
    };
    static_assert(sizeof(Command) == 0x50, "Command size");

    auto* reader = reinterpret_cast<ReadView*>(buffer);
    auto* cmd = reinterpret_cast<Command*>(reader->Current());
    cmd->execute(cmd->payload, cmd->arg2, cmd->arg3, cmd->arg4,
                 cmd->arg5, cmd->arg6, cmd->arg7, cmd->arg8, cmd->arg9);
    reader->readOffset += sizeof(Command);
}

// @decomp va=0x140548f50 symbol=SetFraction_140548F50 status=cleaned name=SetFraction subsys=physics
extern "C" DECOMP_NOINLINE void SetFraction_140548F50(float* self, float value)
{
    __m128 x = _mm_set_ss(value);
    __m128 positive = _mm_max_ss(x, _mm_setzero_ps());
    self[8] = _mm_cvtss_f32(_mm_min_ss(positive, _mm_set_ss(1.0f)));
}
} // namespace src_m8

// --- Merged from zqrd_post.cpp ---
namespace src_m9 {
// Rendering: releases post-processing state and frees its allocation.

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void* g_Methods_14135B710[];
extern "C" void* g_Methods_14135A940[];
extern "C" void* g_Methods_14136BB38[];

struct State
{
    byte reserved[0x24];
    u16 flags;
    byte pad[18];
    volatile u64 modes;
    const char* pixel;
    const char* vertex;
    byte padding[32];
    int index;
    int mask;
};
}

// @decomp va=0x1403cabd0 symbol=ReleaseState_1403CABD0 status=cleaned name=ReleaseState subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseState_1403CABD0(void** __restrict self)
{
    self[13] = g_Methods_14135B710;
    self[14] = g_Methods_14135A940;
    self[0] = g_Methods_14136BB38;
    if (self[6])
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        g_pMemAlloc->Free(self[6]);
        self[6] = nullptr;
    }
}
} // namespace src_m9

// --- Merged from zqrd_present.cpp ---
namespace src_m10 {
namespace
{
struct Box { u32 left, top, front, right, bottom, back; };
struct Context
{
    struct Methods
    {
        void* slots[28];
        void (*End)(Context*, void*);
        void* pad[17];
        void (*CopyRegion)(Context*, void*, u32, u32, u32, u32, void*, u32, Box*);
        void (*CopyResource)(Context*, void*, void*);
        void* pad2[2];
        void (*Clear)(Context*, void*, const float*);
    }* methods;
};
struct SwapChain
{
    struct Methods
    {
        void* slots[8];
        int (*Present)(SwapChain*, u32, u32);
    }* methods;
};
struct Entry { byte pad[16]; void* texture; byte rest[64]; };
extern "C" Entry** g_TexturePages_167200588;
extern "C" short g_TextureBase_141322F68;
extern "C" short g_Source_167208974;
extern "C" u32 g_ReadbackSizes_167208950[2];
extern "C" u32 g_ReadbackIndex_167208960;
extern "C" void* g_Staging_167208980[2];
extern "C" Context* g_Context_14D3F7F10;
extern "C" u32 g_Next_14D3FBF70;
extern "C" double g_PresentTime_14D3F7F60[512];
extern "C" double Time_140466C00();
extern "C" byte g_Mode_14C1DB07F;
extern "C" byte g_Options_14C1DB07C;
extern "C" u32 g_Width_1671FC5B4, g_Height_1671FC5B8, g_Y_1671FC5BC;
extern "C" void* g_Source_1671FC5C0;
extern "C" void* g_Target_1671FC5C8;
extern "C" void* g_View_14D3F7F48;
extern "C" __declspec(dllimport) int QueryPerformanceCounter(u64*);
extern "C" u32 g_QueryIndex_14D3FD060;
extern "C" void* g_DisjointQueries_14D3FC848[2];
extern "C" SwapChain* g_SwapChain_1671FC598;
extern "C" u32 g_BackBuffer_1671FC7A8;
extern "C" u64 g_Frequency_1671FC7B0;
extern "C" u64* g_Result_1671FC7B8[2];
union Progress { u64 packed; struct { u32 completed, requested; }; };
extern "C" Progress g_Progress_1671FC7C8;
extern "C" u64 g_Start_1671FC7D0, g_Delta_1671FC7D8;
extern "C" u32 g_BufferCount_163F0F328;
}

// @decomp va=0x140403a10 symbol=PresentFrame_140403A10 status=cleaned name=PresentFrame subsys=rendering
extern "C" DECOMP_NOINLINE void PresentFrame_140403A10()
{
    if (g_ReadbackSizes_167208950[g_ReadbackIndex_167208960])
    {
        auto* ctx = g_Context_14D3F7F10;
        u64 index = u32(g_Source_167208974 - g_TextureBase_141322F68);
        ctx->methods->CopyResource(ctx, g_Staging_167208980[g_ReadbackIndex_167208960],
            g_TexturePages_167200588[index >> 7][index & 127].texture);
    }

    u32 frame = g_Next_14D3FBF70 & 511;
    g_PresentTime_14D3F7F60[frame] = Time_140466C00();
    u32 sync = g_Mode_14C1DB07F != 0;
    u32 interval = !(g_Options_14C1DB07C & 1) ? sync : 0;
    if (g_Mode_14C1DB07F >= 3)
        interval = 0;
    if (g_Width_1671FC5B4 > 0 && g_Height_1671FC5B8 > 0)
    {
        float color[4];
        _mm_storeu_ps(color, _mm_setzero_ps());
        auto* ctx = g_Context_14D3F7F10;
        ctx->methods->Clear(ctx, g_View_14D3F7F48, color);
        Box box;
        box.front = box.top = 0;
        box.right = g_Width_1671FC5B4;
        box.bottom = g_Height_1671FC5B8;
        box.back = 1;
        box.left = 0;
        ctx = g_Context_14D3F7F10;
        ctx->methods->CopyRegion(ctx, g_Target_1671FC5C8, 0, 0, g_Y_1671FC5BC, 0,
            g_Source_1671FC5C0, 0, &box);
    }

    u64 now;
    QueryPerformanceCounter(&now);
    auto* ctx = g_Context_14D3F7F10;
    ctx->methods->End(ctx, g_DisjointQueries_14D3FC848[g_QueryIndex_14D3FD060]);
    g_SwapChain_1671FC598->methods->Present(g_SwapChain_1671FC598, interval, 0);
    if (g_Progress_1671FC7C8.completed != g_Progress_1671FC7C8.requested)
    {
        *g_Result_1671FC7B8[g_Progress_1671FC7C8.packed & 1] =
            (now - g_Start_1671FC7D0 - g_Delta_1671FC7D8) * 1000000 / g_Frequency_1671FC7B0;
        ++g_Progress_1671FC7C8.completed;
    }
    QueryPerformanceCounter(&g_Start_1671FC7D0);
    g_BackBuffer_1671FC7A8 = (g_BackBuffer_1671FC7A8 + 1) % g_BufferCount_163F0F328;
}
} // namespace src_m10

// --- Merged from zqrd_range.cpp ---
namespace src_m11 {
namespace
{
struct DrawState
{
    byte reserved[8];
    u32 combo;
    u32 padding;
    void* constantBuffer;
    byte padding2[96];
    u16 textureHandle;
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

struct Pair { float x,y; };
struct Params { byte pad[104]; Pair start, span; };
struct Mapping { u64* data; u32 rowPitch,depthPitch; };
struct Owner { void* reserved; void* buffer; };
struct Entry { byte pad[78]; u16 sampler; byte rest[8]; };
extern "C" Entry** g_TexturePages_167200588;
extern "C" s16 g_TextureBase_141322F68;

struct Context
{
    struct Methods
    {
        void* reserved[9];
        void (*SetPsShader)(Context*, void*, void*, u32);
        void* slot10;
        void (*SetVsShader)(Context*, void*, void*, u32);
        void* slots12[2];
        int (*Map)(Context*,void*,u32,u32,u32,Mapping*);
        void (*Unmap)(Context*,void*,u32);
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

// @decomp va=0x14041cb70 symbol=DrawWithRange_14041CB70 status=cleaned name=DrawWithRange subsys=rendering
extern "C" DECOMP_NOINLINE u32 DrawWithRange_14041CB70(Owner* owner, void*, Params** params, DrawState* state)
{
    Params* p = *params;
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
    Mapping map;
    g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, owner->buffer, 0, 4, 0, &map);
    u64* data = map.data;
    union { Pair pair; u64 bits; } value;
    value.pair.x = p->start.x;
    value.pair.y = p->start.y;
    data[0] = value.bits;
    value.pair.x = p->span.x * 2;
    value.pair.y = p->span.y * 2;
    data[1] = value.bits;
    g_Context_14D3F7F10->methods->Unmap(g_Context_14D3F7F10, owner->buffer, 0);
    void* buffers[2] = {state->constantBuffer, owner->buffer};
    g_Context_14D3F7F10->methods->SetPsConstants(g_Context_14D3F7F10, 0, 2, buffers);
    u64 index = u32(s16(state->textureHandle) - g_TextureBase_141322F68);
    auto& sampler = g_TexturePages_167200588[index >> 7][index & 127].sampler;
    sampler &= 0xfb8f;
    sampler |= 0x380;
    Shader_BindTextures_1404132D0(&state->textureHandle, 1);
    return state->combo;
}
} // namespace src_m11
