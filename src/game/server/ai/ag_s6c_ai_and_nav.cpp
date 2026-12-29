// Source Engine: AI child pair lookup helper.
#include "tier0/platform.h"

struct AIChildEntry
{
    s16 a;
    s16 b;
};

struct AIChildList
{
    s32 matchVal;         // +0x00
    u8 pad04[0x5c];
    AIChildEntry** items; // +0x60
    u8 pad68[0x10];
    s32 count;            // +0x78
};

// @decomp va=0x140f29800 symbol=AI_FindChildPair status=cleaned name=sub_140f29800 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE AIChildEntry* AI_FindChildPair(const AIChildList* self, s32 target)
{
    for (s32 i = 0; i < self->count; ++i)
    {
        AIChildEntry* e = self->items[i];
        s16 v = (self->matchVal == e->a) ? e->b : e->a;
        if (v == target)
            return e;
    }
    return nullptr;
}
