#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Entry20 {
    u16 m_a;
    u8 m_pad2;
    u8 m_tag;
    u32 m_stamp;
    void* m_aux;
    void* m_p1;
    void* m_p2;
};
static_assert(sizeof(Entry20) == 0x20, "Entry20 size");

struct TrackerObj {
    Entry20* m_arr;     // 0x00
    u32 m_cur;          // 0x08
    u32 m_max;          // 0x0c
    u8 pad10[0x30];
    u32 m_stamp;        // 0x40
};

extern "C" s32 ReplaceFrameEntry_1402F67A0(TrackerObj*, void*, void*);
}

// @decomp va=0x1402f67f0 size=134 status=cleaned symbol=TrackFrameEntry_1402F67F0 subsys=network
extern "C" DECOMP_NOINLINE s32 TrackFrameEntry_1402F67F0(TrackerObj* self, void* first, void* second)
{
    const auto* index = &self->m_cur;
    Entry20* entry = self->m_arr + *static_cast<const volatile u32*>(index);
    void* oldFirst = entry->m_p1;
    if (oldFirst != first)
    {
        if (oldFirst || entry->m_tag != 0xff)
            goto advance;
        entry->m_tag = 0xff;
        entry->m_p1 = first;
    }
    {
        void* oldSecond = entry->m_p2;
        if (oldSecond != second)
        {
            if (oldSecond == nullptr)
                entry->m_p2 = second;
            else
                goto replace;
        }
    }
    return 1;

advance:
    entry->m_stamp = self->m_stamp;
    ++self->m_cur;
    if (self->m_cur == self->m_max)
        return 0;
    {
        Entry20* next = entry + 1;
        next->m_stamp = self->m_stamp;
        next->m_a = entry->m_a;
        memset(&next->m_aux, 0, sizeof(next->m_aux));
        next->m_p1 = first;
        next->m_p2 = second;
        next->m_pad2 = 0xff;
        next->m_tag = 0xff;
    }
    return 1;

replace:
    return ReplaceFrameEntry_1402F67A0(self, first, second);
}
