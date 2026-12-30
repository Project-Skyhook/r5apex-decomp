// @decomp-flags /GS
#include "common/origin_errors.h"
#include "tier0/platform.h"

namespace
{
struct ErrorInfo
{
    const char* name;
    const char* category;
    const char* description;
};
extern "C" const u32 g_ErrorCodes_141710BA0[107];
extern "C" const ErrorInfo g_ErrorInfo_141710190[107];
}

// @decomp va=0x1410e8620 symbol=Origin_FindErrorInfo_1410E8620 status=cleaned name=Origin_FindErrorInfo subsys=origin_sdk
extern "C" DECOMP_NOINLINE const ErrorInfo* Origin_FindErrorInfo_1410E8620(u32 code)
{
    for (int i = 0; i < sizeof(g_ErrorCodes_141710BA0) / sizeof(g_ErrorCodes_141710BA0[0]); ++i)
    {
        if (g_ErrorCodes_141710BA0[i] == code)
            return &g_ErrorInfo_141710190[i];
    }
    return nullptr;
}

// @decomp va=0x1410e8530 symbol=Origin_GetErrorString status=cleaned name=Origin_GetErrorString subsys=origin_sdk
extern "C" const char* Origin_GetErrorString(u32 code)
{
    const ErrorInfo* error = Origin_FindErrorInfo_1410E8620(code);
    return error ? error->description : "No additional error information available";
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" int Print_1401DBD00(char*, const char*, ...);
extern "C" void Origin_Debug_1410E8500(u32, const char*);
using OriginErrorCallback = void (*)(void*, u32, const char*, const char*, s32);
extern "C" OriginErrorCallback g_OriginErrorCallback_14289F958;
extern "C" void* g_OriginErrorContext_14289F960;

// @decomp va=0x1410e8560 symbol=OriginReport_1410E8560 status=cleaned name=OriginReport subsys=origin_sdk
extern "C" int OriginReport_1410E8560(int code, const char* error, const char* file, int line, const char* function)
{
    char message[2048];
    Print_1401DBD00(message, "%s(%d) %s Origin Error: 0x%08X; Last OS Error: 0x%08x; %s\n",
                    file, line, function, u32(code), GetLastError(), error);
    if (code)
    {
        if (g_OriginErrorCallback_14289F958)
            g_OriginErrorCallback_14289F958(g_OriginErrorContext_14289F960, code, error, file, line);
        Origin_Debug_1410E8500(code, message);
    }
    else
    {
        Origin_Debug_1410E8500(0x03000000, message);
    }
    return code;
}
