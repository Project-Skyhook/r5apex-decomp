// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
using Callback = void (*)();
struct Cache
{
    byte pad00[0x68];
    byte flags;
};
struct Host
{
    struct Methods
    {
        void* pad00[77];
        void (*SetAlloc)(Host*, Callback);
        void* pad270[1];
        void (*SetFree)(Host*, Callback);
    }* methods;
};
struct Service
{
    struct Methods
    {
        void* pad00[21];
        void (*Register)(Service*, u64*);
    }* methods;
};
extern "C" void* g_Allocator_14D40B300;
extern "C" byte g_Default_141F0EC60[];
extern "C" int g_References_14D40B2D4;
extern "C" void* g_Table_14B3776F0;
extern "C" byte g_Storage_1641FEB20[];
extern "C" u64 g_Registration_14C1DF2F0;
extern "C" Host* g_Host_14D40B320;
extern "C" Service* g_Service_14D40B378;
extern "C" void Alloc_1401E3CD0();
extern "C" void Free_1401E3CE0();
extern "C" void Initialize_1401E51C0();
}

// @decomp va=0x1401e5740 symbol=MDLCache_Initialize status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool MDLCache_Initialize(Cache* self)
{
    const byte flags = self->flags;
    Cache* cache = reinterpret_cast<Cache*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))));
    if (!(flags & 2))
    {
        void* alloc = g_Allocator_14D40B300;
        if (!alloc)
            alloc = g_Default_141F0EC60;
        ++g_References_14D40B2D4;
        g_Allocator_14D40B300 = alloc;
        g_Table_14B3776F0 = g_Storage_1641FEB20;
        cache->flags = flags | 2;
        if (g_Host_14D40B320)
        {
            g_Registration_14C1DF2F0 = 4;
            auto* service = g_Service_14D40B378;
            service->methods->Register(service, &g_Registration_14C1DF2F0);
            auto* host = g_Host_14D40B320;
            host->methods->SetAlloc(host, Alloc_1401E3CD0);
            host = g_Host_14D40B320;
            host->methods->SetFree(host, Free_1401E3CE0);
        }
        Initialize_1401E51C0();
    }
    return true;
}
