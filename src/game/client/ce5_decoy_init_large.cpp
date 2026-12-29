// @decomp-ltcg

// ---------------------------------------------------------------------------
// Source Engine client entities: InitPlayerDecoy.
// ---------------------------------------------------------------------------

extern "C" __declspec(selectany) int _fltused = 0x9875;
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientDecoySpawn
{
struct Decoy
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x130c-0x30];
    float start;
    byte pad[0x10];
    void* entries;
    s64 capacity, growSize;
    int count, unused;
    float times[3];
    bool enabled;
    u32 effects[2];
};
struct DecoyVector
{
    Decoy** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" DecoyVector g_Decoys_164C7C8E0;
extern "C" byte g_Methods_1414536B8[], g_Render_141478F70[], g_Network_141455348[];
extern "C" byte g_Think_1414522B0[], g_Unknown_141455330[];
extern "C" void InitBase_1405EB5A0(Decoy*);
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(DecoyVector& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<Decoy**>(Memory()->Realloc(list.entries, list.capacity * sizeof(Decoy*)));
    else
    {
        size_t bytes = list.capacity * sizeof(Decoy*);
        list.entries = static_cast<Decoy**>(Memory()->Alloc(bytes));
    }
}

// @decomp va=0x140853a40 symbol=InitPlayerDecoy_140853A40 status=cleaned name=InitPlayerDecoy subsys=client_entities
extern "C" DECOMP_NOINLINE Decoy* InitPlayerDecoy_140853A40(Decoy* self)
{
    InitBase_1405EB5A0(self);
    self->methods = g_Methods_1414536B8;
    self->renderable = g_Render_141478F70;
    self->networkable = g_Network_141455348;
    self->thinkable = g_Think_1414522B0;
    self->unknown = g_Unknown_141455330;
    self->entries = nullptr;
    self->capacity = 0;
    self->growSize = 0;
    self->count = 0;
    self->effects[0] = self->effects[1] = 0xffffffff;
    DecoyVector& list = g_Decoys_164C7C8E0;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    self->start = -1.f;
    self->enabled = false;
    self->times[0] = -1000.f;
    self->times[1] = -1000.f;
    self->times[2] = -1000.f;
    return self;
}
}
