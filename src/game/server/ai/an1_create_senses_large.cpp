// Server AI create senses.
#include <new>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" __declspec(dllimport) int InitializeCriticalSectionAndSpinCount(void*, unsigned);

struct EntityList
{
    void* data;
    size_t capacity, grow;
    int count;
    FORCEINLINE EntityList() : data(nullptr), capacity(0), grow(0), count(0) {}
};
struct Senses
{
    struct Methods
    {
        void* slots[2];
        void (*Init)(Senses*, void*);
    }* methods;
    void* owner;
    int flags, first, last;
    float next, start, end, scale;
    int index;
    byte reserved[0x400];
    int current, previous, mask, count;
    byte pad[24];
    EntityList nearby, highPriority, mediumPriority, lowPriority, misc;
    int active;
    bool scanning;
    int state;
    EntityList* lists[3];
    float times[4];
    int iterator;
    u64 lock[5];
};
extern "C" Senses::Methods Methods_14150E470;
static_assert(sizeof(Senses) == 0x560, "Senses layout");
static FORCEINLINE Senses* Construct(Senses* s)
{
    s->owner = nullptr;
    s->methods = &Methods_14150E470;
    s->first = s->last = -1;
    s->current = s->previous = -1;
    s->count = 0;
    new (&s->nearby) EntityList;
    new (&s->highPriority) EntityList;
    new (&s->mediumPriority) EntityList;
    new (&s->lowPriority) EntityList;
    new (&s->misc) EntityList;
    InitializeCriticalSectionAndSpinCount(s->lock, 4000);
    s->start = -1;
    s->end = -1;
    s->scale = 1;
    s->index = -1;
    s->times[0] = -1;
    s->times[1] = -1;
    s->times[2] = -1;
    s->times[3] = -1;
    s->active = -1;
    s->lists[0] = &s->highPriority;
    s->lists[1] = &s->mediumPriority;
    s->lists[2] = &s->lowPriority;
    s->iterator = 0;
    s->flags = 0;
    s->state = 0;
    s->scanning = false;
    s->next = -1;
    return s;
}
}

// @decomp va=0x140eb8c10 symbol=CreateSenses_140EB8C10 status=cleaned name=CreateSenses subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Senses* CreateSenses_140EB8C10(void* npc)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Senses* raw = static_cast<Senses*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, sizeof(Senses)));
    Clear_14119FFD0(raw, 0, sizeof(Senses));
    Senses* s = raw ? Construct(raw) : nullptr;
    s->methods->Init(s, npc);
    return s;
}
