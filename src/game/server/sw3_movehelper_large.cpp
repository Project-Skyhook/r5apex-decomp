// Server CMoveHelperServer helper: move helper console printf.
#include <stdio.h>
#include <stdarg.h>

namespace ServerMoveHelper
{
struct Interface
{
    void** methods;
};
extern Interface* g_Engine_14D4EC388;
}
using namespace ServerMoveHelper;

// @decomp va=0x140d6b9c0 symbol=MoveHelperConsolePrintf status=cleaned name=CMoveHelperServer::vfunc_6 subsys=server_and_world
extern "C" void MoveHelperConsolePrintf(void*, int index, const char* format, ...)
{
    char text[8192];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (static_cast<unsigned>(count) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    using Print = void (*)(Interface*, int, const char*);
    reinterpret_cast<Print>(g_Engine_14D4EC388->methods[0x100 / 8])(g_Engine_14D4EC388, index, text);
}
