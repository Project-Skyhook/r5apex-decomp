// Source Engine materialsystem: FormatTextureReport implementation.
#include "tier0/platform.h"
#include <new>

namespace
{
struct TextureReport
{
    const char* name;
    u8 padding[0x10];
    u64 bytes;
};
struct Allocator
{
    void** methods;
};
struct ReportAllocatorTag {};

extern "C" u32 g_RenderTextureCount_167200560;
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" u32 BuildTextureReport_1404147F0(TextureReport*);
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
}

FORCEINLINE void* operator new[](size_t size, ReportAllocatorTag) noexcept
{
    Allocator* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    return reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, size);
}

// @decomp va=0x140410e10 symbol=FormatTextureReport_140410E10 status=cleaned name=FormatTextureReport subsys=rendering
extern "C" DECOMP_NOINLINE void FormatTextureReport_140410E10()
{
    TextureReport* rows = new (ReportAllocatorTag{}) TextureReport[g_RenderTextureCount_167200560];
    Clear_14119FFD0(rows, 0, sizeof(*rows) * static_cast<size_t>(g_RenderTextureCount_167200560));
    const u32 count = BuildTextureReport_1404147F0(rows);

    u64 totalBytes = 0;
    char text[1024];
    for (u32 i = 0; i < count; ++i)
    {
        const TextureReport& row = rows[i];
        Format_14047CBE0(text, sizeof(text), "   Name: %s, Size: %I64u\n", row.name, row.bytes);
        totalBytes += row.bytes;
    }

    Allocator* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, rows);
    Format_14047CBE0(text, sizeof(text), "----------------------\nTotal count and known sizes: %d, %I64u\n", count, totalBytes);
}

