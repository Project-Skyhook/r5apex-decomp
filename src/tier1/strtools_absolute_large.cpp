// Source Engine tier1: V_MakeAbsolutePath implementation.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

extern "C" void AppendSlash_14047D470(char*, ptrdiff_t);
extern "C" bool V_RemoveDotSlashes_14047D2E0(char*, char);
extern "C" void Error_140464C60(const char*, ...);
extern "C" char* Cwd_1411BA754(char*, ptrdiff_t);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);

static FORCEINLINE bool IsAbsolute(const char* path)
{
    return (*path && path[1] == ':') || *path == '/' || *path == '\\';
}

static FORCEINLINE void AppendPath(char* out, ptrdiff_t size, const char* path)
{
    AppendSlash_14047D470(out, size);
    size_t used = strlen(out);
    size_t count = strlen(path);
    if (used + _mm_cvtsi128_si64(_mm_cvtsi64_si128(count)) >= size_t(size))
        count = size - used - 1;
    if (count)
        Append_1411C1A80(out, path, count)[size - 1] = 0;
}

// @decomp va=0x14047d4d0 symbol=V_MakeAbsolutePath_14047D4D0 status=cleaned name=V_MakeAbsolutePath subsys=engine_core
extern "C" DECOMP_NOINLINE void V_MakeAbsolutePath_14047D4D0(char* out, ptrdiff_t size,
    const char* path, const char* base)
{
    if (IsAbsolute(path))
        CopyText(out, path, size);
    else
    {
        if (base && IsAbsolute(base))
            CopyText(out, base, size);
        else
        {
            if (!Cwd_1411BA754(out, size))
                Error_140464C60("V_MakeAbsolutePath: _getcwd failed.");
            if (base)
                AppendPath(out, size, base);
        }
        AppendPath(out, size, path);
    }
    if (!V_RemoveDotSlashes_14047D2E0(out, '\\'))
        Error_140464C60("V_MakeAbsolutePath: tried to \"..\" past the root.");
    for (; *out; ++out)
        if (*out == '/' || *out == '\\')
            *out = '\\';
}
