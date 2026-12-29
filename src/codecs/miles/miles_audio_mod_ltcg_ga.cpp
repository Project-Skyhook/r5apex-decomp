#include <intrin.h>
// @decomp-remove-flags /GT
// @decomp-flags /GA
// @decomp-ltcg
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
    u8 gap[8];
    Value result;
    u8 reserved38[0x18];
    Channel* next;
    Channel* previous;
};

struct Pool
{
    u8 reserved[8];
    Channel free;
};

struct Mixer
{
    u8 reserved[0x18];
    bool queue;
    u8 padding[0x247];
    Pool* pool;
    u8 reserved268[0x150];
    Value object;
};

struct Waiter
{
    u8 reserved[0x18];
    void* name;
    Channel* channel;
    u8 padding[8];
    Waiter* next;
};

struct Reference
{
    u8 reserved[0x10];
    u32 count;
};

extern "C" Waiter* FindWaiters_141049B80(VM*, const Value*, const Value*);
extern "C" Reference* Lookup_140B34650(void*, Value*, u64*, Reference**, bool);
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
extern "C" void Miles_RecycleChannel_14104A5B0(VM*, Mixer*, Channel*);

static FORCEINLINE void Unlink(Channel* channel)
{
    channel->previous->next = channel->next;
    channel->next->previous = channel->previous;
    channel->next = nullptr;
    channel->previous = nullptr;
}
}

// @decomp va=0x14104a9f0 symbol=Miles_ProcessSignalWaiters_14104A9F0 status=cleaned name=Miles_ProcessSignalWaiters subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ProcessSignalWaiters_14104A9F0(VM* vm, Mixer* mixer, const Value* key, const Value* name, const Value* result)
{
    Channel* pending[64];
    Waiter* head = FindWaiters_141049B80(vm, &mixer->object, key);
    while (head)
    {
        Waiter* current = head->next;
        int count = 0;
        if (current != head)
        {
            ptrdiff_t index = 0;
            do
            {
                if (current->name == name->object)
                {
                    if (index >= 64)
                        break;
                    Channel* channel = current->channel;
                    channel->result = *result;
                    if (channel->result.type & 0x8000000)
                    {
                        u64 slot;
                        Reference* previous;
                        ++Lookup_140B34650(vm->shared->pad + 0x4050, &channel->result, &slot, &previous, true)->count;
                    }
                    _addcarry_u32(0, count, 1, reinterpret_cast<u32*>(&count));
                    pending[index++] = channel;
                }
                current = current->next;
            } while (current != head);
        }

        const ptrdiff_t wideCount = count;
        if (mixer->queue)
        {
            for (ptrdiff_t i = 0; i < wideCount; ++i)
            {
                Channel* channel = pending[i];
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

                Pool* pool = mixer->pool;
                channel->previous = &pool->free;
                channel->next = pool->free.next;
                pool->free.next = channel;
                channel->next->previous = channel;
            }
        }
        else
        {
            for (ptrdiff_t i = 0; i < count; ++i)
                Miles_RecycleChannel_14104A5B0(vm, mixer, pending[i]);
        }
        if (current == head)
            break;
        head = FindWaiters_141049B80(vm, &mixer->object, key);
    }
}
