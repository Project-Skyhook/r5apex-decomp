// Source Engine codecs/miles script VM: copies key/value pair slots between script containers.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
static FORCEINLINE void Store(Value& dest, const Value& source)
{
    if (source.type & 0x08000000)
        ++source.object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
}

struct Pair { Value key, value; };
struct Heap;
struct Methods
{
    void* unused[3];
    Pair* (*reallocate)(Heap*, Pair*, size_t);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
struct Array { int context; Pair* values; u32 count, capacity; };
}

// @decomp va=0x141068890 symbol=Miles_CopyPairs_141068890 status=cleaned name=Miles_CopyPairs subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_CopyPairs_141068890(Array* self, const Array* source)
{
    for (u32 i = 0; i < self->count; ++i)
    {
        Pair& element = self->values[i];
        if ((element.value.type & 0x08000000) && --element.value.object->refs == 0)
            element.value.object->Release();
        if ((element.key.type & 0x08000000) && --element.key.object->refs == 0)
            element.key.object->Release();
    }

    u32 capacity = source->count ? source->count : 4;
    Pair* previous = self->values;
    u32 oldBytes = self->capacity * sizeof(Pair);
    u32 newBytes = capacity * sizeof(Pair);
    Bytes_14D4F3900[self->context] += size_t(newBytes) - oldBytes;
    Total_14D4F38F8 += size_t(newBytes) - oldBytes;
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    self->values = Heap_14D40B538->methods->reallocate(Heap_14D40B538, previous, newBytes);
    self->capacity = capacity;
    for (u32 i = 0; i < source->count; ++i)
    {
        Pair& dest = self->values[i];
        const Pair& item = source->values[i];
        static_cast<volatile Value&>(dest.key).tag = 0x01000001;
        dest.key.object = nullptr;
        dest.value.tag = 0x01000001;
        dest.value.object = nullptr;
        Store(dest.key, item.key);
        Store(dest.value, item.value);
    }
    self->count = source->count;
    self->context = source->context;
}
