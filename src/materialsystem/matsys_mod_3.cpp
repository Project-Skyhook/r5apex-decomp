// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <malloc.h>
#include <stdio.h>
#include <stdarg.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqrd_read_string.cpp ---
namespace src_m0 {
// Rendering: parses and allocates an owned string from a span.


namespace
{
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, size_t);
    void (*Free)(Allocator*, void*);
};

struct Parser
{
    byte reserved[32];
    Allocator* allocator;
};

struct Span
{
    byte reserved[4];
    u32 end;
    byte padding[8];
    u32 begin;
};

struct TextHeader
{
    Allocator* allocator;
    long references;
    u32 length;
};

extern "C" bool ReadStringSpan_140445D10(Parser*, const Span*, char*);
}

// @decomp va=0x140446060 symbol=ReadOwnedString_140446060 status=cleaned name=ReadOwnedString subsys=rendering
extern "C" DECOMP_NOINLINE char** ReadOwnedString_140446060(char** out, Parser* parser, const Span* span)
{
    const size_t length = static_cast<u32>(span->end - span->begin);
    Allocator* allocator = parser->allocator;
    *out = nullptr;
    auto* header = static_cast<TextHeader*>(allocator->Allocate(allocator, length + sizeof(TextHeader) + 1, 8));
    char* text = reinterpret_cast<char*>(header + 1);
    header->allocator = allocator;
    header->references = 1;
    header->length = static_cast<u32>(length);
    *out = text;
    if (!ReadStringSpan_140445D10(parser, span, text))
    {
        if (!*out)
            return out;
        header = reinterpret_cast<TextHeader*>(*out) - 1;
        if (_InterlockedExchangeAdd(&header->references, -1) == 1)
            header->allocator->Free(header->allocator, header);
        *out = nullptr;
    }
    else
    {
        text = *out;
        reinterpret_cast<TextHeader*>(text)[-1].length = static_cast<u32>(strlen(text));
    }
    return out;
}
} // namespace src_m0

// --- Merged from zqrd_readvtf.cpp ---
namespace src_m1 {
namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);

struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Image
{
    struct Methods
    {
        void* slots[10];
        bool (*Read)(Image*, Buffer*, bool, int, bool, bool, int);
        void* reserved[5];
        int (*Width)(Image*);
        int (*Height)(Image*);
        int (*Depth)(Image*);
        void* slots2[5];
        int (*Frames)(Image*);
        u32 (*Flags)(Image*);
        void* slots3[32];
        void (*Release)(Image*, bool);
    }* methods;
};
struct Texture
{
    byte pad[8];
    u16 name;
    byte pad2[10];
    u32 flags, state;
    byte reserved[12];
    u16 width, height, depth;
    byte rest[10];
    u16 frames;
};
struct FileInterfaces
{
    void* primary;
    FileSystem files;
};
extern "C" FileInterfaces* g_FS_14D40B390;
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" const char* Name_14047FED0(const u16*);
extern "C" Image* LoadImage_1403D5DC0();

static FORCEINLINE bool IsCube(const u16* symbol)
{
    size_t n = sizeof("env_cubemap");
    const char* cube = "env_cubemap";
    const char* name = Name_14047FED0(symbol);
    u64 delta = (u64)name - (u64)cube;
    while (n--)
    {
        int a = *reinterpret_cast<const char*>(delta + (u64)cube);
        int b = *cube++;
        if (a != b)
        {
            if (unsigned(a - 'a') <= 25)
                a -= 32;
            if (unsigned(b - 'a') <= 25)
                b -= 32;
            if (a != b)
                return false;
        }
        if (!a)
            break;
    }
    return true;
}
}

// @decomp va=0x1403d7b90 symbol=ReadTextureHeader_1403D7B90 status=cleaned name=ReadTextureHeader subsys=rendering
extern "C" DECOMP_NOINLINE void ReadTextureHeader_1403D7B90(Texture* texture)
{
    u32 flags = texture->flags;
    bool file = !(flags & 0x618000) && !(flags & 0x800) && (flags & 0x8800000) != 0x8800000;
    if (!file || (u8(texture->state >> 1) & 1) || IsCube(&texture->name))
        return;

    u32 preserved = texture->flags & 0x80000;
    Image* image = LoadImage_1403D5DC0();
    char filename[256];
    Format_14047CBE0(filename, sizeof(filename), "materials/%s.vtf", Name_14047FED0(&texture->name));
    Buffer buffer;
    buffer.data = static_cast<byte*>(_alloca(0x150));
    buffer.swap = buffer.bigEndian = 0;
    buffer.capacity = 0x150;
    buffer.grow = -1;
    buffer.error = buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.data[0] = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    FileSystem* fs = &g_FS_14D40B390->files;
    if (fs->table->Read(fs, filename, nullptr, &buffer, 0x150, 0, nullptr) &&
        image->methods->Read(image, &buffer, true, 0, false, true, 0))
    {
        texture->width = image->methods->Width(image);
        texture->height = image->methods->Height(image);
        texture->depth = image->methods->Depth(image);
        texture->flags = image->methods->Flags(image) | preserved;
        texture->frames = image->methods->Frames(image);
        image->methods->Release(image, true);
    }
    else
    {
        image->methods->Release(image, true);
        texture->flags = preserved | 0x100;
        texture->width = texture->height = 32;
        texture->depth = 1;
        texture->frames = 1;
        texture->state |= 1;
    }
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
} // namespace src_m1

// --- Merged from zqrd_release.cpp ---
namespace src_m2 {
namespace
{
struct Resource
{
    virtual void QueryInterface() = 0;
    virtual u32 AddRef() = 0;
    virtual u32 Release() = 0;
};
struct SliceViews
{
    Resource* views[256];
    bool active;
};
union View
{
    Resource* single;
    SliceViews* slices;
};
struct Entry
{
    Resource* texture;
    View read, write;
    Resource* extra[2];
    View targets[2];
    byte pad[8];
    u16 readCount, writeCount, targetCount;
    byte rest[18];
};
struct Page
{
    u64 used[2];
    Entry entries[128];
};
static_assert(sizeof(Page) == 0x2c10, "Texture page size");
extern "C" Page** g_TexturePages_167200588;
extern "C" s16 g_TextureBase_141322F68;
extern "C" u32 g_Used_167200560;
extern "C" u64 g_Available_167200568[4];

static FORCEINLINE void Release(Resource*& resource)
{
    if (resource)
    {
        resource->Release();
        resource = nullptr;
    }
}
static FORCEINLINE void ReleaseSlices(SliceViews*& slices, const u16& count)
{
    if (slices)
    {
        auto* views = slices->views;
        for (size_t i = 0; i < count; ++i)
            Release(views[i]);
        _ReadBarrier();
        slices->active = false;
        slices = nullptr;
    }
}
static FORCEINLINE void ReleaseView(View& view, const u16& count)
{
    if (count)
        ReleaseSlices(view.slices, count);
    else
    {
        _ReadBarrier();
        Release(view.single);
    }
}
}

// @decomp va=0x140410f80 symbol=ReleaseTexHandle_140410F80 status=cleaned name=ReleaseTexHandle subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseTexHandle_140410F80(u16 handle, bool freeSlot)
{
    u32 index = s16(handle) - g_TextureBase_141322F68;
    u32 page = index >> 7;
    u32 slot = index & 127;
    Entry& entry = g_TexturePages_167200588[page]->entries[slot];
    Release(entry.texture);

    if (entry.targetCount > 0)
    {
        for (int i = 0; i < 2; ++i)
            ReleaseSlices(entry.targets[i].slices, entry.targetCount);
    }
    else
    {
        for (int i = 0; i < 2; ++i)
            Release(entry.targets[i].single);
    }
    ReleaseView(entry.read, entry.readCount);
    ReleaseView(entry.write, entry.writeCount);
    Release(entry.extra[0]);
    Release(entry.extra[1]);
    if (freeSlot)
    {
        --g_Used_167200560;
        _ReadBarrier();
        u64* bits = g_TexturePages_167200588[page]->used;
        bits[u64(slot) >> 6] &= ~(1ull << (slot & 63));
        g_Available_167200568[u64(page) >> 6] |= 1ull << (page & 63);
    }
}
} // namespace src_m2

// --- Merged from zqrd_render.cpp ---
namespace src_m3 {
// Rendering: index range allocation, string scan, and value assignment helpers.

namespace
{
struct IndexRange
{
    u32 start, count;
    u16 stride, flags;
};

struct DynamicMesh
{
    byte reserved[0x178];
    struct
    {
        byte reserved[12];
        u32 offset;
        byte pad[32];
    } allocation;
    IndexRange current;
};
}

extern "C" void* AllocDynamicIndex_1403CD7F0(void*, int);

// @decomp va=0x1403cdb40 symbol=AllocateIndices_1403CDB40 status=cleaned name=AllocateIndices subsys=rendering
extern "C" DECOMP_NOINLINE void* AllocateIndices_1403CDB40(DynamicMesh* __restrict mesh, u32 count, IndexRange* __restrict range)
{
    void* data = AllocDynamicIndex_1403CD7F0(&mesh->allocation, count * 2);
    range->start = mesh->allocation.offset >> 1;
    range->count = count;
    mesh->current = *range;
    range->stride = 2;
    return data;
}

// @decomp va=0x1403cdbb0 symbol=AllocateFullIndexRange_1403CDBB0 status=cleaned name=AllocateFullIndexRange subsys=rendering
extern "C" DECOMP_NOINLINE void* AllocateFullIndexRange_1403CDBB0(DynamicMesh* __restrict mesh, IndexRange* __restrict range)
{
    void* data = AllocDynamicIndex_1403CD7F0(&mesh->allocation, 0x80000);
    range->start = mesh->allocation.offset >> 1;
    range->count = 0x40000;
    mesh->current = *range;
    range->stride = 2;
    return data;
}

// @decomp va=0x1403d5290 symbol=ScanString_1403D5290 status=cleaned name=ScanString subsys=rendering
extern "C" DECOMP_NOINLINE int ScanString_1403D5290(const char* text, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vsscanf_s(text, format, args);
    va_end(args);
    return result;
}

// @decomp va=0x140402970 symbol=AssignRenderValue_140402970 status=cleaned name=AssignRenderValue subsys=rendering
extern "C" DECOMP_NOINLINE int AssignRenderValue_140402970(void*, const u16* state, u64 value, void*, u64* output)
{
    *output = value;
    return 2 * (1u < *state);
}
} // namespace src_m3

// --- Merged from zqrd_render_pool.cpp ---
namespace src_m4 {
// Rendering memory pool block allocator.


struct IMemAlloc_Render64
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_Render64* g_pMemAlloc;
extern "C" IMemAlloc_Render64* CreateGlobalMemAlloc();
extern "C" void OutOfMem_140464c60(const char* msg);


static FORCEINLINE IMemAlloc_Render64* GetMemAlloc_Render64()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct PoolBlob_Render64
{
    PoolBlob_Render64* m_pPrev;
    s64 m_NumBlocks;
};

struct MemPool64_Render64
{
    PoolBlob_Render64* m_pHead;
    s64 m_NumAllocated;
    s64 m_BlocksPerBlob;
};

extern "C" MemPool64_Render64 g_RenderPool_1635A70B0;

// Allocates a new 64-byte-block memory slab rounded up to the pool growth step and appends it to the blob chain.
// @decomp va=0x1403de210 symbol=MemPool64_AddBlob_3de210 status=cleaned name=MemPool64_AddBlob subsys=rendering
extern "C" DECOMP_NOINLINE void MemPool64_AddBlob_3de210(s64 numBlocks)
{
    s64 b = g_RenderPool_1635A70B0.m_BlocksPerBlob;
    if (!b)
        b = g_RenderPool_1635A70B0.m_NumAllocated ? g_RenderPool_1635A70B0.m_NumAllocated : 1;
    s64 step = b;
    if (b < numBlocks)
    {
        s64 a = numBlocks - 1;
        b += a;
        b = b - b % step;
    }
    g_RenderPool_1635A70B0.m_NumAllocated += b;
    PoolBlob_Render64* pBlob = (PoolBlob_Render64*)GetMemAlloc_Render64()->Alloc(sizeof(PoolBlob_Render64) + (size_t)b * 64);
    if (!pBlob)
        OutOfMem_140464c60("CUtlFixedMemory overflow!\n");
    PoolBlob_Render64* head = g_RenderPool_1635A70B0.m_pHead;
    pBlob->m_pPrev = nullptr;
    pBlob->m_NumBlocks = b;
    if (!head)
    {
        g_RenderPool_1635A70B0.m_pHead = pBlob;
        return;
    }
    PoolBlob_Render64* cur = head;
    if (cur->m_pPrev)
    {
        _ReadBarrier();
        PoolBlob_Render64* next = cur->m_pPrev;
        do
        {
            cur = next;
            next = next->m_pPrev;
        } while (next);
    }
    cur->m_pPrev = pBlob;
}
} // namespace src_m4

// --- Merged from zqrd_renderlist.cpp ---
namespace src_m5 {
// Rendering: clears and deletes a render list object.

namespace
{
struct RenderList
{
    union
    {
        void** methods;
        u32 marker;
    };
    byte reserved[0x68];
    BufferCleanup::Buffer storage;
    int count;
};

static_assert(sizeof(RenderList) == 0x90, "Render list allocation size");
extern "C" void* g_RenderListMethods_14135C9A0[];
extern "C" void* g_RenderBaseMethods_14135CCB0[];
extern "C" void ClearList_1403D5BC0(RenderList*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x1403d5920 symbol=DeleteRenderList_1403D5920 status=cleaned name=DeleteRenderList subsys=rendering
extern "C" DECOMP_NOINLINE RenderList* DeleteRenderList_1403D5920(RenderList* list, unsigned flags)
{
    list->methods = g_RenderListMethods_14135C9A0;
    ClearList_1403D5BC0(list);
    list->marker = 0xdeadbeef;
    list->count = 0;
    BufferCleanup::Purge(list->storage);
    BufferCleanup::Purge(list->storage);
    list->methods = g_RenderBaseMethods_14135CCB0;
    if (flags & 1)
        SizedDelete_14117FCF0(list, sizeof(RenderList));
    return list;
}
} // namespace src_m5
