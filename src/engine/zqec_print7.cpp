// Engine core: formats and prints a message to the active command client.
// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>

namespace
{
struct Client;
extern "C" Client* g_CommandClient_14B37D070;
extern "C" void PrintClientMessage_1403029E0(Client*, int, const char*, ...);
}

// @decomp va=0x14023b950 symbol=PrintCommandClient_14023B950 status=cleaned name=PrintCommandClient subsys=engine_core
extern "C" DECOMP_NOINLINE void PrintCommandClient_14023B950(const char* format, ...)
{
    char message[1024];
    va_list args;
    va_start(args, format);
    int written = _vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    char last = message[1023];
    if (unsigned(written) > 1023)
        last = 0;
    message[1023] = last;
    PrintClientMessage_1403029E0(g_CommandClient_14B37D070, 0, "%s", message);
}
