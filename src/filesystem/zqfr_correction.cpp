// Material system: allocates and loads a color-correction lookup texture.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <new>

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

static FORCEINLINE void FileBase(const char* path, char* out, ptrdiff_t capacity)
{
    if (*path)
    {
        ptrdiff_t length = strlen(path);
        ptrdiff_t last = length - 1;
        while (last && path[last] != '.' && (path[last] != '\\' && path[last] != '/'))
            --last;
        if (path[last] != '.')
            last = length - 1;
        else
            --last;

        ptrdiff_t first = length - 1;
        while (first >= 0 && (path[first] != '\\' && path[first] != '/'))
            --first;
        if (first < 0 || (path[first] != '\\' && path[first] != '/'))
            first = 0;
        else
            ++first;
        ptrdiff_t size = _mm_cvtsi128_si64(_mm_cvtsi64_si128(last - first)) + 2;

        CopyText(out, path + first, size < capacity ? size : capacity);
    }
    else
        *out = 0;
}

namespace
{
struct FileSystem { void** methods; };
struct Texture { void** methods; };
struct Allocator { void** methods; };
struct ColorCorrection
{
    int handle;
    Texture* texture;
};
struct Generator
{
    Generator(int id);
    void* methods;
    int handle;
};
extern "C" FileSystem* g_FileSystem_14D40B390;
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" Texture* CreateTexture_1403D5620(const char*, int, int, int, int, int, int);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" byte g_GeneratorTable_141357FB8[];

FORCEINLINE Generator::Generator(int id) : methods(g_GeneratorTable_141357FB8), handle(id) {}
struct Allocation {};
}
FORCEINLINE void* operator new(size_t size, Allocation) noexcept
{
    auto alloc = g_Allocator_14D40B538;
    if (!alloc)
        g_Allocator_14D40B538 = alloc = CreateGlobalMemAlloc();
    return reinterpret_cast<Generator* (*)(Allocator*, size_t)>(alloc->methods[1])(alloc, size);
}

// @decomp va=0x1403a7f30 symbol=CreateColorCorrectionTexture_1403A7F30 status=cleaned name=CreateColorCorrectionTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CreateColorCorrectionTexture_1403A7F30(ColorCorrection* self)
{
    char path[260];
    char name[128];
    char base[260];
    int handle = self->handle;
    auto fs = g_FileSystem_14D40B390;
    reinterpret_cast<void (*)(FileSystem*, int*, char*, int)>(fs->methods[42])(fs, &handle, path, sizeof(path));
    FileBase(path, base, sizeof(base));
    Format_14047CBE0(name, sizeof(name), "ColorCorrection (%s)", base);
    self->texture = CreateTexture_1403D5620(name, 10, 32, 32, 32, 0, 0x20e030c);
    auto generator = new (Allocation{}) Generator(self->handle);
    auto texture = self->texture;
    reinterpret_cast<void (*)(Texture*, Generator*, bool)>(texture->methods[16])(texture, generator, true);
    texture = self->texture;
    reinterpret_cast<void (*)(Texture*, int, int, int)>(texture->methods[17])(texture, 0, 0, 0);
}
