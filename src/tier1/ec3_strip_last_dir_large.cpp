// Source Engine tier1: V_StripLastDir implementation.
#include "tier0/platform.h"
#include <string.h>

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern "C" ptrdiff_t V_snprintf_14047CBE0(char*, size_t, const char*, ...);

// @decomp va=0x14047d180 symbol=V_StripLastDir status=cleaned name=V_StripLastDir subsys=engine_core
extern "C" DECOMP_NOINLINE bool V_StripLastDir(char* path, size_t capacity)
{
    if (!*path || !Compare_140466D30(path, "./") || !Compare_140466D30(path, ".\\"))
        return false;

    ptrdiff_t length = strlen(path);
    if (path[length - 1] == '\\' || path[length - 1] == '/')
        --length;
    bool drive = false;
    while (length > 0)
    {
        const char c = path[length - 1];
        if (c == '\\' || c == '/')
        {
            path[length] = 0;
            for (char* p = path; *p; ++p)
                if (*p == '/' || *p == '\\')
                    *p = '\\';
            return true;
        }
        if (c == ':')
            drive = true;
        --length;
    }
    if (drive)
    {
        *path = 0;
        return false;
    }
    if (length == 0)
        V_snprintf_14047CBE0(path, capacity, ".%c", '\\');
    return true;
}
