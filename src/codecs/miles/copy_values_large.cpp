// Source Engine vscript (codecs/miles): Miles_CopyValues implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Heap;
struct Methods
{
    void* unused[3];
    Value* (*reallocate)(Heap*, Value*, size_t);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
struct Array { int context; Value* values; u32 count, capacity; };
}

// @decomp va=0x1410675e0 symbol=Miles_CopyValues_1410675E0 status=cleaned name=Miles_CopyValues subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_CopyValues_1410675E0(Array* self, const Array* source)
{
    for (u32 i = 0; i < self->count; ++i)
    {
        Value& element = self->values[i];
        if ((element.type & 0x08000000) && --element.object->refs == 0)
            element.object->Release();
    }

    u32 capacity = source->count ? source->count : 4;
    Value* previous = self->values;
    u32 oldBytes = self->capacity * sizeof(Value);
    u32 newBytes = capacity * sizeof(Value);
    Bytes_14D4F3900[self->context] += size_t(newBytes) - oldBytes;
    Total_14D4F38F8 += size_t(newBytes) - oldBytes;
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    self->values = Heap_14D40B538->methods->reallocate(Heap_14D40B538, previous, newBytes);
    self->capacity = capacity;
    for (u32 i = 0; i < source->count; ++i)
    {
        Value& dest = self->values[i];
        dest = source->values[i];
        if (dest.type & 0x08000000)
            ++dest.object->refs;
    }
    self->count = source->count;
    self->context = source->context;
}
