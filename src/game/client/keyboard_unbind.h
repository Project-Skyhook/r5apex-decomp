#pragma once
#include "tier0/platform.h"

#define JOYSTICK_CODE_LOCAL
#include "../../engine/joystick_code.h"
#undef JOYSTICK_CODE_LOCAL

namespace
{
struct Input
{
    struct Methods
    {
        void* pad[0xC8 / 8];
        const char* (*ButtonName)(Input*, int);
        int (*ButtonCode)(Input*, const char*);
    }* methods;
};

struct Engine
{
    struct Methods
    {
        void* pad[0xB8 / 8];
        void (*ClientCmd)(Engine*, const char*);
    }* methods;
};

extern "C" Input* g_Input_14D40B380;
extern "C" Engine* g_Engine_14D415040;
extern "C" char* Engine_EscapeString256(char*, const char*);
extern "C" char* FormatTemp_1409A0210(const char*, ...);
}

struct Bindings;

#ifdef KEYBOARD_UNBIND_LOCAL
static
#else
extern "C"
#endif
DECOMP_NOINLINE void UnbindKey_1409A17E0(Bindings*, int code)
{
    const char* key = g_Input_14D40B380->methods->ButtonName(g_Input_14D40B380, code);
    if (!key || !*key)
        return;

    char buffer[256];
    const char* escaped = Engine_EscapeString256(buffer, key);
    auto methods = g_Engine_14D415040->methods;
    const s64 slot = ButtonCode_GetJoystickForCode(code) + 1;
    methods->ClientCmd(g_Engine_14D415040, FormatTemp_1409A0210("cmd%d unbind \"%s\"\n", static_cast<int>(slot), escaped));
    escaped = Engine_EscapeString256(buffer, key);
    methods = g_Engine_14D415040->methods;
    methods->ClientCmd(g_Engine_14D415040, FormatTemp_1409A0210("cmd%d unbind_held \"%s\"\n", static_cast<int>(slot), escaped));
}
