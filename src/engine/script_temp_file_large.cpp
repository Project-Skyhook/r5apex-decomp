// Source Engine: Generates a temporary filename path for CScriptLib (vfunc_3).
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();


FORCEINLINE void FreeData(void* data)
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    g_allocator_14D40B538->free(data);
}

extern "C" char* TempName_1411BB5BC(const char*, const char*);
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
}

// @decomp va=0x1401e1920 symbol=ScriptTempFileName_1401E1920 status=cleaned name=CScriptLib::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE char* ScriptTempFileName_1401E1920(void*, const char* dir, char* path, int length)
{
    char* name = TempName_1411BB5BC(dir, "mgd_");
    if (*name == '\\')
        ++name;
    if (name[strlen(name) - 1] == '.')
        name[strlen(name) - 1] = 0;
    Format_14047CBE0(path, length, "%s.tmp", name);
    FreeData(name);
    return path;
}
