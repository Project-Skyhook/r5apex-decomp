// @decomp-ltcg
// Release the VM storage and unlink it from the shared state.
#include "vscript/script_numeric.h"
#include <stddef.h>

namespace
{
using namespace ScriptNumeric;
struct VMState;
struct State
{
    u8 reserved[0x4288];
    VMState* head;
};

struct WeakRef
{
    u8 reserved[0x28];
    Value target;
};
struct Frame { u8 head[16]; Value first, second; u8 tail[24]; };
struct Trap { u8 data[24]; };

template<class Entry>
struct Array
{
    int context;
    Entry* data;
    u32 count;
    u32 capacity;
};
struct VMState
{
    const void* const* methods;
    int refs;
    WeakRef* weakRef;
    u8 reserved[0x10];
    VMState* next;
    VMState* previous;
    u8 pad38[0x28];
    State* state;
    u8 pad68[0x18];
    Array<Value> stack;
    Array<Value> varargs;
    Value root;
    u8 padC0[8];
    Array<Frame> frames;
    Value temp, error, handler;
    Array<Trap> traps;
    u8 pad128[0x28];
    Value name;
};
static_assert(offsetof(VMState, name) == 0x150, "name offset");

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
extern "C" const void* VMMethods_1415BA308[];
extern "C" const void* RefCountedVtable_1414D5BC0[];
extern "C" void FinalizeVM_14109A420(VMState*);

static FORCEINLINE void Unlink(VMState*& head, VMState* self)
{
    VMState* previous = self->previous;
    VMState* next = self->next;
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

static FORCEINLINE void Release(Trap&) {}

static FORCEINLINE void Release(Frame& frame)
{
    Release(frame.second);
    Release(frame.first);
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

// @decomp va=0x14109a5f0 symbol=DestroyVM_14109A5F0 status=cleaned name=SQVM_Destroy subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void DestroyVM_14109A5F0(VMState* self)
{
    self->methods = VMMethods_1415BA308;
    FinalizeVM_14109A420(self);
    if (self->refs >= 0)
    {
        Unlink(self->state->head, self);
    }

    Release(self->name);
    Purge(self->traps);
    Release(self->handler);
    Release(self->error);
    Release(self->temp);
    Purge(self->frames);
    Release(self->root);
    Purge(self->varargs);
    Purge(self->stack);

    self->methods = RefCountedVtable_1414D5BC0;
    if (self->weakRef)
    {
        self->weakRef->target.type = 0x1000001;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&self->weakRef->target) + 4) = 0;
        self->weakRef->target.object = nullptr;
    }
}

