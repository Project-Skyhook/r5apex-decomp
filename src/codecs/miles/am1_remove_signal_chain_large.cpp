// Source Engine codecs/miles: Miles_RemoveSignalChain implementation.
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
}

// @decomp va=0x14104a3f0 symbol=Miles_RemoveSignalChain_14104A3F0 status=cleaned name=Miles_RemoveSignalChain subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_RemoveSignalChain_14104A3F0(VM* vm, void*, Signal* signal, const Value* callback)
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
