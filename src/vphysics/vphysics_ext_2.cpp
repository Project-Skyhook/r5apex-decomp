// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <new>
#include <intrin.h>

// --- Merged from ps1_surface_copy_large.cpp ---
namespace src_u0 {
// Source Engine vphysics: CopySurface implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
struct Surface
{
    byte reserved[0x24];
    int index;
};
struct Shape
{
    void* methods;
    Surface* surface;
    Surface* original;
    byte state[0x20];
    float scale[3];
    byte settings[12];
    void* cache;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Setup_14058AEB0(Shape*);
}

// @decomp va=0x14058afe0 symbol=CopySurface_14058AFE0 status=cleaned name=CopySurface subsys=physics
extern "C" DECOMP_NOINLINE void CopySurface_14058AFE0(Shape* shape, const void* src, unsigned length, int index)
{
    unsigned size = length + 32;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    void* allocation = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
    *static_cast<u32*>(allocation) = 0x65981234;
    auto surface = reinterpret_cast<Surface*>((uintptr_t(allocation) + 31) & ~uintptr_t(15));
    reinterpret_cast<void**>(surface)[-1] = allocation;
    shape->surface = surface;
    shape->original = surface;
    memcpy(surface, src, length);
    shape->surface->index = index;
    shape->scale[0] = 1.0f;
    shape->scale[1] = 1.0f;
    shape->scale[2] = 1.0f;
    Setup_14058AEB0(shape);
    shape->cache = nullptr;
}
} // namespace src_u0

// --- Merged from ps1_surface_table_large.cpp ---
namespace src_u1 {
extern "C" char* LowerCase_1411C1878(char*);
extern "C" int ParseInt_1411ADD80(const char*);
// Source Engine vphysics: CVPhysicsParse::vfunc_6 (ParseSurfaceTable) implementation.

namespace
{
extern "C" const char* ParseToken_140328120(const char*, char*, int);

struct TokenBuffer
{
    byte reserved[16];
    char key[1024];
};

struct Parser
{
    void** methods;
    const char* current;
    char block[1024];

    FORCEINLINE void Read(char* key, char* value)
    {
        char token[1024];
        const char* next = ParseToken_140328120(current, token, sizeof(token));
        if (ptrdiff_t(strlen(token)) < 1024)
        {
            strncpy(key, token, 1024);
            key[1023] = 0;
            LowerCase_1411C1878(key);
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
                LowerCase_1411C1878(value);
            }
        }
        current = next;
    }
};

struct Surfaces
{
    struct Methods
    {
        void* reserved[3];
        int (*Index)(Surfaces*, const char*);
    }* methods;
};
extern "C" Surfaces* g_SurfaceProps_14171F278;
extern "C" void NextBlock_140593410(Parser*);
}

// @decomp va=0x140594b30 symbol=ParseSurfaceTable_140594B30 status=cleaned name=CVPhysicsParse::vfunc_6 subsys=physics
extern "C" DECOMP_NOINLINE void ParseSurfaceTable_140594B30(Parser* parser, int* table)
{
    TokenBuffer buffer;
    char value[1024];
    char* key = buffer.key;
    *key = 0;
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        int surface = g_SurfaceProps_14171F278->methods->Index(g_SurfaceProps_14171F278, key);
        int index = ParseInt_1411ADD80(value);
        if (index < 128)
            table[index] = surface;
    }
}

namespace
{
struct PackedToken
{
    u16 kind;
    u16 typeIdx;
    u16 dataIdx;
    u16 nameIdx;
};

struct PackedHeader
{
    u32 pad00;
    u16 count;
};

struct PackedParser
{
    void* vtbl;
    PackedHeader* header;
    PackedToken* tokens;
    u16* strOffsets;
    u8* strData;
    s32 cur;
    s32 saved;
};

struct TypeEntry
{
    const char* defaultName;
    const char* const* names;
    u64 pad10;
};

extern "C" TypeEntry g_PackedTypes_14171F280[];
}

static FORCEINLINE void AdvanceSection(PackedParser* self)
{
    while (self->cur < self->header->count)
    {
        int next = self->cur;
        u16 token = self->tokens[next].kind;
        self->cur = next + 1;
        if (token == 1)
        {
            self->saved = next;
            return;
        }
    }
}

// @decomp va=0x140595e00 symbol=CVPhysicsPackedParser_NextSection status=cleaned name=CVPhysicsPackedParser::vfunc_8 subsys=physics
extern "C" DECOMP_NOINLINE void CVPhysicsPackedParser_NextSection(PackedParser* selfInput)
{
    u64 selfBits;
    _addcarry_u64(0, reinterpret_cast<u64>(selfInput), 0, &selfBits);
    PackedParser* self = reinterpret_cast<PackedParser*>(selfBits);
    AdvanceSection(self);
}

// @decomp va=0x140595ff0 symbol=ReadSurfaceTable_140595FF0 status=cleaned name=ReadSurfaceTable subsys=physics
extern "C" DECOMP_NOINLINE void ReadSurfaceTable_140595FF0(PackedParser* self, int* destination)
{
    u64 outBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(destination)));
    int* out = reinterpret_cast<int*>(outBits);
    self = reinterpret_cast<PackedParser*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));

    for (int i = self->cur; i < self->header->count; ++i)
    {
        PackedToken* tok = &self->tokens[i];
        u16 kind = tok->kind;
        if (kind == 0)
        {
            const char* key;
            u16 type = tok->typeIdx;
            if (type >= 7)
                key = reinterpret_cast<const char*>(self->strData + self->strOffsets[tok->dataIdx]);
            else if (tok->kind == 0)
                key = g_PackedTypes_14171F280[tok->typeIdx].names[tok->dataIdx * 4];
            else
                key = g_PackedTypes_14171F280[tok->typeIdx].defaultName;

            int value = g_SurfaceProps_14171F278->methods->Index(g_SurfaceProps_14171F278, key);
            const char* text = reinterpret_cast<const char*>(self->strData + self->strOffsets[self->tokens[i].nameIdx]);
            int index = ParseInt_1411ADD80(text);
            if (index < 128)
                out[index] = value;
        }
        else if (kind == 2)
        {
            self->cur = i + 1;
            AdvanceSection(self);
            return;
        }
    }
}
} // namespace src_u1

// --- Merged from ps1_text_height_large.cpp ---
namespace src_u2 {
// Source Engine vphysics: CMatSystemSurface::vfunc_198 (DrawTextHeight) implementation.

extern "C" __declspec(noalias) void GetCharABC_1405433B0(void*, int, int, int*, int*, int*);

extern "C" int FontTall_140543280(void*, int);
extern "C" __declspec(noalias) void FindBreak_140547BE0(void*, int, const char*, int&, int&);

// @decomp va=0x140547e40 symbol=DrawTextHeight_140547E40 status=cleaned name=CMatSystemSurface::vfunc_198 subsys=physics
extern "C" DECOMP_NOINLINE void DrawTextHeight_140547E40(void* surface, int font, int width, int& height,
                                                          const char* format, ...)
{
    if (!font)
        return;
    char text[8192];
    va_list args;
    va_start(args, format);
    s64 length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (size_t(length) > sizeof(text) - 1)
    {
        length = sizeof(text) - 1;
        text[length] = 0;
    }

    int x = 0;
    int y = 0;
    int step = FontTall_140543280(surface, font);
    int count = 0;
    int pixels = 0;
    for (int i = 0; i < int(length); i += count)
    {
        FindBreak_140547BE0(surface, font, text + i, count, pixels);
        if (text[i] == '\n')
        {
            x = 0;
            y += step;
            count = 1;
            continue;
        }
        if (!count)
        {
            count = 1;
            continue;
        }
        if (x + pixels >= width)
        {
            x = 0;
            if (pixels >= width)
                break;
            y += step;
        }

        for (int j = 0; j < count; ++j)
        {
            int a, b, c;
            GetCharABC_1405433B0(surface, font, text[i + j], &a, &b, &c);
            x += a + b + c;
        }
    }
    height = y + step;
}
} // namespace src_u2

// --- Merged from ps1_text_rect_large.cpp ---
namespace src_u3 {
// Source Engine vphysics: CMatSystemSurface::vfunc_197 (DrawColoredTextRect) implementation.


extern "C" int FontTall_140543280(void*, int);
extern "C" __declspec(noalias) void FindBreak_140547BE0(void*, int, const char*, int&, int&);



namespace
{
struct Localize
{
    struct Methods
    {
        void* reserved[13];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct Surface
{
    byte pad[0x40];
    int x, y;
    byte state[0xc8];
    int font;
};
static Localize* g_Localize_14D40B388;
extern "C" void SetColor_140544AA0(Surface*, int, int, int, int);
extern "C" void PrintText_1405450C0(Surface*, const wchar_t*, int);
}

// @decomp va=0x140548040 symbol=DrawColoredTextRect_140548040 status=cleaned name=CMatSystemSurface::vfunc_197 subsys=physics
extern "C" DECOMP_NOINLINE void DrawColoredTextRect_140548040(Surface* surface, int font, int x, int y,
                                                              int width, int height, int r, int g, int b, int a,
                                                              const char* format, ...)
{
    if (!font)
        return;
    char text[8192];
    va_list args;
    va_start(args, format);
    s64 length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (size_t(length) > sizeof(text) - 1)
    {
        length = sizeof(text) - 1;
        text[length] = 0;
    }

    surface->x = x;
    surface->y = y;
    SetColor_140544AA0(surface, r, g, b, a);
    surface->font = font;
    int step = FontTall_140543280(surface, font);
    int start = x;
    int right = x + width;
    int bottom = y + height;
    int count = 0;
    int pixels = 0;
    char word[512];
    for (int i = 0; i < int(length); i += count)
    {
        FindBreak_140547BE0(surface, font, text + i, count, pixels);
        if (text[i] == '\n')
        {
            x = start;
            y += step;
            count = 1;
            continue;
        }
        if (x + pixels >= right)
        {
            x = start;
            if (x + pixels >= right)
                break;
            y += step;
        }
        if (y + step >= bottom)
            break;
        if (count <= 0)
        {
            ++count;
            continue;
        }
        s64 size = count + 1;
        strncpy(word, text + i, size);
        if (size > 0)
            word[size - 1] = 0;
        surface->x = x;
        surface->y = y;
        wchar_t localized[1024];
        g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, word, localized, 1024);
        PrintText_1405450C0(surface, localized, int(wcslen(localized)));
        x += pixels;
    }
}
} // namespace src_u3

// --- Merged from ps1_text_width_large.cpp ---
namespace src_u4 {
// Source Engine vphysics: CMatSystemSurface::vfunc_203 (GetTextWidth) implementation.

namespace
{
struct Localize
{
    struct Methods
    {
        void* reserved[13];
        int (*Convert)(Localize*, const char*, wchar_t*, int);
    }* methods;
};
struct FontVar
{
    byte state[0x58];
    const char* value;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" int g_Flags_141F0C338;
extern "C" FontVar* g_Font_141F0C348;
extern "C" u16 (*g_GetFont_14D410AB8)(const char*, const char*);
extern "C" void (*g_Measure_14D410AA0)(const char*, u16, float, int, float*, float*);
extern "C" void ConvertText_14053CB70(char*, const wchar_t*, int);
}

// @decomp va=0x1405482d0 symbol=GetTextWidth_1405482D0 status=cleaned name=CMatSystemSurface::vfunc_203 subsys=physics
extern "C" DECOMP_NOINLINE int GetTextWidth_1405482D0(void*, u16 font, int size, const char* format, ...)
{
    char text[1024];
    char converted[1024];
    wchar_t localized[2048];
    va_list args;
    va_start(args, format);
    int length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (unsigned(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    g_Localize_14D40B388->methods->Convert(g_Localize_14D40B388, text, localized, 2048);
    if (!font)
    {
        const char* name = g_Flags_141F0C338 & 0x1000 ? "FCVAR_NEVER_AS_STRING" :
            (g_Font_141F0C348->value ? g_Font_141F0C348->value : "");
        font = g_GetFont_14D410AB8(name, name);
    }
    ConvertText_14053CB70(converted, localized, sizeof(converted));
    float width, height;
    g_Measure_14D410AA0(converted, font, float(size), 0, &width, &height);
    return int(width);
}
} // namespace src_u4

// --- Merged from ps1_texture_large.cpp ---
namespace src_u5 {
// Source Engine vphysics: CVTFTexture::vfunc_2 (InitTexture) and CVTFTexture::vfunc_14 (ImageFileInfo) implementations.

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
    int resources, resourceBytes;
};
struct Resource
{
    unsigned type;
    int offset;
};
extern "C" Resource* GetResource_1405A28A0(Texture*, unsigned);
extern "C" int MemoryRequired_1401BFCD0(int, int, int, int, int, void*);
extern "C" int NumMips_1401BFE10(int, int, int);
extern "C" void Allocate_1405A12E0(byte**, int*, int);
extern "C" void Add_1405A2930(Texture*, unsigned);
extern "C" void Remove_1405A2B30(Texture*, unsigned);

static FORCEINLINE bool IsPowerOfTwo(int n)
{
    return !(n & (n - 1));
}
}

// @decomp va=0x1405a1370 symbol=InitTexture_1405A1370 status=cleaned name=CVTFTexture::vfunc_2 subsys=physics
extern "C" DECOMP_NOINLINE bool InitTexture_1405A1370(Texture* texture, int width, int height, int depth,
    int format, u32 flags, int frames, int mipCount)
{
    if (!depth)
        depth = 1;
    if (flags & 0x4000)
    {
        if (width != height)
            return false;
        if (depth != 1)
            return false;
    }
    if (format >= 13 && format <= 15)
    {
        if ((width > 2 && (width & 3)) || (height > 2 && (height & 3)) || (depth > 2 && (depth & 3)))
            return false;
    }
    texture->flags = flags;
    texture->width = width;
    texture->height = height;
    texture->depth = depth;
    texture->format = format != -2 ? format : 0;
    if ((flags & 0x900) == 0x900)
        mipCount = 1;
    texture->mips = mipCount == -1 ? NumMips_1401BFE10(width, height, depth) : mipCount;
    if (!IsPowerOfTwo(width) || !IsPowerOfTwo(height) || !IsPowerOfTwo(!depth))
        texture->mips = 1;
    texture->frames = frames;
    texture->resources = texture->resourceBytes = 0;
    texture->faces = flags & 0x4000 ? 6 : 1;
    int size = texture->methods->ImageSize(texture);
    Allocate_1405A12E0(&texture->image, &texture->allocated, size);
    if (size)
        Add_1405A2930(texture, 0x30);
    else
        Remove_1405A2B30(texture, 0x30);
    return true;
}

// @decomp va=0x1405a17d0 symbol=ImageFileInfo_1405A17D0 status=cleaned name=CVTFTexture::vfunc_14 subsys=physics
extern "C" DECOMP_NOINLINE void ImageFileInfo_1405A17D0(Texture* texture, int frame, int face, int mip,
    int* offsetOut, int* sizeOut)
{
    int offset = GetResource_1405A28A0(texture, 0x30)->offset;
    int width, height, depth;
    for (int i = texture->mips - 1; i > mip; --i)
    {
        texture->methods->ComputeMipLevelDimensions(texture, i, &width, &height, &depth);
        int bytes = MemoryRequired_1401BFCD0(width, height, depth, 1, texture->format, nullptr);
        offset += bytes * texture->faces * texture->frames;
    }
    texture->methods->ComputeMipLevelDimensions(texture, mip, &width, &height, &depth);
    int size = MemoryRequired_1401BFCD0(width, height, depth, 1, texture->format, nullptr);
    int faces = texture->faces;
    if (texture->methods->IsCubeMap(texture) && texture->major == 7 && texture->minor < 1)
    {
        faces = 6;
        if (face == 6)
            face = 5;
    }
    *offsetOut = offset + (frame * faces + face) * size;
    *sizeOut = size;
}
} // namespace src_u5

// --- Merged from ps1_triangle_pair_large.cpp ---
namespace src_u6 {
// Source Engine vphysics: CreatePair implementation.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slot0;
        void* (*Alloc)(Allocator*, size_t);
        void* slot2;
        void* (*Realloc)(Allocator*, void*, size_t);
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

struct Triangle;
struct Vertex
{
    byte reserved[24];
    void* data;
};
struct Edge
{
    Vertex* vertex;
    Triangle* owner;
    Edge *next, *prev;
    byte reserved[24];
    void* data;
    void* tail;

    FORCEINLINE void Init(Edge* forward, Edge* backward, Vertex* point, Triangle* face)
    {
        next = forward;
        prev = backward;
        vertex = point;
        owner = face;
    }
};
extern "C" void* g_TriangleMethods_14139B348[];

struct Triangle
{
    void** methods;
    void* reserved;
    void *next, *prev;
    Triangle* opposite;
    void* link;
    byte flags, state;
    void* data;
    Edge edges[3];
    byte tail[40];

    Triangle()
    {
        methods = g_TriangleMethods_14139B348;
        opposite = nullptr;
        link = next = prev = nullptr;
        flags = state = 0;
        data = nullptr;
        memset(edges, 0, sizeof(edges));
    }

    FORCEINLINE void Bind()
    {
        Edge* edge = edges;
        for (int i = 0; i < 3; ++i)
        {
            edge->data = edge->vertex->data;
            edge = edge->next;
        }
    }
};

static FORCEINLINE Triangle* Create()
{
    auto mem = Memory();
    void* storage = mem->methods->Alloc(mem, sizeof(Triangle));
    return storage ? new (storage) Triangle : nullptr;
}

extern "C" void Link_140550630(Triangle*);
extern "C" void Update_14054E940(Triangle*);
}

// @decomp va=0x140550750 symbol=CreatePair_140550750 status=cleaned name=CreatePair subsys=physics
extern "C" DECOMP_NOINLINE Triangle* CreatePair_140550750(Vertex* a, Vertex* b, Vertex* c)
{
    Triangle* front = Create();
    Triangle* back = Create();
    auto f0 = &front->edges[0];
    auto f1 = &front->edges[1];
    auto f2 = &front->edges[2];
    auto r0 = &back->edges[0];
    auto r1 = &back->edges[1];
    auto r2 = &back->edges[2];
    f0->Init(f1, f2, a, front);
    f1->Init(f2, f0, b, front);
    f2->Init(f0, f1, c, front);
    back->edges[0].next = r2;
    back->edges[0].prev = r1;
    r0->vertex = b;
    back->edges[0].owner = back;
    r1->Init(r0, r2, c, back);
    r2->Init(r1, r0, a, back);
    front->opposite = back;
    back->opposite = front;
    Link_140550630(front);
    Link_140550630(back);
    Update_14054E940(front);
    Update_14054E940(back);
    front->Bind();
    back->Bind();
    return front;
}
} // namespace src_u6

// --- Merged from ps1_vcollide_unload_large.cpp ---
namespace src_u7 {
// Source Engine vphysics: CPhysicsCollision::vfunc_14 (VCollideUnload) implementation.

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


struct Solid
{
    virtual void Release(int) = 0;
};
struct VCollide
{
    u16 count : 15;
    u16 packed : 1;
    u16 descriptionSize;
    Solid** solids;
    char* description;
    void* userData;
};
static FORCEINLINE void Free(void* p)
{
    auto mem = Memory();
    mem->methods->Free(mem, p);
}
}

// @decomp va=0x14058d0e0 symbol=VCollideUnload_14058D0E0 status=cleaned name=CPhysicsCollision::vfunc_14 subsys=physics
extern "C" DECOMP_NOINLINE void VCollideUnload_14058D0E0(void*, VCollide* data)
{
    if (data->userData)
    {
        auto mem = Memory();
        mem->methods->Free(mem, data->userData);
    }
    data->userData = nullptr;
    if (data->solids)
    {
        for (int i = 0; i < data->count; ++i)
            if (data->solids[i])
                data->solids[i]->Release(1);
        Free(data->solids);
    }
    Free(data->description);
    memset(data, 0, sizeof(*data));
}
} // namespace src_u7
