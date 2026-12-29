// @decomp-ltcg
// Source Engine codecs/miles: Miles_DestroyClass implementation.
#include "vscript/script_numeric.h"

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

