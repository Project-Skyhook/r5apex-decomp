// Source Engine codecs/miles script VM: resizes key/value pair storage buffers.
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
struct Array { int context; Pair* items; u32 count, capacity; };
extern "C" Pair* Resize_14108D990(Pair*, u32, u32, int);

static FORCEINLINE void Release(Value& value)
{
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
}
}

// @decomp va=0x141067460 symbol=Miles_ResizePairs_141067460 status=cleaned name=Miles_ResizePairs subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ResizePairs_141067460(Array* self, u32 count, const Pair* fill)
{
    if (count > self->capacity)
    {
        u32 capacity = count ? count : 4;
        self->items = Resize_14108D990(self->items, self->capacity * sizeof(Pair),
                                       capacity * sizeof(Pair), self->context);
        self->capacity = capacity;
    }
    if (count > self->count)
    {
        while (self->count < count)
        {
            Pair& dest = self->items[self->count];
            static_cast<volatile Value&>(dest.key).tag = 0x01000001;
            dest.key.object = nullptr;
            static_cast<volatile Value&>(dest.value).tag = 0x01000001;
            dest.value.object = nullptr;
            Store(dest.key, fill->key);
            Store(dest.value, fill->value);
            ++self->count;
        }
    }
    else
    {
        for (u32 i = count; i < self->count; ++i)
        {
            Pair& dest = self->items[i];
            Release(dest.value);
            Release(dest.key);
        }
        self->count = count;
    }
}
