#include <intrin.h>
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
extern "C" byte g_RequestPool_16721D240[];
extern "C" byte g_RequestLock_16721D260[];
extern "C" void (*Acquire_141296960)(void*);
extern "C" void (*Release_141296968)(void*);
extern "C" void FreeRequest_140436450(void*, int);
struct Stamp
{
    u8 state, flags;
    byte pad[14];
};
struct Model
{
    byte pad[4];
    u32 count;
    byte pad8[16];
    u64 offset;
    byte pad20[8];
    int file, request;
    byte pad30[8];
};
extern "C" Stamp Stamps_1660AD180[];
extern "C" byte __ImageBase[];
extern "C" void Report_1401EAF50(int, const char*, ...);
extern "C" void Update_1401EAF80(u16, int);
extern "C" void Finish_1401EB630(u16, int);
}

// @decomp va=0x1401eb7b0 symbol=CheckModelRequest_1401EB7B0 status=cleaned name=CheckModelRequest subsys=engine_core
extern "C" DECOMP_NOINLINE void CheckModelRequest_1401EB7B0(u16 handle)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(Stamps_1660AD180), &address);
    u64 offset = u64(handle) * sizeof(Stamp);
    Stamp& stamp = *reinterpret_cast<Stamp*>(address + offset);
    auto* models = reinterpret_cast<Model*>(__ImageBase + 0x2610d180);
    auto* requests = reinterpret_cast<Request*>(__ImageBase + 0x27219200);
    Model& model = models[_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle))];
    u8 status = 1;
    if (!(stamp.flags & 4))
    {
        Request* request = &requests[u8(model.request)];
        status = request->status;
        if (!status)
            return;
        const char* message;
        if (status == 2)
            message = request->error == 0x8716253 ? "Error: Short read." : FormatError_140437B60("Error 0x%08x", request->error);
        else if (status == 3)
            message = "Cancelled.";
        else
            message = "OK";

        ReleaseFile_140439400(request->file);
        Acquire_141296960(g_RequestLock_16721D260);
        FreeRequest_140436450(g_RequestPool_16721D240, int(request - requests));
        Release_141296968(g_RequestLock_16721D260);
        model.request = -1;
        ReleaseFile_140439400(model.file);
        model.file = -1;
        if (status == 2)
        {
            Report_1401EAF50(5, "FS_CheckAsyncRequest returned error for model '%s' offset %zd count %zd -- %s\n",
                handle ? "<NOINFO>" : "<INVALID>", model.offset, u64(model.count), message);
        }
    }
    if (!(stamp.flags & 2) && stamp.state != 3 && status == 1)
        Update_1401EAF80(handle, 4);
    else
        Finish_1401EB630(handle, 0);
}
