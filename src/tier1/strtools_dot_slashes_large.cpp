// Source Engine tier1: V_RemoveDotSlashes implementation.
#include "tier0/platform.h"
#include <string.h>

// @decomp va=0x14047d2e0 symbol=V_RemoveDotSlashes_14047D2E0 status=cleaned name=V_RemoveDotSlashes subsys=engine_core
extern "C" DECOMP_NOINLINE bool V_RemoveDotSlashes_14047D2E0(char* path, char separator)
{
    char* dst = path;
    bool previous = false;
    for (char* src = path; *src; ++src)
    {
        bool current = (*src == '\\' || *src == '/');
        if (!current || !previous)
            *dst++ = *src;
        previous = current;
    }
    *dst = 0;

    dst = path;
    for (char* src = path; *src; )
    {
        if (*src == '.' && (src[1] == '\\' || src[1] == '/') && (src == path || src[-1] != '.'))
            src += 2;
        else
            *dst++ = *src++;
    }
    *dst = 0;
    ptrdiff_t length = strlen(path);
    if (length > 2 && path[length - 1] == '.' && (path[length - 2] == '\\' || path[length - 2] == '/'))
        path[length - 2] = 0;

    for (char* p = path; *p; )
    {
        if (p[0] == '.' && p[1] == '.' && (p == path || (p[-1] == '\\' || p[-1] == '/')) && (!p[2] || (p[2] == '\\' || p[2] == '/')))
        {
            char* rest = p + 2;
            char* parent = p - 2;
            for (;; --parent)
            {
                if (parent < path)
                    return false;
                if ((*parent == '\\' || *parent == '/'))
                    break;
            }
            memmove(parent, rest, strlen(rest) + 1);
            p = path;
        }
        else
            ++p;
    }
    for (char* p = path; *p; ++p)
        if (*p == '/' || *p == '\\')
            *p = separator;
    return true;
}
