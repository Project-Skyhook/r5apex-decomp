#include "tier0/platform.h"
#include <stdarg.h>

// Connection diagnostics are disabled in this build.
// @decomp va=0x140f1d570 size=14 symbol=CAI_Network__DebugConnectMsg status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAI_Network__DebugConnectMsg(int from, int to, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    va_end(args);
}
