#include "tier0/platform.h"

namespace
{
struct Delta
{
    byte storage[0xc0000];
    void* data;
};
extern "C" void Release_140302540(void*);
extern "C" void (*g_PoolFree_14171C188)(void*, void*);
extern "C" byte g_Pool_14171C180[];
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x14030cda0 symbol=SnapshotDeltaArray_Destroy status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void* SnapshotDeltaArray_Destroy(Delta* entries)
{
    u64* header = reinterpret_cast<u64*>(entries) - 1;
    u64 count = *header;
    Delta* cursor = entries + count;
    while (count != 0)
    {
        --cursor;
        --count;
        void* data = cursor->data;
        if (data)
        {
            Release_140302540(data);
            g_PoolFree_14171C188(g_Pool_14171C180, data);
        }
        cursor->data = nullptr;
    }
    Delete_14117FCF0(header, *header * sizeof(Delta) + 8);
    return header;
}
