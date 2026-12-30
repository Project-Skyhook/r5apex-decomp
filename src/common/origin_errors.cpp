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
