#include <intrin.h>
#include "tier0/platform.h"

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

// @decomp va=0x1403f63c0 symbol=InitHighlight_1403F63C0 status=matched name=InitHighlight subsys=rendering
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
