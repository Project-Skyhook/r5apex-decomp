// Format a client movement diagnostic.
#include <stdio.h>
#include <stdarg.h>

namespace ClientMoveHelper
{
struct Interface
{
    void** methods;
};
extern Interface* g_Engine_14D415040;
}
using namespace ClientMoveHelper;

// @decomp va=0x14072b570 symbol=ClientMoveHelperConsolePrintf status=cleaned name=sub_14072b570 subsys=client_entities
extern "C" void ClientMoveHelperConsolePrintf(void*, int index, const char* format, ...)
{
    char text[8192];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (static_cast<unsigned>(count) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    using Print = void (*)(Interface*, int, const char*);
    reinterpret_cast<Print>(g_Engine_14D415040->methods[0x650 / 8])(g_Engine_14D415040, index, text);
}
