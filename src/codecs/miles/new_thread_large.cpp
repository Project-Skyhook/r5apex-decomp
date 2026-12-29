// Source Engine codecs/miles script VM: allocates and initializes a new script thread.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Thread : RefCounted { u8 reserved[0x150]; };
struct Heap;
struct Methods
{
    void* unused;
    Thread* (*allocate)(Heap*, size_t);
    void* unused2[3];
    void (*free)(Heap*, void*);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void Construct_14109A200(Thread*, SharedState*, int);
extern "C" bool Initialize_14109B6C0(Thread*, VM*, int);
static FORCEINLINE int Context(VM* vm)
{
    return *reinterpret_cast<int*>(vm->shared->reserved);
}
static FORCEINLINE void EnsureHeap()
{
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
}
}

// @decomp va=0x141061660 symbol=Miles_NewThread_141061660 status=cleaned name=Miles_NewThread subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Thread* Miles_NewThread_141061660(VM* vm, int stackSize)
{
    SharedState* shared = vm->shared;
    Bytes_14D4F3900[Context(vm)] += sizeof(Thread);
    EnsureHeap();
    Thread* object = Heap_14D40B538->methods->allocate(Heap_14D40B538, sizeof(Thread));
    SharedState* state = vm->shared;
    Total_14D4F38F8 += sizeof(Thread);
    Construct_14109A200(object, shared, *reinterpret_cast<int*>(state->reserved));
    if (Initialize_14109B6C0(object, vm, stackSize))
    {
        ++object->refs;
        Value value;
        value.tag = 0x08001000;
        value.object = object;
        u32 top = vm->top++;
        Value& dest = vm->stack[top];
        ++object->refs;
        ReplaceSlot(dest, value);
        if (--object->refs == 0)
            object->Release();
        return object;
    }

    using Destroy = void (*)(Thread*, int);
    (*reinterpret_cast<Destroy**>(object))[0](object, 0);
    state = vm->shared;
    Total_14D4F38F8 -= sizeof(Thread);
    Bytes_14D4F3900[*reinterpret_cast<int*>(state->reserved)] -= sizeof(Thread);
    EnsureHeap();
    Heap_14D40B538->methods->free(Heap_14D40B538, object);
    return nullptr;
}
