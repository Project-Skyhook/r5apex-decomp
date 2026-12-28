#include "tier0/platform.h"

extern "C" __declspec(noreturn) void Util_ThrowLengthError(const char* message);

// @decomp va=0x1401e1700 symbol=ThrowStringTooLong status=cleaned name=sub_1401e1700 subsys=engine_core
extern "C" DECOMP_NOINLINE void ThrowStringTooLong()
{
    Util_ThrowLengthError("string too long");
}
