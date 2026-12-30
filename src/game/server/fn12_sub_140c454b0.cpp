#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

struct IScriptCheck
{
    void** vtable;
};

struct IScriptWait
{
    void** vtable;
};

struct ScriptPathBuf
{
    void* vtable;
    u8 flag;
    char buf[263];
    u64 extra;
};

extern "C" void sub_140464C60(const char* fmt, ...);
extern "C" const char* sub_14047BDA0(void* pool, const char* name);
extern "C" void sub_1408EB320(void* buf, const char* fmt, const char* name);
extern "C" u8 sub_141055630(void* vm, const char* path, const char* name, int compile);

extern "C" u8 g_Global_14132A0A8[];
extern "C" IScriptWait* g_Global_14D4EC358;
extern "C" IScriptCheck* g_Global_14D4EC388;
extern "C" int g_Global_14D4EA6D0[];
extern "C" u8 g_Global_1657893A8[];
extern "C" const char* g_Global_169514F30[][1024];

static inline const char* LookupScriptString(const char* name)
{
    if (!name || !name[0])
        return nullptr;
    const char* found = sub_14047BDA0(g_Global_1657893A8, name);
    if (!found || !found[0])
        return nullptr;
    return found;
}

static inline void EnsureMainThread()
{
    typedef bool (*CheckFn)(IScriptCheck*);
    typedef void (*WaitFn)(IScriptWait*, int, int);
    if (!((CheckFn)g_Global_14D4EC388->vtable[3])(g_Global_14D4EC388))
    {
        ((WaitFn)g_Global_14D4EC358->vtable[11])(g_Global_14D4EC358, -1, 0);
    }
}

// @decomp va=0x140c454b0 symbol=CSquirrelVM_PrecompileServerScripts status=cleaned name=CSquirrelVM::PrecompileServerScripts subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CSquirrelVM_PrecompileServerScripts(void* vm, int type, const char** files, int count)
{
    int& numLoaded = g_Global_14D4EA6D0[type];
    ScriptPathBuf path1;
    ScriptPathBuf path2;
    if (numLoaded + count > 1024)
    {
        sub_140464C60("Too many precompiled scripts; increase MAX_PRECOMPILED_SCRIPTS");
    }

    for (int i = 0; i < count; ++i)
    {
        EnsureMainThread();
        path1.vtable = g_Global_14132A0A8;
        path1.flag = 1;
        path1.buf[0] = 0;
        path1.extra = 0;
        sub_1408EB320(&path1, "scripts/vscripts/%s", files[i]);
        if (!sub_141055630(vm, path1.buf, files[i], 0))
        {
            g_Global_169514F30[type][numLoaded] = LookupScriptString(files[i]);
            ++numLoaded;
            return false;
        }
    }

    for (int i = 0; i < count; ++i)
    {
        EnsureMainThread();
        path2.vtable = g_Global_14132A0A8;
        path2.flag = 1;
        path2.buf[0] = 0;
        path2.extra = 0;
        sub_1408EB320(&path2, "scripts/vscripts/%s", files[i]);
        bool ok = (path2.buf[0] != 0) ? (sub_141055630(vm, path2.buf, files[i], 1) != 0) : false;
        g_Global_169514F30[type][numLoaded] = LookupScriptString(files[i]);
        ++numLoaded;
        if (!ok)
        {
            return false;
        }
    }

    return true;
}
