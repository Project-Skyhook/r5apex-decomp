// Source Engine codecs/miles: Miles_DispatchScriptError implementation.
#include "tier0/platform.h"
#include <cstdarg>

struct SQCompiler;
extern "C" __declspec(noreturn) void SQCompiler_ErrorV(SQCompiler*, const char*, va_list);

// @decomp va=0x141068fa0 symbol=Miles_DispatchScriptError_141068FA0 status=cleaned name=Miles_DispatchScriptError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE __declspec(noreturn) void Miles_DispatchScriptError_141068FA0(SQCompiler* compiler, const char* format, va_list args)
{
    SQCompiler_ErrorV(compiler, format, args);
}
