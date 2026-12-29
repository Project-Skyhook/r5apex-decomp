#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Fade
{
    int tick;
    float fadeIn;
    float hold;
    float fadeOut;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
    unsigned flags;
};

static_assert(sizeof(Fade) == 24, "Fade records occupy three words");

struct Allocator
{
    virtual void v0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct FadeStorage
{
    Fade* entries;
    long long capacity;
    long long growSize;

    __forceinline void EnsureCapacity(long long requested)
    {
        u64 diff;
        _subborrow_u64(0, requested, capacity, &diff);
        if (s64(diff) <= 0 || growSize < 0)
            return;

        long long newCapacity = capacity;
        if (growSize)
        {
            s64 base = requested - 1;
            newCapacity = growSize - base % growSize + base;
        }
        else
        {
            if (!newCapacity)
                newCapacity = 2;
            if (newCapacity >= requested)
                goto resize;
            do
                newCapacity *= 2;
            while (newCapacity < requested);
        }

        _ReadWriteBarrier();
        if (newCapacity < requested)
        {
            if (newCapacity == 0 && requested < 0)
                newCapacity = -1;
            else
                while (newCapacity < requested)
                    newCapacity = (newCapacity + requested) / 2;
        }

    resize:
        auto* allocator = g_Allocator_14D40B538;
        capacity = newCapacity;
        _ReadWriteBarrier();
        Fade* data = entries;
        if (data)
        {
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                newCapacity = capacity;
                data = entries;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            entries = static_cast<Fade*>(allocator->Reallocate(data, newCapacity * sizeof(*entries)));
        }
        else
        {
            const size_t bytes = newCapacity * sizeof(*entries);

            allocator = (Allocator*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)allocator));
            if (!allocator)
                g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();
            entries = static_cast<Fade*>(allocator->Allocate(bytes));
        }
    }
};

struct ViewFadeState
{
    byte reserved[0x10];
    FadeStorage fades;
    int count;
};

struct Globals
{
    byte reserved[0x24];
    int tick;
};

extern "C" Globals* g_ClientGlobals_14171F448;
extern "C" void ClearViewFades_140770BC0(ViewFadeState*);

static __forceinline float NonNegative(float value)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(value)));
}
}

// @decomp va=0x1407705e0 symbol=QueueViewFade_1407705E0 status=cleaned name=QueueViewFade subsys=client_entities
extern "C" DECOMP_NOINLINE void QueueViewFade_1407705E0(
    ViewFadeState* state, float duration, float hold, unsigned char red,
    unsigned char green, unsigned char blue, unsigned char alpha, unsigned flags)
{
    if (flags & 0x10)
        ClearViewFades_140770BC0(state);

    const float fadeDuration = NonNegative(duration);
    const float holdDuration = NonNegative(hold);
    state->fades.EnsureCapacity(static_cast<long long>(state->count + 1));

    s64 index = state->count;
    u64 scaled;
    _addcarry_u64(0, index * 3, 0, &scaled);
    _ReadWriteBarrier();
    state->count = int(index + 1);
    _ReadWriteBarrier();
    Fade* entries = state->fades.entries;
    _ReadWriteBarrier();
    Fade& entry = *reinterpret_cast<Fade*>(reinterpret_cast<byte*>(entries) + scaled * 8);
    const int tick = g_ClientGlobals_14171F448->tick;
    entry.fadeIn = 0.0f;
    entry.fadeOut = 0.0f;
    entry.hold = holdDuration;
    entry.tick = tick;
    if ((flags & 3) == 3)
    {
        entry.fadeIn = fadeDuration;
        entry.fadeOut = fadeDuration;
    }
    else if (flags & 2)
        entry.fadeIn = fadeDuration;
    else if (flags & 1)
        entry.fadeOut = fadeDuration;

    entry.green = green;
    entry.blue = blue;
    entry.red = red;
    entry.alpha = alpha;
    entry.flags = flags;
}

