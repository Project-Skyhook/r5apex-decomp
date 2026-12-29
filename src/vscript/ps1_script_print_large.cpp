// Source Engine vscript: Script_PrintFunc implementation.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

namespace
{
struct State
{
    byte reserved[0x4430];
    int context;
};
struct VM
{
    byte info[0x60];
    State* shared;
};
struct Output
{
    char text[4096];
    bool active;
    bool reserved;
};
extern "C" Output g_Output_14D4F08F0[];
}

// @decomp va=0x141057fd0 symbol=Script_PrintFunc_141057FD0 status=cleaned name=Script_PrintFunc subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void Script_PrintFunc_141057FD0(VM* vm, const char* format, ...)
{
    char text[2048];
    va_list args;
    va_start(args, format);
    int length = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (unsigned(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;

    int context = vm->shared->context;
    if (g_Output_14D4F08F0[context].active)
    {
        char* output = g_Output_14D4F08F0[context].text;
        if (strlen(output) + strlen(text) <= 4095)
            strcat(output, text);
    }
}
