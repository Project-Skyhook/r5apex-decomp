// Source Engine: Releases queued network channel fragment buffers and resets state.
#include "tier0/platform.h"

extern "C" void* Move_14119E100(void*, const void*, size_t);

namespace
{
template<class T>
struct List
{
    T* data;
    ptrdiff_t capacity, grow;
    int count;

    FORCEINLINE void Remove(int i)
    {
        ptrdiff_t n = count - i - 1;
        if (n > 0)
            Move_14119E100(data + i, data + (i + 1), sizeof(T) * n);
        --count;
    }
};

struct Fragment
{
    void* data;
    byte pad[40];
};
struct Channel
{
    byte pad[0xF8];
    List<Fragment*> pending;
    byte pad118[0x30];
    int released;
};
}
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" void Delete_14117FCF0(void*, size_t);

// @decomp va=0x140260780 symbol=ReleaseFragment_140260780 status=cleaned name=ReleaseFragment subsys=engine_core
extern "C" DECOMP_NOINLINE void ReleaseFragment_140260780(Channel* channel)
{
    auto& pending = channel->pending;
    Fragment* first = pending.data[0];
    void* data = first->data;
    if (data)
        Memory()->Free(data);
    int index = -1;
    for (int i = 0; i < pending.count; ++i)
    {
        if (pending.data[i] == first)
        {
            index = i;
            break;
        }
    }
    if (index != -1)
        pending.Remove(index);
    Delete_14117FCF0(first, sizeof(Fragment));
    ++channel->released;
}
