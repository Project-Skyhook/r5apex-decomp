// Source Engine particles: AddActiveObjects implementation.
#include "tier0/platform.h"

namespace
{
struct Object
{
    byte reserved[0x14];
    int index;
};

struct ActiveObjects
{
    byte reserved[0x3e818];
    int count;
    u16 freeIndex;
    u16 nextFree[1024];
    uintptr_t objects[1024];
    byte queue[1];
};

extern "C" ActiveObjects* g_ActiveObjects_14172BFB0;
extern "C" void QueueObjects_140F6B510(void*, Object* const*, int);
}

// @decomp va=0x140f6ae80 symbol=AddActiveObjects_140F6AE80 status=cleaned name=AddActiveObjects subsys=particles
extern "C" DECOMP_NOINLINE void AddActiveObjects_140F6AE80(void*, Object* const* objects, int count)
{
    ActiveObjects* active = g_ActiveObjects_14172BFB0;
    const int available = 1024 - active->count;
    if (count > available)
        count = available;
    const ptrdiff_t limit = count;
    if (count > 0)
    {
        ptrdiff_t i = 0;
        do
        {
            Object* object = objects[i++];
            unsigned index = active->freeIndex;
            unsigned next = active->nextFree[index];
            ++active->count;
            active->freeIndex = u16(next);
            active->nextFree[index] = 0xfffe;
            object->index = index;
            active->objects[index] = reinterpret_cast<uintptr_t>(object) | 1;
        }
        while (i < limit);
    }
    QueueObjects_140F6B510(active->queue, objects, count);
}
