#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
extern "C" char g_LevelPath_14B37B780[260];
extern "C" char g_LevelBase_16992CBA0[260];
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

struct MaterialSystem
{
    struct Methods
    {
        void* reserved[27];
        void (*UpdateConfig)(MaterialSystem*, bool);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B378;
}

// @decomp va=0x14024ae00 symbol=UpdateMaterialSystemConfig_14024AE00 status=cleaned name=UpdateMaterialSystemConfig subsys=engine_core
extern "C" DECOMP_NOINLINE void UpdateMaterialSystemConfig_14024AE00()
{
    const char* path = g_LevelPath_14B37B780;
    char* out = g_LevelBase_16992CBA0;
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
        first = (first >= 0 && (path[first] == '\\' || path[first] == '/')) ? first + 1 : 0;
        ptrdiff_t size = _mm_cvtsi128_si64(_mm_cvtsi64_si128(last - first)) + 2;
        ptrdiff_t cap = 260;
        ptrdiff_t count = size < cap ? size : cap;
        CopyText_1411BD6D0(out, path + first, count);
        if (count > 0)
            out[count - 1] = 0;
    }
    else
        *out = 0;
    g_Materials_14D40B378->methods->UpdateConfig(g_Materials_14D40B378, false);
}
