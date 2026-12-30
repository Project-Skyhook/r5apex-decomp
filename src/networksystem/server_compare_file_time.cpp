#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct FileSystem {
    void* primary;
    struct Base {
        struct Methods {
            void* slots[13];
            s32 (*GetFileTime)(Base*, const char*, const char*);
        }* methods;
    } base;
};
extern "C" FileSystem* g_FileSystem_14171A598;

static FORCEINLINE s32 FileTime(const char* path)
{
    auto* fs = &g_FileSystem_14171A598->base;
    return fs->methods->GetFileTime(fs, path, nullptr);
}

}

// @decomp va=0x140314c10 symbol=ServerCompareFileTime_140314C10 status=cleaned name=CVEngineServer::CompareFileTime subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall ServerCompareFileTime_140314C10(void*, const char* a, const char* b, s32* result)
{
    const int equal = 0;
    if (result)
        *result = equal;
    if (!a || !b)
        return _mm_cvtsi128_si32(_mm_cvtsi32_si128(equal));
    s32 first = FileTime(a);
    s32 second = FileTime(b);
    if (result)
        *result = (first < second) ? -1 : ((first > second) ? 1 : 0);
    return 1;
}
