// Source Engine materialsystem: CreateRenderQueries implementation.
#include "tier0/platform.h"

namespace
{
struct QueryDevice
{
    void** methods;
};
extern "C" QueryDevice* g_Device_14D3F7F08;
}

union RenderQueryStorage
{
    void** queries;
    u64 description;
};

// @decomp va=0x1403ddd10 symbol=CreateRenderQueries_1403DDD10 status=cleaned name=CreateRenderQueries subsys=rendering
extern "C" DECOMP_NOINLINE void CreateRenderQueries_1403DDD10(void*, RenderQueryStorage storage)
{
    auto* queries = storage.queries;
    for (int i = 0; i < 4; ++i)
    {
        storage.description = 1;
        void* query = nullptr;
        auto* device = g_Device_14D3F7F08;
        reinterpret_cast<void (*)(QueryDevice*, const u64*, void**)>(device->methods[0xc0 / 8])(device, &storage.description, &query);
        queries[i] = query;
    }
}



