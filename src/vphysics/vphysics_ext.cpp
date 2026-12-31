#include <intrin.h>
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "physics_text_parser.h"
#include <float.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

// --- Merged from ps1_begin_paint_large.cpp ---
namespace src_u0 {
// Source Engine vphysics: CMatSystemSurface::vfunc_191 (Begin3DPaint) implementation.

namespace
{
struct Mesh
{
    u64 format;
    unsigned stride;
    unsigned offset;
    void* vertices;
};

struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* slots2[5];
        void (*SetTarget)(Context*, void*, void*, const void*, int);
        void* slots8[11];
        void (*Bind)(Context*, void*, void*);
        void* slots20[33];
        void (*SaveMatrix)(Context*, int);
        void* slots54[3];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[25];
        void* (*Lock)(Context*, int, Mesh*, int);
        void* slot84;
        void (*Unlock)(Context*, int);
        void* slots86[10];
        void (*Draw)(Context*, Mesh*, int);
        void* slots97[46];
        void (*PushTarget)(Context*);
        void (*PopTarget)(Context*);
        void* slots145[4];
        void (*Clear)(Context*, const void*);
    }* methods;

    void Release() { methods->Release(this); }
};

struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B320;

struct ContextRef
{
    Context* p;
    ContextRef(Context* ctx) : p(ctx) {}
    ~ContextRef() { p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct Surface
{
    byte reserved[0x60];
    void* target;
    byte pad[0x28];
    const char* targetName;
    byte namePad[16];
    size_t nameLength;
    byte state[0x1012c - 0xb0];
    int x0, x1, y0, y1;
    int mode;
    byte flags;
};

struct Viewport
{
    int x, y, width, height;
};

struct ClearState
{
    bool clear;
    int r, g, b;
    u64 mode, mask;
};

struct Textures
{
    struct Methods
    {
        void* slots[111];
        void* (*Find)(Textures*, const char*, bool);
    }* methods;
};
extern "C" Textures* g_Textures_14D40B378;
extern "C" void SetTarget_14032C520(void**, void*);
}

// @decomp va=0x140546cc0 symbol=Begin3DPaint_140546CC0 status=cleaned name=CMatSystemSurface::vfunc_191 subsys=physics
extern "C" DECOMP_NOINLINE void Begin3DPaint_140546CC0(Surface* surface, int x0, int y0, int x1, int y1)
{
    if (surface->flags & 2)
        return;
    surface->x0 = x0;
    surface->x1 = x1;
    surface->y0 = y0;
    surface->y1 = y1;
    surface->flags |= 1;
    ContextRef ctx = GetContext();
    ctx->methods->SaveMatrix(ctx, 0);
    ctx->methods->SaveMatrix(ctx, 1);
    ctx->methods->SaveMatrix(ctx, 2);
    if (!surface->target)
    {
        const char* name = "";
        if (surface->nameLength)
            name = surface->targetName;
        SetTarget_14032C520(&surface->target, g_Textures_14D40B378->methods->Find(g_Textures_14D40B378, name, true));
    }
    Viewport viewport = {0, 0, x1 - x0, y1 - y0};
    ctx->methods->PushTarget(ctx);
    ctx->methods->SetTarget(ctx, surface->target, nullptr, &viewport, 0);
    ClearState state;
    state.b = state.r = state.g = 1;
    state.mode = 8;
    state.mask = ~u64(0);
    state.clear = false;
    ctx->methods->Clear(ctx, &state);
}
} // namespace src_u0

// --- Merged from ps1_clear_resources_large.cpp ---
namespace src_u1 {
// Source Engine vphysics: ClearResources implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Resource
{
    int size;
    void* data;
};
struct ResourceList
{
    Resource* items;
    byte storage[16];
    int count;

    FORCEINLINE void Clear()
    {
        Resource* end = items + count;
        for (Resource* item = items; item < end; ++item)
        {
            if (item->size)
            {
                void* data = item->data;
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateAllocator_140462930();
                g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
            }
        }
        count = 0;
    }
};
struct Texture
{
    byte state[0xb8];
    int count;
    ResourceList resources;
    ResourceList auxiliary;
};
}

// @decomp va=0x1405a1570 symbol=ClearResources_1405A1570 status=cleaned name=ClearResources subsys=physics
extern "C" DECOMP_NOINLINE void ClearResources_1405A1570(Texture* texture)
{
    texture->count = 0;
    texture->resources.Clear();
    texture->auxiliary.Clear();
}
} // namespace src_u1

// --- Merged from ps1_collision_bounds_large.cpp ---
namespace src_u2 {
// Source Engine vphysics: CPhysicsCollision::vfunc_8 (CollideBounds) implementation.

namespace
{
struct Node
{
    int child;
    int ledge;
    byte reserved[19];
    byte index;
};

struct Surface
{
    byte pad[0x20];
    int root;

    FORCEINLINE Node* Root()
    {
        return reinterpret_cast<Node*>(reinterpret_cast<byte*>(this) + root);
    }
};

struct Collision
{
    struct Methods
    {
        void* slots[12];
        Surface* (*GetSurface)(Collision*);
    }* methods;
};

struct Vector
{
    float x, y, z;
};
struct Trace;

extern "C" void* g_TraceMethods_1413A9A78[];
extern "C" byte g_TracePool_1641FECF0[];
extern "C" __declspec(dllimport) void* InterlockedPushEntrySList(void*, void*);
extern "C" void InitTrace_140591E20(Trace*, Collision*, const void*);
extern "C" void SelectLedge_140591C10(Trace*, byte*, int);
extern "C" void ExtremePoint_140592720(Trace*, const Vector&, Vector&);
extern "C" void CollectBounds_140592FC0(Vector&, Vector&, Node*, Trace*);
extern "C" Vector g_MinX_141F0E710, g_MinY_141F0E720, g_MinZ_141F0E730;
extern "C" Vector g_MaxX_141F0E700, g_MaxY_141F0E740, g_MaxZ_141F0E750;

struct Trace
{
    void** methods;
    byte prefix[16];
    Surface* surface;
    void* part;
    byte* ledge;
    byte* allocation;
    byte storage[0x6c0 - 0x38];

    FORCEINLINE bool SelectRoot()
    {
        Node* root = surface->Root();
        if (!root->child)
        {
            SelectLedge_140591C10(this, reinterpret_cast<byte*>(root) + root->ledge, root->index);
            return true;
        }
        ledge = nullptr;
        part = nullptr;
        return false;
    }

    FORCEINLINE ~Trace()
    {
        methods = g_TraceMethods_1413A9A78;
        if (allocation)
            InterlockedPushEntrySList(g_TracePool_1641FECF0, allocation - 16);
    }
};
}

// @decomp va=0x14058c980 symbol=CollideBounds_14058C980 status=cleaned name=CPhysicsCollision::vfunc_8 subsys=physics
extern "C" DECOMP_NOINLINE void CollideBounds_14058C980(void*, Vector& mins, Vector& maxs,
                                                     Collision* collision, const void* transform)
{
    Trace trace;
    InitTrace_140591E20(&trace, collision, transform);
    if (trace.SelectRoot())
    {
        Vector point;
        ExtremePoint_140592720(&trace, g_MinX_141F0E710, point);
        mins.x = point.x;
        ExtremePoint_140592720(&trace, g_MinY_141F0E720, point);
        mins.y = point.y;
        ExtremePoint_140592720(&trace, g_MinZ_141F0E730, point);
        mins.z = point.z;
        ExtremePoint_140592720(&trace, g_MaxX_141F0E700, point);
        maxs.x = point.x;
        ExtremePoint_140592720(&trace, g_MaxY_141F0E740, point);
        maxs.y = point.y;
        ExtremePoint_140592720(&trace, g_MaxZ_141F0E750, point);
        maxs.z = point.z;
    }
    else
    {
        Node* root = collision->methods->GetSurface(collision)->Root();
        mins.x = mins.y = mins.z = FLT_MAX;
        maxs.x = maxs.y = maxs.z = -FLT_MAX;
        CollectBounds_140592FC0(mins, maxs, root, &trace);
    }
}
} // namespace src_u2

// --- Merged from ps1_create_texture_large.cpp ---
namespace src_u3 {
// Source Engine vphysics: CreateTexture implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Array
{
    void* base;
    u64 capacity, grow;
    int count;
    FORCEINLINE void Init() { base = nullptr; capacity = 0; grow = 0; count = 0; }
};
struct Texture
{
    struct Methods
    {
        void* slots[58];
        void (*Reset)(Texture*, bool);
    }* methods;
    int major, minor, width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    float reflectivity[3], scale;
    int start, lowResSize, lowResFormat, lowWidth, lowHeight;
    byte* lowRes;
    Array original;
    float alpha, coverage;
    u32 status;
    Array entries, resources, auxiliary;
    FORCEINLINE Texture();
    struct Options { int size; byte data[32]; } options;
};
extern "C" Texture::Methods g_TextureMethods_1413AA468;
static_assert(sizeof(Texture) == 0x128, "Texture layout");

FORCEINLINE Texture::Texture()
{
    this->methods = &g_TextureMethods_1413AA468;
    original.Init();
    this->status &= ~3u;
    entries.Init();
    resources.Init();
    auxiliary.Init();
    this->image = nullptr;
    this->allocated = this->flags = 0;
    this->lowRes = nullptr;
    this->major = this->minor = 0;
    this->width = this->height = 0;
    this->depth = 1;
    this->format = -1;
    this->frames = this->faces = this->mips = 0;
    this->scale = 1.0f;
    this->start = 0;
    this->coverage = this->alpha = -1.0f;
    this->reflectivity[2] = this->reflectivity[1] = this->reflectivity[0] = 1.0f;
    this->methods->Reset(this, true);
    this->image = nullptr;
    this->allocated = this->flags = 0;
    this->lowResFormat = -1;
    this->lowWidth = this->lowHeight = 0;
    if (this->lowRes)
    {
        byte* data = this->lowRes;
        Memory();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
        this->lowRes = nullptr;
    }
    this->lowResSize = 0;
    memset(&this->options, 0, sizeof(this->options));
    this->options.size = sizeof(this->options);
}
}

// @decomp va=0x1405a0d00 symbol=CreateTexture_1405A0D00 status=cleaned name=CreateTexture subsys=physics
extern "C" DECOMP_NOINLINE Texture* CreateTexture_1405A0D00()
{
    Memory();
    Texture* t = static_cast<Texture*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, sizeof(Texture)));
    return t ? new (t) Texture : nullptr;
}
} // namespace src_u3

// --- Merged from ps1_destroy_parts_large.cpp ---
namespace src_u4 {
// Source Engine vphysics: DestroyPartSet implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

struct Part
{
    virtual ~Part();
    byte state[0x70];
};
template<class T>
struct Array
{
    T* base;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (base)
        {
            Memory();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, base);
            base = nullptr;
        }
        capacity = 0;
    }
    FORCEINLINE void Clear()
    {
        count = 0;
        Purge();
        Purge();
    }
};

struct PartSet
{
    void** methods;
    byte data[0x68];
    Array<Part> parts;
    Array<int> indices;
    void** innerMethods;
};

extern "C" void* g_PartSetMethods_1413A9998[];
extern "C" void* g_InnerMethods_1413A9128[];
extern "C" void* g_BaseMethods_1413A9938[];
extern "C" void ReleaseData_1404800A0(void*);
}

// @decomp va=0x14058fb10 symbol=DestroyPartSet_14058FB10 status=cleaned name=DestroyPartSet subsys=physics
extern "C" DECOMP_NOINLINE void DestroyPartSet_14058FB10(PartSet* self)
{
    self->methods = g_PartSetMethods_1413A9998;
    self->innerMethods = g_InnerMethods_1413A9128;
    self->indices.Clear();
    for (s64 i = self->parts.count - 1; i >= 0; --i)
        self->parts.base[i].~Part();
    self->parts.Clear();
    ReleaseData_1404800A0(self->data);
    self->methods = g_BaseMethods_1413A9938;
}
} // namespace src_u4

// --- Merged from ps1_destroy_pool_large.cpp ---
namespace src_u5 {
// Source Engine vphysics: DestroyPool implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
struct Array
{
    T* base;
    s64 capacity, grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (base)
        {
            Memory();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, base);
            base = nullptr;
        }
        capacity = 0;
    }
};

struct Entry
{
    void* data;
    u16 prev, next;
    u32 flags;
};
struct List
{
    u16 first, last, count;
    u16 prev, next;
};
struct Pool
{
    Array<Entry> entries;
    Array<List> lists;
    u16 first, last, freeList, count, allocated, end;
    byte reserved[12];
    void* data;
    u16 freeEntry, used;
    int size;
};
}

// @decomp va=0x14058e830 symbol=DestroyPool_14058E830 status=cleaned name=DestroyPool subsys=physics
extern "C" DECOMP_NOINLINE void DestroyPool_14058E830(Pool* pool)
{
    const u16 invalid = 0xffff;
    if (pool->size)
    {
        u16 next = invalid;
        int i = pool->size;
        while (--i >= 0)
        {
            unsigned index = u16(i);
            pool->entries.base[index].next = next;
            pool->entries.base[index].prev = u16(index);
            next = u16(index);
        }
        pool->freeEntry = 0;
        for (u16 i = pool->first; i != invalid; i = pool->lists.base[i].next)
        {
            pool->lists.base[i].first = invalid;
            pool->lists.base[i].last = invalid;
            pool->lists.base[i].count = 0;
        }
        pool->used = 0;
    }
    if (pool->data)
    {
        Memory();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, pool->data);
    }
    if (pool->end != invalid)
    {
        for (u16 i = pool->first; i != invalid;)
        {
            List& list = pool->lists.base[i];
            u16 next = list.next;
            _ReadWriteBarrier();
            list.prev = i;
            list.next = next == invalid ? pool->freeList : next;
            i = next;
        }
        if (pool->first != invalid)
            pool->freeList = pool->first;
        pool->first = pool->last = invalid;
        pool->count = 0;
    }
    pool->lists.Purge();
    pool->entries.Purge();
}
} // namespace src_u5

// --- Merged from ps1_destroy_surface_large.cpp ---
namespace src_u6 {
// Source Engine vphysics: DestroySurface implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE void FreeAligned(void* address)
{
    void* allocation = static_cast<void**>(address)[-1];
    Memory();
    g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, allocation);
}

struct Ledge
{
    byte state[0x1c];
    u32 size;
};
struct Part
{
    void* source;
    Ledge* ledge;
};
struct Array
{
    Part* base;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (base)
        {
            Memory();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, base);
            base = nullptr;
        }
        capacity = 0;
    }
    FORCEINLINE void Clear()
    {
        count = 0;
        Purge();
        Purge();
    }
};
struct Cache
{
    byte state[0x20];
    Array parts;
    uintptr_t data;
};
struct Surface
{
    void** methods;
    void* surface;
    void* original;
    Array parts;
    float scale[3];
    void* extra;
    Cache* cache;
};
struct Counter
{
    struct Methods
    {
        void* slots[16];
        void (*Set)(Counter*, int);
    }* methods;
    byte state[0x64];
    int value;
};
extern "C" Counter* g_MemoryUsage_141F0E678;
extern "C" void* g_SurfaceMethods_1413A9398[];
extern "C" void* g_BaseMethods_1413A9330[];
}

// @decomp va=0x14058b0e0 symbol=DestroySurface_14058B0E0 status=cleaned name=DestroySurface subsys=physics
extern "C" DECOMP_NOINLINE void DestroySurface_14058B0E0(Surface* self)
{
    self->methods = g_SurfaceMethods_1413A9398;
    FreeAligned(self->surface);
    if (self->extra)
    {
        Memory();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, self->extra);
    }
    for (int i = 0; i < self->parts.count; ++i)
    {
        Ledge* ledge = self->parts.base[i].ledge;
        Counter* usage = g_MemoryUsage_141F0E678;
        usage->methods->Set(usage, usage->value - (ledge->size >> 8));
        FreeAligned(ledge);
    }
    Cache* cache = self->cache;
    if (cache)
    {
        if (cache->data)
            FreeAligned(reinterpret_cast<void*>(cache->data & ~uintptr_t(7)));
        cache->parts.Clear();
        FreeAligned(reinterpret_cast<void*>(uintptr_t(cache) & ~uintptr_t(7)));
    }
    self->parts.Clear();
    self->methods = g_BaseMethods_1413A9330;
}
} // namespace src_u6

// --- Merged from ps1_draw_text_large.cpp ---
namespace src_u7 {
// Source Engine vphysics: DrawTextV implementation.

namespace
{
struct Mesh
{
    u64 format;
    unsigned stride;
    unsigned offset;
    void* vertices;
};

struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* slots2[17];
        void (*Bind)(Context*, void*, void*);
        void* slots20[37];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[25];
        void* (*Lock)(Context*, int, Mesh*, int);
        void* slot84;
        void (*Unlock)(Context*, int);
        void* slots86[10];
        void (*Draw)(Context*, Mesh*, int);
        void* slots97[47];
        void (*PopTarget)(Context*);
    }* methods;

    void Release() { methods->Release(this); }
};

struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B320;

struct ContextRef
{
    Context* p;
    ContextRef(Context* ctx) : p(ctx) {}
    ~ContextRef() { if (p) p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct Surface
{
    byte reserved[0x40];
    int x, y;
    byte pad[0x110 - 0x48];
    int font;
};

struct Localize
{
    struct Methods
    {
        void* slots[13];
        size_t (*ToWide)(Localize*, const char*, wchar_t*, size_t);
    }* methods;
};

extern "C" Localize* g_Localize_14D40B388;
extern "C" void SetColor_140544AA0(Surface*, int, int, int, int);
extern "C" void DrawText_1405450C0(Surface*, const wchar_t*, size_t);
}

// @decomp va=0x140547400 symbol=DrawTextV_140547400 status=cleaned name=DrawTextV subsys=physics
extern "C" DECOMP_NOINLINE void DrawTextV_140547400(Surface* surface, int font, int x, int y,
    int r, int g, int b, int a, const char* format, va_list args)
{
    char text[8192];
    wchar_t wide[8192];
    int n = _vsnprintf(text, sizeof(text), format, args);
    if (unsigned(n) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    size_t len = g_Localize_14D40B388->methods->ToWide(g_Localize_14D40B388, text, wide, 8192);
    surface->x = x;
    surface->y = y;
    SetColor_140544AA0(surface, r, g, b, a);
    ContextRef ctx = GetContext();
    surface->font = font;
    DrawText_1405450C0(surface, wide, len - 1);
}
} // namespace src_u7

// --- Merged from ps1_end_paint_large.cpp ---
namespace src_u8 {
// Source Engine vphysics: CMatSystemSurface::vfunc_192 (End3DPaint) implementation.

namespace
{
struct Mesh
{
    u64 format;
    unsigned stride;
    unsigned offset;
    void* vertices;
};

struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* slots2[17];
        void (*Bind)(Context*, void*, void*);
        void* slots20[37];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[25];
        void* (*Lock)(Context*, int, Mesh*, int);
        void* slot84;
        void (*Unlock)(Context*, int);
        void* slots86[10];
        void (*Draw)(Context*, Mesh*, int);
        void* slots97[47];
        void (*PopTarget)(Context*);
    }* methods;

    void Release() { methods->Release(this); }
};

struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B320;

struct ContextRef
{
    Context* p;
    ContextRef(Context* ctx) : p(ctx) {}
    ~ContextRef() { p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct Surface
{
    byte reserved[0x50];
    void* material;
    byte pad[0x1012c - 0x58];
    int x, y, width, height;
    int mode;
    byte flags;
};
extern "C" void Restore_140546F40(Surface*, int, int, int, int, bool);
}

// @decomp va=0x140546e60 symbol=End3DPaint_140546E60 status=cleaned name=CMatSystemSurface::vfunc_192 subsys=physics
extern "C" DECOMP_NOINLINE void End3DPaint_140546E60(Surface* surface, bool copy)
{
    surface->flags &= ~1;
    ContextRef ctx = GetContext();
    ctx->methods->RestoreMatrix(ctx, 0);
    ctx->methods->RestoreMatrix(ctx, 1);
    ctx->methods->RestoreMatrix(ctx, 2);
    ctx->methods->PopTarget(ctx);
    Restore_140546F40(surface, surface->x, surface->width, surface->y, surface->height, copy);
    void* material = surface->material;
    ContextRef bind = GetContext();
    bind->methods->Bind(bind, material, nullptr);
}
} // namespace src_u8

// --- Merged from ps1_font_width_large.cpp ---
namespace src_u9 {
// Source Engine vphysics: CMatSystemSurface::vfunc_199 (GetFontWidth) implementation.

extern "C" void GetCharABC_1405433B0(void*, int, int, int*, int*, int*);

// @decomp va=0x140548400 symbol=GetFontWidth_140548400 status=cleaned name=CMatSystemSurface::vfunc_199 subsys=physics
extern "C" DECOMP_NOINLINE int GetFontWidth_140548400(void* surface, int font, const char* format, ...)
{
    char text[1024];
    va_list args;
    va_start(args, format);
    s64 length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (size_t(length) > sizeof(text) - 1)
    {
        length = sizeof(text) - 1;
        text[length] = 0;
    }
    int width = 0;
    for (s64 i = 0; i < length; ++i)
    {
        int a, b, c;
        GetCharABC_1405433B0(surface, font, text[i], &a, &b, &c);
        if (i != 0)
            width += a;
        width += b;
        if (i != length - 1)
            width += c;
    }
    return width;
}
} // namespace src_u9

// --- Merged from ps1_get_extreme_large.cpp ---
namespace src_u10 {
// Source Engine vphysics: CPhysicsCollision::vfunc_7 (GetExtreme) implementation.

namespace
{
struct Node
{
    int child;
    int ledge;
    byte reserved[19];
    byte index;
};

struct Surface
{
    byte pad[0x20];
    int root;

    FORCEINLINE Node* Root()
    {
        return reinterpret_cast<Node*>(reinterpret_cast<byte*>(this) + root);
    }
};

struct Collision
{
    struct Methods
    {
        void* slots[12];
        Surface* (*GetSurface)(Collision*);
    }* methods;
};

struct Vector
{
    float x, y, z;
};
struct Trace;

extern "C" void* g_TraceMethods_1413A9A78[];
extern "C" byte g_TracePool_1641FECF0[];
extern "C" __declspec(dllimport) void* InterlockedPushEntrySList(void*, void*);
extern "C" void InitTrace_140591E20(Trace*, Collision*, const void*);
extern "C" void SelectLedge_140591C10(Trace*, byte*, int);
extern "C" void ExtremePoint_140592720(Trace*, const Vector&, Vector&);
extern "C" void FindVertex_1405932C0(Node*, Trace*, const Vector&, float&, Vector&);
extern "C" Vector g_Origin_167215060;

struct Matrix
{
    float m[3][4];
};

struct Trace
{
    struct Methods { void (*ExtremePoint)(Trace*, const Vector&, Vector&); }* methods;
    byte prefix[16];
    Surface* surface;
    void* part;
    byte* ledge;
    byte* allocation;
    byte storage[0x6c0 - 0x38];

    FORCEINLINE bool SelectRoot()
    {
        Node* root = surface->Root();
        if (!root->child)
        {
            SelectLedge_140591C10(this, reinterpret_cast<byte*>(root) + root->ledge, root->index);
            return true;
        }
        ledge = nullptr;
        part = nullptr;
        return false;
    }

    FORCEINLINE ~Trace()
    {
        methods = reinterpret_cast<Methods*>(g_TraceMethods_1413A9A78);
        if (allocation)
            InterlockedPushEntrySList(g_TracePool_1641FECF0, allocation - 16);
    }
};
}

// @decomp va=0x14058cb50 symbol=GetExtreme_14058CB50 status=cleaned name=CPhysicsCollision::vfunc_7 subsys=physics
extern "C" DECOMP_NOINLINE Vector* GetExtreme_14058CB50(void*, Vector* result, Collision* collision,
                                                     const Matrix& matrix, const Vector& direction)
{
    if (!collision)
    {
        *result = Vector{matrix.m[0][3], matrix.m[1][3], matrix.m[2][3]};
        return result;
    }

    Trace trace;
    InitTrace_140591E20(&trace, collision, &matrix);
    if (trace.SelectRoot())
    {
        Vector point;
        ExtremePoint_140592720(&trace, direction, point);
        *result = point;
    }
    else
    {
        Surface* surface = collision->methods->GetSurface(collision);
        float distance = -1000000.0f;
        Node* root = surface->Root();
        Vector best = {g_Origin_167215060.x, g_Origin_167215060.y, g_Origin_167215060.z};
        if (!root->child)
        {
            SelectLedge_140591C10(&trace, reinterpret_cast<byte*>(root) + root->ledge, root->index);
            Vector point;
            trace.methods->ExtremePoint(&trace, direction, point);
            float dot = point.x * direction.x + point.y * direction.y + point.z * direction.z;
            if (dot > -1000000.0f)
            {
                best.x = point.x;
                best.y = point.y;
                best.z = point.z;
            }
        }
        else
        {
            FindVertex_1405932C0(root + 1, &trace, direction, distance, best);
            auto next = reinterpret_cast<Node*>(reinterpret_cast<byte*>(root) + root->child);
            FindVertex_1405932C0(next, &trace, direction, distance, best);
        }
        *result = best;
    }
    return result;
}
} // namespace src_u10

// --- Merged from ps1_image_offset_large.cpp ---
namespace src_u11 {
// Source Engine vphysics: ImageOffset implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[31];
        bool (*IsCubeMap)(Texture*);
        void* pad[3];
        void (*ComputeMipLevelDimensions)(Texture*, int, int*, int*, int*);
        void* unused[3];
        int (*ImageSize)(Texture*);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    byte state[0x1c];
    int resources;
};

extern "C" int MemoryRequired_1401BFCD0(int, int, int, int, int, void*);
extern "C" int FaceSize_1405A34A0(Texture*, int, int);
}

// @decomp va=0x1405a35a0 symbol=ImageOffset_1405A35A0 status=cleaned name=ImageOffset subsys=physics
extern "C" DECOMP_NOINLINE int ImageOffset_1405A35A0(Texture* texture, int frame, int face, int mip, int format)
{
    int size = FaceSize_1405A34A0(texture, 0, format);
    int offset = (frame * texture->faces + face) * size;
    for (int i = 0; i < mip; ++i)
    {
        int width, height, depth;
        texture->methods->ComputeMipLevelDimensions(texture, i, &width, &height, &depth);
        offset += MemoryRequired_1401BFCD0(width, height, depth, 1, format, nullptr);
    }
    return offset;
}
} // namespace src_u11

// --- Merged from ps1_imagepixel_large.cpp ---
namespace src_u12 {
// Source Engine vphysics: CVTFTexture::vfunc_40 (PixelData) implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[20];
        int (*RowSize)(Texture*, int);
        int (*SliceSize)(Texture*, int);
        void* pad2[9];
        bool (*IsCubeMap)(Texture*);
        void* pad[3];
        void (*ComputeMipLevelDimensions)(Texture*, int, int*, int*, int*);
        void* unused[3];
        int (*ImageSize)(Texture*);
        void* imageInfo;
        byte* (*ImageData)(Texture*, int, int, int);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    float reflectivity[3];
    byte state[0x104 - 0x4c];
    u32 options;
};

struct Format
{
    const char* name;
    byte bytes;
    byte state[6];
    byte flags;
};
extern "C" const Format g_Formats_141716900[128];
}

// @decomp va=0x1405a32f0 size=93 status=cleaned subsys=physics symbol=TextureSliceSize_1405A32F0
extern "C" DECOMP_NOINLINE s32 TextureSliceSize_1405A32F0(const Texture* info, s32 level)
{
    s32 w = info->width >> level;
    if (w < 1) w = 1;
    s32 hInput = info->height >> level;
    unsigned hBits;
    _addcarry_u32(0, static_cast<unsigned>(hInput), 0, &hBits);
    s32 h = static_cast<s32>(hBits);
    if (h < 1) h = 1;
    s64 idx = static_cast<s64>(info->format) + 1;
    if (g_Formats_141716900[idx].flags & 1)
    {
        w = (w + 3) >> 2;
        h = (h + 3) >> 2;
    }
    const s32 row = g_Formats_141716900[idx].bytes * w;
    _ReadWriteBarrier();
    return row * h;
}

// @decomp va=0x1405a3380 symbol=PixelData_1405A3380 status=cleaned name=CVTFTexture::vfunc_40 subsys=physics
extern "C" DECOMP_NOINLINE byte* PixelData_1405A3380(Texture* texture, int frame, int face, int mip, int x, int y, int z)
{
    int slice = texture->methods->SliceSize(texture, mip);
    int row = texture->methods->RowSize(texture, mip);
    const Format& format = g_Formats_141716900[texture->format + 1];
    int bytes = (format.flags & 1) ? 0 : format.bytes;
    return texture->methods->ImageData(texture, frame, face, mip) + (x * bytes + y * row + z * slice);
}
} // namespace src_u12

// --- Merged from ps1_memory_bitmap_large.cpp ---
namespace src_u13 {
// Source Engine vphysics: vgui::MemoryBitmap::vfunc_0 (PaintMemoryBitmap) implementation.

namespace
{
struct Mesh
{
    u64 format;
    unsigned stride;
    unsigned offset;
    void* vertices;
};

struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* slots2[17];
        void (*Bind)(Context*, void*, void*);
        void* slots20[37];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[25];
        void* (*Lock)(Context*, int, Mesh*, int);
        void* slot84;
        void (*Unlock)(Context*, int);
        void* slots86[10];
        void (*Draw)(Context*, Mesh*, int);
        void* slots97[47];
        void (*PopTarget)(Context*);
    }* methods;

    void Release() { methods->Release(this); }
};

struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B320;

struct ContextRef
{
    Context* p;
    ContextRef(Context* ctx) : p(ctx) {}
    ~ContextRef() { p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct Color { byte r, g, b, a; };

struct Surface
{
    byte reserved[24];
    int x, y;
    float alpha;
    byte pad[20];
    Color color;
    byte pad2[20];
    void* material;
    byte pad3[0x124 - 0x58];
    int texture;
};

struct Bitmap
{
    struct Methods
    {
        void* slots[3];
        void (*Size)(Bitmap*, int*, int*);
    }* methods;

    bool loaded, valid;
    const byte* pixels;
    int x, y;
    Color color;
    int width, height, texture;
};

struct TextureDictionary
{
    struct Methods
    {
        void* slots[7];
        void* (*Material)(TextureDictionary*, int);
        void* slot;
        void (*Coords)(TextureDictionary*, int, float*, float*, float*, float*);
    }* methods;
};

struct Vertex { float x, y, u, v; };
extern "C" TextureDictionary g_Textures_141F0B080;
extern "C" Surface g_Surface_1641EE770;
extern "C" void Upload_14054CEA0(Bitmap*, const byte*, int, int);
extern "C" void Flush_140544790(Surface*);
extern "C" bool Clip_14053B900(Vertex*, Vertex*, Vertex*, Vertex*);
extern "C" void Draw_14053FD30(Surface*, Vertex*, Vertex*, Color*);

static FORCEINLINE void Select(int id)
{
    if (id != g_Surface_1641EE770.texture)
    {
        Flush_140544790(&g_Surface_1641EE770);
        g_Surface_1641EE770.texture = id;
        if (id == -1)
        {
            ContextRef ctx = GetContext();
            ctx->methods->Bind(ctx, g_Surface_1641EE770.material, nullptr);
        }
    }
}

static FORCEINLINE void SetColor(int r, int g, int b, int a)
{
    auto& surface = g_Surface_1641EE770;
    surface.color.r = byte(r);
    surface.color.g = byte(g);
    surface.color.b = byte(b);
    surface.color.a = byte(int(a * surface.alpha));
}

static FORCEINLINE void Paint(int x, int y, int x1, int y1)
{
    auto& s = g_Surface_1641EE770;
    if (!s.color.a)
        return;
    float u0, v0, u1, v1;
    auto& dict = g_Textures_141F0B080;
    dict.methods->Coords(&dict, s.texture, &u0, &v0, &u1, &v1);
    Vertex input[2] = {
        {float(s.x + x), float(s.y + y), u0, v0},
        {float(s.x + x1), float(s.y + y1), u1, v1}
    };
    Vertex output[2];
    if (Clip_14053B900(input, input + 1, output, output + 1))
    {
        void* material = dict.methods->Material(&dict, s.texture);
        if (!material)
            material = s.material;
        {
            ContextRef ctx = GetContext();
            ctx->methods->Bind(ctx, material, nullptr);
        }
        Draw_14053FD30(&s, output, output + 1, &s.color);
    }
}
}

// @decomp va=0x14054cc50 symbol=PaintMemoryBitmap_14054CC50 status=cleaned name=vgui::MemoryBitmap::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void PaintMemoryBitmap_14054CC50(Bitmap* bitmap)
{
    if (!bitmap->valid)
        return;
    if (!bitmap->loaded)
        Upload_14054CEA0(bitmap, bitmap->pixels, bitmap->width, bitmap->height);
    Select(bitmap->texture);
    const Color& color = bitmap->color;
    SetColor(color.r, color.g, color.b, color.a);
    int width, height;
    bitmap->methods->Size(bitmap, &width, &height);
    Paint(bitmap->x, bitmap->y, bitmap->x + width, bitmap->y + height);
}
} // namespace src_u13

// --- Merged from ps1_next_block_large.cpp ---
namespace src_u14 {
// Source Engine vphysics: NextBlock implementation.

namespace
{
extern "C" const char* ParseToken_140328120(const char*, char*, int);

struct TokenBuffer
{
    byte reserved[16];
    char key[1024];
};

static FORCEINLINE void ReadTokenPair(PhysicsTextParser::State* parser, char* key, char* value)
{
    char token[1024];
    const char* next = ParseToken_140328120(parser->current, token, sizeof(token));
    if (ptrdiff_t(strlen(token)) < 1024)
    {
        strncpy(key, token, 1024);
        key[1023] = 0;
        _strlwr(key);
    }
    if (strcmp(key, "}") == 0)
        *value = 0;
    else
    {
        next = ParseToken_140328120(next, token, sizeof(token));
        if (ptrdiff_t(strlen(token)) < 1024)
        {
            strncpy(value, token, 1024);
            value[1023] = 0;
            _strlwr(value);
        }
    }
    parser->current = next;
}
}

// @decomp va=0x140593410 symbol=NextBlock_140593410 status=cleaned name=NextBlock subsys=physics
extern "C" DECOMP_NOINLINE void NextBlock_140593410(PhysicsTextParser::State* parser)
{
    TokenBuffer buffer;
    char value[1024];
    char* key = buffer.key;
    while (parser->current)
    {
        ReadTokenPair(parser, key, value);
        if (!strcmp(value, "{"))
        {
            strcpy(parser->block, key);
            return;
        }
    }
}
} // namespace src_u14

// --- Merged from ps1_orient_cube_large.cpp ---
namespace src_u15 {
// Source Engine vphysics: CVTFTexture::vfunc_47 (OrientCubeMap) implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[31];
        bool (*IsCubeMap)(Texture*);
        void* pad[3];
        void (*ComputeMipLevelDimensions)(Texture*, int, int*, int*, int*);
        void* unused[3];
        int (*ImageSize)(Texture*);
        void* imageInfo;
        byte* (*ImageData)(Texture*, int, int, int);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    float reflectivity[3];
    byte state[0x104 - 0x4c];
    u32 options;
};
extern "C" bool Rotate_1401B8950(byte*, byte*, int, int);
extern "C" bool FlipA_1401B8BD0(byte*, byte*, int, int, int);
extern "C" bool FlipB_1401B8D00(byte*, byte*, int, int, int);
}

// @decomp va=0x1405a4640 symbol=OrientCubeMap_1405A4640 status=cleaned name=CVTFTexture::vfunc_47 subsys=physics
extern "C" DECOMP_NOINLINE void OrientCubeMap_1405A4640(Texture* texture)
{
    if (!texture->methods->IsCubeMap(texture))
        return;
    for (int mip = 0; mip < texture->mips; ++mip)
    {
        int width, height, depth;
        texture->methods->ComputeMipLevelDimensions(texture, mip, &width, &height, &depth);
        for (int frame = 0; frame < texture->frames; ++frame)
        {
            for (int face = 0; face < 6; ++face)
            {
                int format = texture->format;
                int size = width;
                byte* data = texture->methods->ImageData(texture, frame, face, mip);
                switch (face)
                {
                case 0:
                case 4:
                    Rotate_1401B8950(data, data, size, format);
                    FlipA_1401B8BD0(data, data, size, size, format);
                    break;
                case 1:
                    Rotate_1401B8950(data, data, size, format);
                    FlipB_1401B8D00(data, data, size, size, format);
                    break;
                case 2:
                    if (Rotate_1401B8950(data, data, size, format))
                        Rotate_1401B8950(data, data, size, format);
                    FlipB_1401B8D00(data, data, size, size, format);
                    break;
                case 3:
                    FlipB_1401B8D00(data, data, size, size, format);
                    break;
                case 5:
                    FlipB_1401B8D00(data, data, size, size, format);
                    Rotate_1401B8950(data, data, size, format);
                    break;
                }
            }
        }
    }
}
} // namespace src_u15

// --- Merged from ps1_paint_traverse_large.cpp ---
namespace src_u16 {
// Source Engine vphysics: CMatSystemSurface::vfunc_141 (PaintTraverseEx) implementation.

namespace
{
struct Stencil
{
    bool enabled;
    int fail, zFail, pass, compare, reference;
    unsigned testMask, writeMask;

    Stencil()
    {
        enabled = false;
        fail = zFail = 1;
        pass = 1;
        compare = 8;
        reference = 0;
        testMask = writeMask = ~0u;
    }
};

struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* slots2[24];
        void (*Clear)(Context*, bool, bool, bool);
        void* slots27[30];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[91];
        void (*SetStencil)(Context*, const Stencil&);
    }* methods;

    void Release() { methods->Release(this); }
};

struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B320;

struct ContextRef
{
    Context* p;
    ContextRef(Context* ctx) : p(ctx) {}
    ~ContextRef() { if (p) p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct PanelSystem
{
    struct Methods
    {
        void* slots[31];
        bool (*Visible)(PanelSystem*, void*);
        void* slots32[11];
        bool (*IsPopup)(PanelSystem*, void*);
        void* slot44;
        bool (*FullyVisible)(PanelSystem*, void*);
        void* slots46[18];
        void (*Paint)(PanelSystem*, void*, bool, bool, bool);
    }* methods;
};

struct Surface
{
    byte reserved[0xc0];
    void* root;
    byte pad[0x10150 - 0xc8];
    void* popups[8];
    int popupCount;
    byte pad2[0x10248 - 0x10194];
    float z;
};

static PanelSystem* g_Panels_14D40B358;
static bool g_Drawing_16721506F;
extern "C" bool g_Clipping_14D4108BE;
extern "C" void BeginDrawing_14053EFC0(Surface*);
extern "C" void PreparePanels_140546650(Surface*, void*, bool);
}

// @decomp va=0x140546a80 symbol=PaintTraverseEx_140546A80 status=cleaned name=CMatSystemSurface::vfunc_141 subsys=physics
extern "C" DECOMP_NOINLINE void PaintTraverseEx_140546A80(Surface* surface, void* panel, bool paintPopups)
{
    if (!g_Panels_14D40B358->methods->Visible(g_Panels_14D40B358, panel))
        return;

    PreparePanels_140546650(surface, panel, false);
    ContextRef ctx = GetContext();
    bool topLevel = false;
    Stencil state;
    if (!g_Drawing_16721506F)
    {
        topLevel = true;
        BeginDrawing_14053EFC0(surface);
        ctx->methods->Clear(ctx, false, true, true);
    }

    float savedZ = surface->z;
    surface->z = 0;
    if (panel == surface->root)
        g_Panels_14D40B358->methods->Paint(g_Panels_14D40B358, panel, true, true, true);
    else if (!paintPopups || !g_Panels_14D40B358->methods->IsPopup(g_Panels_14D40B358, panel))
        g_Panels_14D40B358->methods->Paint(g_Panels_14D40B358, panel, true, true, true);

    if (paintPopups)
    {
        for (int i = 0; i < surface->popupCount; ++i)
        {
            if (g_Panels_14D40B358->methods->FullyVisible(g_Panels_14D40B358, surface->popups[i]))
                g_Panels_14D40B358->methods->Paint(g_Panels_14D40B358, surface->popups[i], true, true, true);
        }
        surface->popupCount = 0;
    }
    surface->z = savedZ;
    if (topLevel)
    {
        state.enabled = false;
        ctx->methods->SetStencil(ctx, state);
        g_Clipping_14D4108BE = false;
        ContextRef bind = GetContext();
        bind->methods->RestoreMatrix(bind, 2);
        bind->methods->RestoreMatrix(bind, 0);
        bind->methods->RestoreMatrix(bind, 1);
        g_Drawing_16721506F = false;
    }
}
} // namespace src_u16

// --- Merged from ps1_popup_front_large.cpp ---
namespace src_u17 {
// Source Engine vphysics: CMatSystemSurface::vfunc_110 (MovePopupToFront) implementation.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Panel
{
    struct Methods
    {
        void* slots[42];
        bool (*HasParent)(Panel*, void*, void*);
        void* more[17];
        const char* (*Name)(Panel*, void*);
    }* methods;
};

struct Input
{
    struct Methods
    {
        void* slots[21];
        void* (*Modal)(Input*);
    }* methods;
};

struct VGui
{
    struct Methods
    {
        void* slots[23];
        void (*Post)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};

struct PopupList;
extern "C" Panel* g_Panel_14D40B358;
extern "C" Input* g_Input_14D40B3B8;
extern "C" VGui* g_VGui_14D40B3C0;
static bool g_SpewFocus_14D4109DA;
extern "C" void Remove_14038D5C0(PopupList*, int);
extern "C" void Grow_14029F440(PopupList*);

struct PopupList
{
    void** items;
    u64 capacity, grow;
    int count;

    FORCEINLINE int Find(void* panel)
    {
        for (int i = 0; i < count; ++i)
            if (items[i] == panel)
                return i;
        return -1;
    }

    FORCEINLINE void Move(int index, void* panel)
    {
        Remove_14038D5C0(this, index);
        int tail = count;
        Grow_14029F440(this);
        items[tail] = panel;
    }
};

struct Surface
{
    byte pad[0xd0];
    PopupList popups;
};

static FORCEINLINE void* Modal()
{
    return g_Input_14D40B3B8->methods->Modal(g_Input_14D40B3B8);
}
}

// @decomp va=0x140548570 symbol=MovePopupToFront_140548570 status=cleaned name=CMatSystemSurface::vfunc_110 subsys=physics
extern "C" DECOMP_NOINLINE void MovePopupToFront_140548570(Surface* self, void* panel)
{
    int index = self->popups.Find(panel);
    if (index == -1)
        return;
    if (index != self->popups.count - 1)
    {
        self->popups.Move(index, panel);
        if (g_SpewFocus_14D4109DA)
            g_Panel_14D40B358->methods->Name(g_Panel_14D40B358, panel);
    }
    if (Modal())
    {
        auto methods = g_Panel_14D40B358->methods;
        if (!methods->HasParent(g_Panel_14D40B358, panel, Modal()))
        {
            void* modal = Modal();
            index = self->popups.Find(modal);
            if (index != -1)
                self->popups.Move(index, modal);
        }
    }
    g_VGui_14D40B3C0->methods->Post(g_VGui_14D40B3C0, panel, new KeyValues("OnMovedPopupToFront"), nullptr, 0.0f);
}
} // namespace src_u17

// --- Merged from ps1_register_concommand_large.cpp ---
namespace src_u18 {
// Source Engine vphysics: CCvar::RegisterConCommand implementation.

namespace
{
struct Callback
{
    void* function;
    void* context;
};
struct Callbacks
{
    Callback* data;
    u64 capacity, grow;
    int count;
};
struct Command
{
    struct Methods
    {
        void* reserved;
        bool (*IsCommand)(Command*);
        bool (*IsFlagSet)(Command*, unsigned);
        void* slots[3];
        const char* (*Name)(Command*);
        void* more[3];
        bool (*IsRegistered)(Command*);
    }* methods;
    Command* next;
    bool registered;
    const char* name;
    const char* help;
    const char* usage;
    u64 pad;
    unsigned flags;
    byte reserved[12];
    Command* parent;
    const char* defaultValue;
    byte pad2[40];
    Callbacks callbacks;
};

struct Query
{
    struct Methods
    {
        void* slots[8];
        bool (*CanLink)(Query*, Command*, Command*);
    }* methods;
};
struct Registry
{
    byte pad[80];
    Command* first;
    byte table[8];
};

extern "C" Query* g_Query_14D411708;
extern "C" Command* Find_140597A00(void*, const char*);
extern "C" void Add_14059A350(void*, Command*);
extern "C" void Append_1403455A0(Callbacks*, Callback*);

static FORCEINLINE void Merge(Command* cmd, Command* existing)
{
    if (cmd->defaultValue && existing->defaultValue && cmd->methods->IsFlagSet(cmd, 0x2000))
        existing->methods->IsFlagSet(existing, 0x2000);
    cmd->parent = existing->parent;
    existing->flags |= cmd->flags & 0x2b00000;
    existing->flags |= cmd->flags & 0x4000000;
    if (cmd->callbacks.count)
    {
        for (int i = 0; i < cmd->callbacks.count; ++i)
            Append_1403455A0(&existing->callbacks, &cmd->callbacks.data[i]);
        cmd->callbacks.count = 0;
    }
    if (cmd->help && strlen(cmd->help) && (!existing->help || !strlen(existing->help)))
        existing->help = cmd->help;
    if (cmd->usage && strlen(cmd->usage) && (!existing->usage || !strlen(existing->usage)))
        existing->usage = cmd->usage;
}
}

// @decomp va=0x140597fe0 symbol=RegisterConCommand_140597FE0 status=cleaned name=CCvar::RegisterConCommand subsys=physics
extern "C" DECOMP_NOINLINE void RegisterConCommand_140597FE0(Registry* registry, Command* cmd)
{
    if (cmd->methods->IsRegistered(cmd))
        return;
    cmd->registered = true;
    auto name = cmd->methods->Name(cmd);
    if (!name || !*name)
    {
        cmd->next = nullptr;
        return;
    }
    Command* existing = Find_140597A00(registry->table, cmd->methods->Name(cmd));
    if (existing)
    {
        if (!cmd->methods->IsCommand(cmd) && !existing->methods->IsCommand(existing) &&
            g_Query_14D411708->methods->CanLink(g_Query_14D411708, cmd, existing))
            Merge(cmd, existing);
        cmd->next = nullptr;
        return;
    }
    cmd->next = registry->first;
    registry->first = cmd;
    Add_14059A350(registry->table, cmd);
}
} // namespace src_u18

// --- Merged from ps1_release_entries_large.cpp ---
namespace src_u19 {
// Source Engine vphysics: ReleaseEntries implementation.

namespace
{
struct Entry
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Entry*);
    }* methods;
};
struct Node
{
    u16 left, right, parent, color;
    Entry* item;
};
struct Tree
{
    void* less;
    Node* nodes;
    byte reserved[0x10];
    u16 root;
};
struct Manager
{
    void* methods;
    Tree entries;
};
extern "C" Node& Links_1406B6CA0(Tree*, u16);
extern "C" void Clear_140698A20(Tree*);

static FORCEINLINE u16 First(Tree* tree, u16 i)
{
    while (Links_1406B6CA0(tree, i).left != 0xffff)
        i = Links_1406B6CA0(tree, i).left;
    return i;
}

static FORCEINLINE u16 Next(Tree* tree, u16 i)
{
    if (Links_1406B6CA0(tree, i).right != 0xffff)
        return First(tree, Links_1406B6CA0(tree, i).right);
    u16 parent = Links_1406B6CA0(tree, i).parent;
    while (Links_1406B6CA0(tree, Links_1406B6CA0(tree, i).parent).right == i)
    {
        i = parent;
        if (i == 0xffff)
            break;
        parent = Links_1406B6CA0(tree, i).parent;
    }
    return parent;
}
}

// @decomp va=0x1405bdea0 symbol=ReleaseEntries_1405BDEA0 status=cleaned name=ReleaseEntries subsys=physics
extern "C" DECOMP_NOINLINE void ReleaseEntries_1405BDEA0(Manager* manager)
{
    for (int i = First(&manager->entries, manager->entries.root); i != 0xffff; i = Next(&manager->entries, u16(i)))
    {
        Entry* item = manager->entries.nodes[u16(i)].item;
        item->methods->Release(item);
    }
    Clear_140698A20(&manager->entries);
}
} // namespace src_u19

// --- Merged from ps1_resource_data_large.cpp ---
namespace src_u20 {
// Source Engine vphysics: CVTFTexture::vfunc_7 (ResourceData) implementation.

namespace
{
struct Resource
{
    int size;
    int used;
    void* data;
};
struct Entry
{
    unsigned type;
    unsigned location;
};
template<class T> struct List
{
    T* items;
    byte storage[16];
    int count;
};
struct Texture
{
    byte state[0xa0];
    List<Entry> entries;
    List<Resource> resources;
    List<Resource> freeList;
};
extern "C" Entry* GetResource_1405A28A0(Texture*, unsigned);
}

// @decomp va=0x1405a1d80 symbol=ResourceData_1405A1D80 status=cleaned name=CVTFTexture::vfunc_7 subsys=physics
extern "C" DECOMP_NOINLINE void* ResourceData_1405A1D80(Texture* texture, unsigned type, size_t* size)
{
    Entry* entry = GetResource_1405A28A0(texture, type & 0xffffff);
    if (entry)
    {
        if (!(entry->type & 0x02000000))
        {
            int index = int(entry - texture->entries.items);
            Resource& resource = texture->resources.items[index];
            if (size)
                *size = resource.used;
            return resource.data;
        }
        if (size)
            *size = sizeof(entry->location);
        return &entry->location;
    }
    if (size)
        *size = 0;
    return nullptr;
}
} // namespace src_u20

// --- Merged from ps1_rotate_face_large.cpp ---
namespace src_u21 {
// Source Engine vphysics: RotateFace implementation.

namespace
{
struct Vector3
{
    float x, y, z;
};
}

// @decomp va=0x1405a3f80 symbol=RotateFace_1405A3F80 status=cleaned name=RotateFace subsys=physics
extern "C" DECOMP_NOINLINE void RotateFace_1405A3F80(Vector3* dst, const Vector3* src, int face)
{
    switch (face)
    {
    case 0:
        dst->x = src->z;
        dst->z = -src->x;
        break;
    case 1:
        dst->x = -src->z;
        dst->z = src->x;
        break;
    case 2:
        dst->x = -src->x;
        dst->y = src->z;
        dst->z = src->y;
        break;
    case 3:
        dst->x = src->x;
        dst->y = -src->z;
        dst->z = src->y;
        break;
    case 5:
        dst->x = -src->x;
        dst->z = -src->z;
        // Fall through.
    case 4:
        _ReadWriteBarrier();
        break;
    default:
        __assume(0);
    }
}
} // namespace src_u21

// --- Merged from ps1_serialize_large.cpp ---
namespace src_u22 {
// Source Engine vphysics: SerializeImage implementation.

namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[31];
        bool (*IsCubeMap)(Texture*);
        void* pad[3];
        void (*ComputeMipLevelDimensions)(Texture*, int, int*, int*, int*);
        int (*MipSize)(Texture*, int);
        void* unused[2];
        int (*ImageSize)(Texture*);
        void* imageInfo;
        byte* (*ImageData)(Texture*, int, int, int);
    }* methods;
    int major, minor;
    int width, height, depth, format;
    int mips, faces, frames, allocated;
    u32 flags;
    byte* image;
    float reflectivity[3];
    byte state[0x104 - 0x4c];
    u32 options;
};

struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((error & 1) || (flags & 8))
            return false;
        if (put < offset || capacity < put - offset + size)
        {
            if (!putOverflow(this, size))
            {
                error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > maxPut)
        {
            if (!(flags & 8) && !(error & 1))
            {
                if (CheckPut(1))
                    data[end - offset] = 0;
                else
                {
                    _ReadWriteBarrier();
                    error &= ~1;
                }
            }
            maxPut = end;
        }
    }
};
}
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static FORCEINLINE void Put_14047EC90(Buffer* b, const void* data, ptrdiff_t size)
{
    if (size && b->CheckPut(size))
    {
        ptrdiff_t position = static_cast<const volatile Buffer*>(b)->put - b->offset;
        Copy_14119E100(b->data + position, data, size);
        b->put += size;
        b->Terminate(b->put);
    }
}

// @decomp va=0x1405a2c70 symbol=SerializeImage_1405A2C70 status=cleaned name=SerializeImage subsys=physics
extern "C" DECOMP_NOINLINE bool SerializeImage_1405A2C70(Texture* texture, Buffer* output)
{
    for (int mip = texture->mips - 1; mip >= 0; --mip)
    {
        int size = texture->methods->MipSize(texture, mip);
        for (int frame = 0; frame < texture->frames; ++frame)
        {
            for (int face = 0; face < texture->faces; ++face)
            {
                byte* data = texture->methods->ImageData(texture, frame, face, mip);
                Put_14047EC90(output, data, size);
            }
        }
    }
    return !output->error;
}
} // namespace src_u22

// --- Merged from ps1_solid_builder_destroy_large.cpp ---
namespace src_u23 {
// Source Engine vphysics: DestroySolidBuilder implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}


extern "C" void Delete_14117FCF0(void*, size_t);
struct Result
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Result*, int);
    }* methods;
    int last;
    struct Entry { void* key; void* value; }* entries;
};
struct Face
{
    struct Methods
    {
        void (*Release)(Face*, int);
    }* methods;
    void* owner;
    Face* next;
    Face* prev;
};
struct Block
{
    byte data[32];
    Block* next;
};
struct Solid
{
    byte state[0x58];
    Face* head;
    int count;
    void* points;
    int pointCount;
    void* edges;
    int edgeCount;
    Block* blocks;

    static FORCEINLINE void Free(void*& data, void* allocation)
    {
        if (allocation)
        {
            Allocator* mem = Memory();
            mem->methods->Free(mem, allocation);
            data = nullptr;
        }
    }

    FORCEINLINE void Clear()
    {
        while (Face* face = head)
        {
            if (face->prev)
                face->prev->next = face->next;
            else
                head = face->next;
            if (face->next)
                face->next->prev = face->prev;
            face->next = reinterpret_cast<Face*>(-1);
            --count;
            face->methods->Release(face, 1);
        }
        for (Block* block = blocks; block; )
        {
            Block* next = block->next;
            Delete_14117FCF0(block, 48);
            block = next;
        }
        void* edgeStorage = edges;
        blocks = nullptr;
        Free(edges, edgeStorage);
        Free(points, points);
    }
};
struct Builder
{
    Solid* solid;
    void* source;
    Result* result;
};
}

// @decomp va=0x140557510 symbol=DestroySolidBuilder_140557510 status=cleaned name=DestroySolidBuilder subsys=physics
extern "C" DECOMP_NOINLINE void DestroySolidBuilder_140557510(Builder* self)
{
    for (int i = self->result->last; i >= 0; --i)
    {
        if (void* entry = self->result->entries[i].value)
            Delete_14117FCF0(entry, 16);
    }
    if (self->result)
        self->result->methods->Release(self->result, 1);
    self->result = nullptr;
    if (Solid* solid = self->solid)
    {
        solid->Clear();
        Delete_14117FCF0(solid, 0x98);
    }
    self->solid = nullptr;
}
} // namespace src_u23
