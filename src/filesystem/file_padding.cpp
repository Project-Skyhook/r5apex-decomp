#include <intrin.h>
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
FORCEINLINE void* AllocateBuffer(size_t size)
{
    IMemAlloc* allocator = reinterpret_cast<IMemAlloc*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(MemAlloc_Get()))));
    using AllocateFn = void* (*)(IMemAlloc*, size_t);
    auto methods = *reinterpret_cast<AllocateFn**>(allocator);
    return methods[1](
        reinterpret_cast<IMemAlloc*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(allocator)))),
        static_cast<size_t>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size))));
}

struct FileSystem
{
    virtual s64 read(void*, s64, void*) = 0;
    virtual s64 write(const void*, s64, void*) = 0;
};

extern "C" FileSystem* g_fs_14B35CC68;
extern "C" void Error_140464C60(const char*);
}

// @decomp va=0x1401dbe30 symbol=PadFile_1401DBE30 status=cleaned name=PadFile subsys=engine_core
extern "C" DECOMP_NOINLINE size_t PadFile_1401DBE30(void* file, int alignment, size_t offset)
{
    file = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(file))));

    size_t aligned = (offset + alignment - 1) & ~(size_t(alignment) - 1);
    size_t padding = aligned - offset;
    if (padding)
    {
        byte local[4096];
        void* buffer = padding > sizeof(local) ? AllocateBuffer(padding) : local;
        memset(buffer, 0, padding);
        if (g_fs_14B35CC68->write(buffer, padding, file) != padding)
            Error_140464C60("File write failure");
        if (buffer != local)
            MemAlloc_Get()->FreeImpl(buffer);
        return aligned;
    }
    return offset;
}
