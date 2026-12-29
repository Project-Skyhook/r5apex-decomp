// Source Engine engine: CScriptLib::CompareScriptFileTimes implementation.
#include "tier0/platform.h"

namespace
{
struct ScriptFileSystem
{
    void* base;
    struct Files
    {
        struct Methods
        {
            void* reserved[13];
            unsigned (*timestamp)(Files*, const char*, const char*);
        }* methods;
    } files;
};

extern "C" ScriptFileSystem* g_ScriptFileSystem_14D40B390;
}

// @decomp va=0x1401e18b0 symbol=CompareScriptFileTimes_1401E18B0 status=cleaned name=CScriptLib::CompareScriptFileTimes subsys=engine_core
extern "C" DECOMP_NOINLINE int CompareScriptFileTimes_1401E18B0(void*, const char* first, const char* second)
{
    auto* files = &g_ScriptFileSystem_14D40B390->files;
    unsigned left = files->methods->timestamp(files, first, nullptr);
    files = &g_ScriptFileSystem_14D40B390->files;
    unsigned right = files->methods->timestamp(files, second, nullptr);
    if (left == unsigned(-1))
        left = 0;
    if (right == unsigned(-1))
        right = 0;
    if (left < right)
        return -1;
    return left > right;
}
