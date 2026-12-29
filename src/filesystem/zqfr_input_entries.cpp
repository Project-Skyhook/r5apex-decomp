// Input system: implements ReleaseInputEntries, UpdateLookupWeight.
#include "tier0/platform.h"

extern "C" void FreeInputEntry_14117FCF0(void*, u64);
extern "C" void*** g_InputService_14D40B348;
extern "C" bool g_InputRegistered_14D40BB0A;
extern "C" int g_InputToken_14171C19C;
struct InputEntries
{
    void* vtable;
    void** entries;
    byte pad[16];
    int count;
};
extern "C" int g_LookupIds_14C199FC8[];
extern "C" float g_LookupValues_14C19A048[][11];

// @decomp va=0x14039e490 symbol=ReleaseInputEntries status=cleaned name=ReleaseInputEntries subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseInputEntries(InputEntries* self)
{
    while (self->count)
    {
        void* entry = self->entries[self->count - 1];
        --self->count;
        FreeInputEntry_14117FCF0(entry, 16);
    }
    if (g_InputService_14D40B348 && g_InputRegistered_14D40BB0A)
    {
        reinterpret_cast<void(*)(void*, int)>((*g_InputService_14D40B348)[11])(g_InputService_14D40B348, g_InputToken_14171C19C);
        g_InputToken_14171C19C = -1;
        g_InputRegistered_14D40BB0A = false;
    }
}

// @decomp va=0x1403aaad0 symbol=UpdateLookupWeight status=cleaned name=UpdateLookupWeight subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UpdateLookupWeight(int id, float weight)
{
    for (u64 i = 0; i != 32; ++i)
    {
        if (g_LookupIds_14C199FC8[i] == id)
        {
            float* lookup = g_LookupValues_14C19A048[i];
            if (lookup)
                lookup[8] = weight;
            return;
        }
    }
}
