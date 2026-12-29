// Parses a list of string IDs and dispatches a worker thread to process them when online.
#include "tier0/platform.h"

namespace
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
}



struct Request
{
    u64 owner;
    u64* ids;
    size_t count;
};
extern "C" {
extern bool g_Ready_1634F1690;
extern int g_ErrorLevel_1634F16A8;
extern u64 g_Owner_1634F16B0;
extern bool g_Enabled_1634F1695;
extern int g_Mode_141809DDC;
extern byte g_Status_1634F30D8;
extern byte g_Status_1634F31D8;
extern int g_State_14180A128;
extern bool g_Active_1634F3FA4;
u64 ParseNumber_1411ADDDC(const char*, char**, int);
unsigned ProcessList_14032F840(Request*);
void* StartThread_140463010(unsigned (*)(Request*), Request*, size_t);
}
}

// @decomp va=0x14032f8d0 symbol=QueueIdList_14032F8D0 status=cleaned name=QueueIdList subsys=network
extern "C" DECOMP_NOINLINE bool QueueIdList_14032F8D0(const char* const* strings, int count)
{
    if (g_Ready_1634F1690 && !g_ErrorLevel_1634F16A8 && g_Owner_1634F16B0 && g_Enabled_1634F1695 &&
        (g_Mode_141809DDC != 1 || (g_Status_1634F30D8 && g_Status_1634F31D8)) &&
        g_State_14180A128 == 8 && (g_Mode_141809DDC == 1 || g_Mode_141809DDC == 2) && g_Active_1634F3FA4)
    {
        EnsureAllocator();
        Request* request = static_cast<Request*>(g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, sizeof(Request)));
        if (request)
        {
            request->owner = g_Owner_1634F16B0;
            request->count = count;
            EnsureAllocator();
            request->ids = static_cast<u64*>(g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, sizeof(u64) * count));
            if (request->ids)
            {
                for (int i = 0; i < count; ++i)
                    request->ids[i] = ParseNumber_1411ADDDC(strings[i], nullptr, 0);
                StartThread_140463010(ProcessList_14032F840, request, 0x40000);
            }
            else
            {
                EnsureAllocator();
                g_Allocator_14D40B538->methods->release(g_Allocator_14D40B538, request);
            }
        }
        return true;
    }
    return false;
}
