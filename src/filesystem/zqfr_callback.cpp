// Filesystem: removes a callback entry from the file table.
#include "tier0/platform.h"

namespace
{
struct CallbackList
{
    void** entries;
    u8 reserved[16];
    int count;
};
struct Table
{
    u8 reserved[0x120];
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


// @decomp va=0x1403a3f60 symbol=FileTable_RemoveCallback status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FileTable_RemoveCallback(Table* self, void* callback)
{
    Remove(self->displays, callback);
}
