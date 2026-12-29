// Release script table entries and detach the table from its shared state.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Table;
struct State
{
    u8 reserved[0x4288];
    Table* head;
    byte gap[0x4430 - 0x4290];
    int context;
};

struct WeakRef
{
    u8 reserved[0x28];
    Value target;
};
struct Pair { Value key, value; int hash; u16 next, prev; };


struct Table
{
    const void* const* methods;
    int refs;
    WeakRef* weakRef;
    u8 reserved[0x10];
    Table* next;
    Table* previous;
    State* state;
    RefCounted* delegate;
    Pair* entries;
    unsigned capacity;
    byte pad54[8];
    int first;
};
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
extern "C" const void* TableMethods_1414D6248[];
extern "C" const void* RefCountedVtable_1414D5BC0[];


static FORCEINLINE void Unlink(Table*& head, Table* self)
{
    Table* previous = self->previous;
    Table* next = self->next;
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


}

// @decomp va=0x140b36710 symbol=DestroyTable_140B36710 status=cleaned name=DestroyTable subsys=particles
extern "C" DECOMP_NOINLINE void DestroyTable_140B36710(Table* self)
{
    self->methods = TableMethods_1414D6248;
    if (self->delegate)
    {
        if (!--self->delegate->refs)
            self->delegate->Release();
        self->delegate = nullptr;
    }
    self->delegate = nullptr;
    if (self->refs >= 0)
        Unlink(self->state->head, self);

    Pair* entries = self->entries;
    int index = self->first;
    if (index != -1)
    {
        for (;;)
        {
            Release(entries[index]);
            entries = self->entries;
            int next = entries[index].next;
            if (next == index)
                break;
            index = next;
        }
    }
    FreeStorage(entries, self->capacity * u32(sizeof(Pair)), self->state->context);
    self->methods = RefCountedVtable_1414D5BC0;
    if (self->weakRef)
    {
        self->weakRef->target.type = 0x1000001;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&self->weakRef->target) + 4) = 0;
        self->weakRef->target.object = nullptr;
    }
}

