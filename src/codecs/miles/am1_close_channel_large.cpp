// @decomp-ltcg
// Source Engine codecs/miles: Miles_CloseChannel implementation.

#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Signal
{
    Value object;
    Value name;
    void* waiting;
    Signal* following;
    Signal* previous;
    Signal* next;
};
struct Work
{
    Value object;
    Value name;
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Value Empty_14131FFC0;
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* Init_140462930();
extern "C" void Notify_141049470(VM*, const Value*, const Value*);
extern "C" void ReleaseShared_140B34440(void*, Value*);

struct Channel
{
    u8 reserved[0x10];
    void* owner;
    Signal* signals;
    Signal* endSignals;
    u8 padding[0x10];
    Channel* waiting;
    Channel* parent;
    bool closeParent;
    bool closing;
    u8 reserved4a[6];
    Channel* next;
    Channel* previous;
};

struct Mixer
{
    u8 reserved[0x18];
    bool queue;
    u8 padding[0x26f];
    Channel free;
    u8 reserved2e8[0xd0];
    Value object;
    Value endObject;
};

extern "C" void SQThread_MoveToPool(void*, Mixer*, Channel*);
extern "C" void Miles_RecycleChannel_14104A5B0(VM*, Mixer*, Channel*);
extern "C" void FinalizeChannel_14104BAE0(VM*, Mixer*, Channel*);

static DECOMP_NOINLINE void Miles_RemoveSignalChain_14104A3F0(VM* vm, Mixer*, Signal* signal, const Value* callback)
{
    while (signal)
    {
        Work work;
        const __m128 object = _mm_loadu_ps(&signal->object.tagLane);
        Signal* previous = signal->previous;
        Signal* following = signal->following;
        Signal* next = signal->next;
        const __m128 empty = _mm_loadu_ps(&Empty_14131FFC0.tagLane);
        _ReadWriteBarrier();
        Total_14D4F38F8 -= sizeof(Signal);
        signal->following = nullptr;
        _mm_storeu_ps(&signal->object.tagLane, empty);
        signal->waiting = nullptr;
        _mm_storeu_ps(&work.object.tagLane, object);
        _ReadWriteBarrier();
        const __m128 name = _mm_loadu_ps(&signal->name.tagLane);
        _mm_storeu_ps(&signal->name.tagLane, empty);
        previous->next = next;
        Signal* nextLink = signal->next;
        Signal* previousLink = signal->previous;
        _mm_storeu_ps(&work.name.tagLane, name);
        nextLink->previous = previousLink;

        const int context = *reinterpret_cast<int*>(vm->shared->pad + 0x4430);
        Bytes_14D4F3900[context] -= sizeof(Signal);
        if (!Allocator_14D40B538)
            Allocator_14D40B538 = Init_140462930();
        Allocator_14D40B538->Free(signal);
        Notify_141049470(vm, callback, &work.object);
        if (work.object.type & 0x08000000)
            ReleaseShared_140B34440(vm->shared->pad + 0x4050, &work.object);
        if (work.name.type & 0x08000000)
            ReleaseShared_140B34440(vm->shared->pad + 0x4050, &work.name);
        signal = following;
    }
}

static FORCEINLINE void Unlink(Channel* channel)
{
    channel->previous->next = channel->next;
    channel->next->previous = channel->previous;
    channel->next = nullptr;
    channel->previous = nullptr;
}
}

// @decomp va=0x14104b940 symbol=Miles_CloseChannel_14104B940 status=cleaned name=Miles_CloseChannel subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_CloseChannel_14104B940(VM* vm, Mixer* mixer, Channel* channel)
{
    if (channel->closing)
        return;

    channel->closing = true;
    if (Channel* waiting = channel->waiting)
    {
        if (mixer->queue)
        {
            if (waiting->owner)
            {
                Unlink(waiting);
                waiting->owner = nullptr;
            }
            SQThread_MoveToPool(vm, mixer, waiting);
        }
        else
        {
            Miles_RecycleChannel_14104A5B0(vm, mixer, waiting);
        }
        channel->waiting->parent = nullptr;
        channel->waiting = nullptr;
    }

    if (channel->parent)
    {
        channel->parent->waiting = nullptr;
        if (channel->closeParent)
            Miles_CloseChannel_14104B940(vm, mixer, channel->parent);
        channel->closeParent = false;
    }
    if (channel->owner)
    {
        Unlink(channel);
        channel->owner = nullptr;
    }
    if (channel->signals)
    {
        Miles_RemoveSignalChain_14104A3F0(vm, mixer, channel->signals, &mixer->object);
        channel->signals = nullptr;
        if (channel->previous)
            Unlink(channel);
    }
    if (channel->endSignals)
    {
        Miles_RemoveSignalChain_14104A3F0(vm, mixer, channel->endSignals, &mixer->endObject);
        channel->endSignals = nullptr;
    }

    FinalizeChannel_14104BAE0(vm, mixer, channel);
    if (channel->previous)
        Unlink(channel);
    channel->previous = &mixer->free;
    channel->next = mixer->free.next;
    mixer->free.next = channel;
    channel->next->previous = channel;
}


