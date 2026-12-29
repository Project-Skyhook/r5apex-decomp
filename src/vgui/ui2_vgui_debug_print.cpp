// Source Engine vgui: CVGui::DPrintf implementation.
#include <stdarg.h>
#include "tier0/platform.h"

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);

// @decomp va=0x140529990 symbol=VGuiDebugPrint_140529990 status=cleaned name=CVGui::DPrintf subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiDebugPrint_140529990(void*, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[2048];
    const char* message = format;
    va_list arguments = args;
    const u64 options = *PrintfOptions_1401B5A00() | 1;
    Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, arguments);
    va_end(args);
}
