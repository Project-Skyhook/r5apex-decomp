// Source Engine rtech: CMaterialSystem::vfunc_84 (MaterialSystem_RemoveCallback) implementation.
#include "tier0/platform.h"

namespace
{
using Callback = void (*)(void*);
struct CallbackEntry
{
    Callback callback;
    void* context;
};

struct MaterialSystem
{
    byte reserved[0x960];
    CallbackEntry* callbacks;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1403bdf70 symbol=MaterialSystem_RemoveCallback_1403BDF70 status=cleaned name=CMaterialSystem::vfunc_84 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool MaterialSystem_RemoveCallback_1403BDF70(MaterialSystem* system, Callback callback, void* context)
{
    int count = system->count;
    int index = 0;
    if (count <= 0)
        return false;
    ptrdiff_t count64 = count;
    ptrdiff_t visited = 0;
    const CallbackEntry* current = system->callbacks;
    do
    {
        if (current->callback == callback && current->context == context)
            goto found;
        ++index;
        ++visited;
        ++current;
    } while (visited < count64);
    return false;

found:
    if (index == -1)
        return false;
    ptrdiff_t remaining = count - index - 1;
    if (remaining > 0)
    {
        MoveMemory_14119E100(system->callbacks + index, system->callbacks + (index + 1),
                            remaining * sizeof(CallbackEntry));
        count = system->count;
    }
    system->count = count - 1;
    return true;
}
