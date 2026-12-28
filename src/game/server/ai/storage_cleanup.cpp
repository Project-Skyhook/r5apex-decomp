// @decomp-flags /d2ssa-sdsu-trees- /d2ssa-pre-
#include "tier1/utl_buffer_purge.h"

namespace AICleanup
{
using namespace BufferCleanup;
struct Vector
{
    Buffer buffer;
    int count;
    FORCEINLINE void Clear()
    {
        count = 0;
        Purge(buffer);
        Purge(buffer);
    }
};
struct Storage
{
    byte base[24];
    Vector primary, secondary;
    byte extra[0x208];
};
extern void Delete_14117FCF0(void*, size_t);
extern Vector storage_165DAD7F0;

}
using namespace AICleanup;

// @decomp va=0x140f36030 symbol=AI_ReleaseStorage status=matched name=sub_140f36030 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ReleaseStorage()
{
    auto& list = storage_165DAD7F0;
    for (int i = 0; i < list.count; ++i)
    {
        auto item = static_cast<Storage**>(list.buffer.data)[i];
        if (item)
        {
            item->secondary.Clear();
            item->primary.Clear();
            Delete_14117FCF0(item, sizeof(Storage));
        }
    }
    list.count = 0;
    if (list.buffer.growSize >= 0)
    {
        if (list.buffer.data)
        {
            if (!g_pMemAlloc)
                g_pMemAlloc = CreateGlobalMemAlloc();
            g_pMemAlloc->Free(list.buffer.data);
            list.buffer.data = nullptr;
        }
        list.buffer.allocationCount = 0;
    }
}
