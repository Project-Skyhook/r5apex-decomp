#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/stricmp.h"

namespace
{
struct Header
{
    byte pad00[0xf4];
    int count;
    int offset;
    byte padFC[0x5c];
    int groups;
    byte pad15C[0x4];
    u16 handle;
};
struct Studio
{
    byte pad00[0x8];
    Header* header;
    void* model;
};
struct Service
{
    struct Methods
    {
        void* pad00[38];
        void* (*Resolve)(Service*, Header*, u16);
    }* methods;
};
struct Group { int name; byte reserved[56]; };
extern "C" Service* g_Service_14D40B328;
extern "C" void* Load_14033DA20(Studio*, void*);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

// @decomp va=0x1401d7070 symbol=Studio_FindSequenceGroup status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE int Studio_FindSequenceGroup(Studio* studio, const char* name)
{
    Header* header = studio->header;
    if (header->groups && !studio->model)
    {
        void* data;
        if (!IndexOps::ThroughCarry(header->groups))
            data = nullptr;
        else
        {
            auto* service = g_Service_14D40B328;
            data = service->methods->Resolve(service, header, header->handle);
        }
        if (!Load_14033DA20(studio, data))
            goto notFound;
    }
    header = studio->header;
    {
        int count = header->count;
        if (IndexOps::ThroughCarry(count) <= 0)
            goto notFound;
        auto* entries = reinterpret_cast<Group*>(reinterpret_cast<byte*>(header) + header->offset);
        int i = 0;
        s64 pos = 0;
        s64 limit = _mm_cvtsi128_si64(_mm_cvtsi64_si128(s64(count)));
        do
        {
            auto* entry = &entries[pos];
            if (!Compare_140466D30(name, reinterpret_cast<const char*>(entry) + entry->name))
                return i;
            ++i;
        } while (++pos < limit);
    }
notFound:
    return -1;
}
