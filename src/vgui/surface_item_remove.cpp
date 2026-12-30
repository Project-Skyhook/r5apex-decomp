#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
template<class T>
struct SurfaceList
{
    T* entries;
    byte pad[16];
    int count;

    FORCEINLINE void Remove(int i)
    {
        const ptrdiff_t left = count - i - 1;
        if (left > 0)
            memmove(entries + i, entries + (i + 1), left * sizeof(T));
        --count;
    }
};

struct SurfaceEntry
{
    void* key;
    byte data[0x100];
};

struct Surface
{
    byte pad[0xd0];
    SurfaceList<void*> items;
    byte gap[0x101b0 - 0xf0];
    SurfaceList<SurfaceEntry> records;

    FORCEINLINE int Find(void* key) const
    {
        for (int i = 0; i < records.count; ++i)
            if (records.entries[i].key == key)
                return i;
        return -1;
    }
};
}

// @decomp va=0x1405463c0 symbol=Surface_RemoveItem_1405463C0 status=cleaned name=CMatSystemSurface::RemoveItem subsys=physics
extern "C" DECOMP_NOINLINE void Surface_RemoveItem_1405463C0(Surface* self, void* item)
{
    for (int index = self->items.count - 1; index >= 0; --index)
    {
        if (self->items.entries[index] == item)
        {
            self->items.Remove(index);
            break;
        }
    }
    int found = self->Find(item);
    if (found != -1)
    {
        _ReadBarrier();
        self->records.Remove(found);
    }
}
