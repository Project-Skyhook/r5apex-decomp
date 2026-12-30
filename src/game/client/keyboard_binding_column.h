#pragma once
#include "tier0/platform.h"

namespace
{
struct KeyValues;
struct Bindings;
extern "C" const char* g_Columns_14131AB00[2];
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int KeyValues_GetInt(KeyValues*, const char*, int);

struct ButtonInfo
{
    byte pad[5];
    byte alternate;
    byte reserved[34];
};
extern "C" ButtonInfo g_Buttons_160676F00[];
}

// Local linkage lets the optimizer omit the unused panel argument in callers.
#ifdef KEYBOARD_BINDING_LOCAL
static
#else
extern "C"
#endif
DECOMP_NOINLINE int BindingColumn_1409A09D0(Bindings*, KeyValues* item, int code)
{
    if (!item)
        return 1;
    if (code != 0 && code != -1)
    {
        int result;
        if (unsigned(code) <= 309)
            result = g_Buttons_160676F00[code].alternate != 0;
        else
            result = 1;
        return result;
    }
    const char* primary = GetString_140474AE0(item, g_Columns_14131AB00[0], "");
    const char* secondary = GetString_140474AE0(item, g_Columns_14131AB00[1], "");
    if (!*primary)
        return 0;
    if (!*secondary)
        return 1;
    return ~KeyValues_GetInt(item, "LastBoundColumn", 1) & 1;
}
