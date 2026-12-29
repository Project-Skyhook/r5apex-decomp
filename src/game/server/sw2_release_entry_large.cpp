// Server release entry.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc
{
    virtual void Reserved0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
static IMemAlloc* g_pMemAlloc;
}
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* MemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc;
}

struct Entry
{
    byte pad[0x308];
    void* first;
    void* second;
    byte gap[8];
    int index;
    byte tail[12];
};
extern Entry* g_Entries_14D4EBF50[];
extern "C" void Delete_14117FCF0(Entry*, size_t);

static FORCEINLINE void Release(void* ptr)
{
    MemAlloc()->Free(ptr);
}

// @decomp va=0x140cbe870 symbol=ReleaseEntry_140CBE870 status=cleaned name=ReleaseEntry subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReleaseEntry_140CBE870(Entry* self)
{
    Release(self->first);
    self->first = nullptr;
    Release(self->second);
    self->second = nullptr;
    int index = self->index;
    Delete_14117FCF0(self, sizeof(*self));
    g_Entries_14D4EBF50[index] = nullptr;
}
