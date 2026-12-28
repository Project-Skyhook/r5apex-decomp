#include "tier0/platform.h"
#include <cstdarg>

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" void* CRTStream_1411AC5A8(unsigned);
extern "C" int PrintfV_1411ABD60(u64, void*, const char*, void*, va_list);

// @decomp va=0x1401e0860 symbol=Engine_Printf_1401E0860 status=cleaned name=Engine_Printf_1401E0860 subsys=engine_core
extern "C" DECOMP_NOINLINE int Engine_Printf_1401E0860(const char* format, ...)
{
    const char* fmt = format;
    va_list args;
    va_start(args, format);
    void* stream = CRTStream_1411AC5A8(1);
    int result = PrintfV_1411ABD60(*PrintfOptions_1401B5A00(), stream, fmt, nullptr, args);
    va_end(args);
    return result;
}
