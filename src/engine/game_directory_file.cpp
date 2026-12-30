// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <string.h>

extern "C" void Error_140464C60(const char*, ...);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" char* Cat_1411C1A80(char*, const char*, size_t);
extern "C" int Access_1411CB88C(const char*, int);
extern "C" char g_GameSubDir_167EDD5A0[];

// @decomp va=0x140449ea0 symbol=File_ExistsInGameDir status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool File_ExistsInGameDir(const char* dir)
{
    char path[0x104];
    Copy_1411BD6D0(path, dir, 0x104);
    path[0x103] = '\0';
    ptrdiff_t len = strlen(path);
    if (len > 0)
    {
        char last = path[len - 1];
        if (last != '\\' && last != '/')
        {
            if (len + 1 >= 0x104)
                Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
            path[len] = '\\';
            path[len + 1] = '\0';
        }
    }
    size_t cur = strlen(path);
    size_t add = strlen(g_GameSubDir_167EDD5A0);
    size_t n = add + cur < sizeof(path) ? add : sizeof(path) - 1 - cur;
    if (n)
    {
        Cat_1411C1A80(path, g_GameSubDir_167EDD5A0, n)[0x103] = '\0';
    }
    char* p = path;
    char ch = *p;
    while (ch)
    {
        if (ch == '/' || ch == '\\')
            *p = '\\';
        ch = *++p;
    }
    return Access_1411CB88C(path, 0) == 0;
}
