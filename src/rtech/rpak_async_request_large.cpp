// Filesystem async I/O request status check helper
#include "tier0/platform.h"

namespace
{
struct Request
{
    u8 pad[12];
    int file;
    u8 pad10[0x20];
    u32 bytes;
    u32 error;
    u8 pad38[6];
    volatile u8 status;
    u8 pad3f;
};
extern "C" const char* FormatError_140437B60(const char*, ...);
extern "C" void ReleaseFile_140439400(int);
extern "C" Request g_Requests_167219200[];
extern "C" byte g_RequestPool_16721D240[];
extern "C" byte g_RequestLock_16721D260[];
extern "C" void (*Acquire_141296960)(void*);
extern "C" void (*Release_141296968)(void*);
extern "C" void FreeRequest_140436450(void*, int);
}

// @decomp va=0x1404396f0 symbol=FS_CheckAsyncRequest_1404396F0 status=cleaned name=FS_CheckAsyncRequest subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u8 FS_CheckAsyncRequest_1404396F0(Request* request, u64* bytes, const char** message)
{
    u8 status = request->status;
    if (!status)
    {
        if (message)
            *message = "PENDING";
    }
    else
    {
        if (status == 2)
        {
            if (message)
            {
                *message = request->error == 0x8716253
                    ? "Error: Short read."
                    : FormatError_140437B60("Error 0x%08x", request->error);
            }
        }
        else if (status == 3)
        {
            if (message)
                *message = "Cancelled.";
        }
        else if (message)
            *message = "OK";

        if (bytes)
            *bytes = status == 1 ? request->bytes : 0;

        ReleaseFile_140439400(request->file);
        Acquire_141296960(g_RequestLock_16721D260);
        FreeRequest_140436450(g_RequestPool_16721D240, int(request - g_Requests_167219200));
        Release_141296968(g_RequestLock_16721D260);
    }
    return status;
}
