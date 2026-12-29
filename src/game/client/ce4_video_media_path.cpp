#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: BuildVideoMediaPath.
// ---------------------------------------------------------------------------

extern "C" char* CopyPath_1411BD6D0(char*, const char*, size_t);
extern "C" char* AppendPath_1411C1A80(char*, const char*, size_t);
extern "C" void* CopyPathBytes_14119E100(void*, const void*, size_t);

namespace
{
constexpr ptrdiff_t PathCapacity = 260;

static __forceinline void CopyPath(char* output, const char* source)
{
    if (output != source)
    {
        CopyPath_1411BD6D0(output, source, PathCapacity);
        output[PathCapacity - 1] = '\0';
    }
}

static __forceinline void AppendPath(char* output, const char* source, size_t length = 0)
{
    const size_t prefix = strlen(output);
    if (!length)
        length = strlen(source);
    if (prefix + length >= PathCapacity)
        length = PathCapacity - _mm_cvtsi128_si64(_mm_cvtsi64_si128(prefix)) - 1;
    if (length)
        AppendPath_1411C1A80(output, source, length)[PathCapacity - 1] = '\0';
}
}

// @decomp va=0x140752100 symbol=BuildVideoMediaPath_140752100 status=cleaned name=BuildVideoMediaPath subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildVideoMediaPath_140752100(const char* path, char* output)
{
    CopyPath_1411BD6D0(output, "media/", PathCapacity);
    output[PathCapacity - 1] = '\0';

    char stem[PathCapacity];
    ptrdiff_t length = strlen(path) - 1;
    while (length > 0 && path[length] != '.' && path[length] != '/' && path[length] != '\\')
        --length;
    if (length > 0 && path[length] != '\\' && path[length] != '/' && length < PathCapacity)
    {
        const ptrdiff_t count = length < PathCapacity - 1 ? length : PathCapacity - 1;
        if (stem != path)
            CopyPathBytes_14119E100(stem, path, count);
        stem[count] = '\0';
    }
    else
    {
        CopyPath(stem, path);
    }

    AppendPath(output, stem);
    AppendPath(output, ".bik", 4);
}
