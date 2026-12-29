// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "vscript/script_numeric.h"

// --- Merged from am1_close_channel_large.cpp ---
namespace src_u0 {
// Source Engine codecs/miles: Miles_CloseChannel implementation.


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
} // namespace src_u0

// --- Merged from am1_destroy_class_large.cpp ---
namespace src_u1 {
// Source Engine codecs/miles: Miles_DestroyClass implementation.

namespace
{
using namespace ScriptNumeric;
struct Class;
struct State
{
    u8 reserved[0x4288];
    Class* head;
};

struct WeakRef
{
    u8 reserved[0x28];
    Value target;
};
struct Pair { Value key, value; };

template<class Entry>
struct Array
{
    int context;
    Entry* data;
    u32 count;
    u32 capacity;
};
struct Class
{
    const void* const* methods;
    int refs;
    WeakRef* weakRef;
    u8 reserved[0x10];
    Class* next;
    Class* previous;
    State* state;
    void* members;
    Class* parent;
    Array<Pair> defaults;
    Array<Pair> methodsArray;
    Array<Value> metadata;
    Value attributes;
    void* typeTag;
    Value name;
    void* releaseHook;
    bool locked;
    int numUserDataBytes;
};
static_assert(sizeof(Class) == 0xd0, "class size");

struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
extern "C" Allocator* Heap_14D40B538;
extern "C" Allocator* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" const void* ClassMethods_1415B6348[];
extern "C" const void* RefCountedVtable_1414D5BC0[];
extern "C" void Miles_FinalizeClass_141067C10(Class*);

static FORCEINLINE void Unlink(Class*& head, Class* self)
{
    Class* previous = self->previous;
    Class* next = self->next;
    if (previous)
        previous->next = next;
    else
        head = next;
    if (self->next)
        self->next->previous = self->previous;
    self->next = nullptr;
    self->previous = nullptr;
}

static FORCEINLINE void Release(Value& value)
{
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
}

static FORCEINLINE void Release(Pair& pair)
{
    Release(pair.value);
    Release(pair.key);
}

static FORCEINLINE void FreeStorage(void* data, u32 bytes, int context)
{
    Bytes_14D4F3900[context] -= bytes;
    Total_14D4F38F8 -= bytes;
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    Heap_14D40B538->methods->free(Heap_14D40B538, data);
}

template<class Entry>
static FORCEINLINE void Purge(Array<Entry>& array)
{
    if (array.capacity)
    {
        for (u32 i = 0; i < array.count; ++i)
            Release(array.data[i]);

        FreeStorage(array.data, array.capacity * u32(sizeof(Entry)), array.context);
        array.data = nullptr;
        array.count = 0;
        array.capacity = 0;
    }
}
}

// @decomp va=0x141067e10 symbol=Miles_DestroyClass_141067E10 status=cleaned name=Miles_DestroyClass subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_DestroyClass_141067E10(Class* self)
{
    self->methods = ClassMethods_1415B6348;
    if (self->refs >= 0)
    {
        Unlink(self->state->head, self);
    }

    Miles_FinalizeClass_141067C10(self);
    Release(self->name);
    Release(self->attributes);
    Purge(self->metadata);
    Purge(self->methodsArray);
    Purge(self->defaults);

    self->methods = RefCountedVtable_1414D5BC0;
    if (self->weakRef)
    {
        self->weakRef->target.type = 0x1000001;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&self->weakRef->target) + 4) = 0;
        self->weakRef->target.object = nullptr;
    }
}
} // namespace src_u1

// --- Merged from am1_new_class_large.cpp ---
namespace src_u2 {
// Source Engine codecs/miles: Miles_NewClass implementation.

namespace
{
using namespace ScriptNumeric;
struct Class;
struct State
{
    u8 reserved[0x4288];
    Class* head;
    u8 pad[0x1a0];
    int context;
};
struct Array
{
    int context;
    void* data;
    u64 size;
};
struct Class
{
    void** methods;
    u32 refs;
    void* weakRef;
    int context;
    u8 reserved[0xc];
    Class* next;
    Class* previous;
    State* state;
    RefCounted* members;
    Class* parent;
    Array defaults;
    Array methodsArray;
    Array metadata;
    Value attributes;
    void* typeTag;
    Value cached;
    void* releaseHook;
    bool locked;
    int numUserDataBytes;
};
static_assert(sizeof(Class) == 0xd0, "class size");
struct Heap;
struct Methods
{
    void* unused;
    Class* (*allocate)(Heap*, size_t);
};
struct Heap { Methods* methods; };

extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* ClassMethods_1415B6348[];
extern "C" void InitMetadata_140B241F0(Array*, int, Value*);
extern "C" void Miles_CopyPairs_141068890(Array*, const Array*);
extern "C" void Miles_CopyValues_1410675E0(Array*, const Array*);
extern "C" RefCounted* CloneTable_140B36FF0(RefCounted*);
extern "C" RefCounted* NewTable_140B1D370(State*, int, int);

static FORCEINLINE void InitializeClass(Class* result, Class* parent, State* state)
{
    const int context = state->context;
    Total_14D4F38F8 += sizeof(Class);
    Value empty;
    static_cast<volatile Value&>(empty).tag = 0x1000001;
    result->context = context;
    result->refs = 0;
    result->weakRef = nullptr;
    static_cast<volatile Class*>(result)->methods = ClassMethods_1415B6348;
    static_cast<volatile Class*>(result)->defaults.context = context;
    result->defaults.data = nullptr;
    result->defaults.size = 0;
    static_cast<volatile Class*>(result)->methodsArray.context = context;
    result->methodsArray.data = nullptr;
    result->methodsArray.size = 0;
    static_cast<volatile Class*>(result)->metadata.context = context;
    Array& metadata = result->metadata;
    metadata.data = nullptr;
    result->metadata.size = 0;
    result->attributes.tag = 0x1000001;
    result->attributes.object = nullptr;
    result->cached.tag = 0x1000001;
    result->cached.object = nullptr;
    result->parent = parent;
    result->typeTag = nullptr;
    result->releaseHook = nullptr;
    result->numUserDataBytes = 0;
    empty.object = nullptr;
    InitMetadata_140B241F0(&result->metadata, 19, &empty);

}
}

// @decomp va=0x1410611a0 symbol=Miles_NewClass_1410611A0 status=cleaned name=Miles_NewClass subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Class* Miles_NewClass_1410611A0(State* state, Class* parent)
{
    Bytes_14D4F3900[state->context] += sizeof(Class);
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    Class* result = Heap_14D40B538->methods->allocate(Heap_14D40B538, sizeof(Class));
    InitializeClass(result, parent, state);
    if (result->parent)
    {
        Miles_CopyPairs_141068890(&result->defaults, &parent->defaults);
        Miles_CopyPairs_141068890(&result->methodsArray, &parent->methodsArray);
        Miles_CopyValues_1410675E0(&result->metadata, &parent->metadata);
        ++result->parent->refs;
    }

    RefCounted* members = parent ? CloneTable_140B36FF0(parent->members)
                                 : NewTable_140B1D370(state, 0, state->context);
    result->members = members;
    _addcarry_u32(0, members->refs, 1, &members->refs);
    static_cast<volatile Class*>(result)->next = nullptr;
    result->locked = false;
    result->previous = nullptr;
    result->state = state;
    result->next = state->head;
    if (state->head)
        state->head->previous = result;
    state->head = result;
    return result;
}
} // namespace src_u2
