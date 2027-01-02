#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry
{
    s32 key;
    float pad;
    float val;
    s32 extra;
    s32 flag;
};
struct State
{
    Entry entries[10];
    s64 count;
    s64 first;
    s32 flags;
    s32 last;
    FORCEINLINE s64 Find(const Entry& entry) const
    {
        for (s64 i = 0; i < count; ++i)
            if (entries[i].key == entry.key)
                return i;
        return -1;
    }
};
}

// @decomp va=0x140e21a70 symbol=Sub_140E21A70 status=cleaned name=sub_140e21a70 subsys=server_and_world
extern "C" DECOMP_NOINLINE Entry* Sub_140E21A70(State* self, s32 key, float val)
{
    Entry entry;
    entry.key = key;
    s64 idx = self->Find(entry);
    if (idx == -1)
    {
        if (self->count >= 10)
            return nullptr;
        if (!self->count)
        {
            self->count = 0;
            self->first = 0;
            self->flags = 0;
            self->last = -1;
        }
        _ReadWriteBarrier();
        entry.pad = 0;
        entry.val = val;
        entry.extra = 0;
        entry.flag = 0;
        idx = self->count++;
        self->entries[idx] = entry;
    }
    return &self->entries[idx];
}
