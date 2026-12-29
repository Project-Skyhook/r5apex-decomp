// CCvar global change callback and console display function removal helpers
#include "tier0/platform.h"

namespace
{
struct CallbackList
{
    void** entries;
    u8 reserved[16];
    int count;
};
struct Cvar
{
    void* methods;
    CallbackList changes;
    CallbackList displays;
};

extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

static FORCEINLINE int Find(const CallbackList& list, void* callback)
{
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == callback)
            return i;
    return -1;
}

static FORCEINLINE void Remove(CallbackList& list, void* callback)
{
    int index = Find(list, callback);
    if (index != -1)
    {
        s64 tail = list.count - index - 1;
        if (tail > 0)
            MoveBytes_14119E100(list.entries + index, list.entries + (index + 1), tail * sizeof(void*));
        --list.count;
    }
}
}

// @decomp va=0x140598600 symbol=CCvar_RemoveGlobalChangeCallback_140598600 status=cleaned name=CCvar::RemoveGlobalChangeCallback subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_RemoveGlobalChangeCallback_140598600(Cvar* self, void* callback)
{
    Remove(self->changes, callback);
}

// @decomp va=0x140598f50 symbol=CCvar_RemoveConsoleDisplayFunc_140598F50 status=cleaned name=CCvar::RemoveConsoleDisplayFunc subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_RemoveConsoleDisplayFunc_140598F50(Cvar* self, void* callback)
{
    Remove(self->displays, callback);
}
