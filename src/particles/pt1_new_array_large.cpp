// Source Engine particles: NewArray implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct SQArray;
struct State
{
    byte reserved[0x4288];
    SQArray* head;
    byte pad[0x1a0];
    int context;
};
struct Array
{
    int context;
    void* data;
    u64 count;
};
struct SQArray
{
    void* methods;
    u32 refs;
    void* weakRef;
    int context;
    void* reserved;
    SQArray* next;
    SQArray* previous;
    State* state;
    Array values;
};
static_assert(sizeof(SQArray) == 0x58, "array size");
struct Heap;
struct Methods
{
    void* unused;
    SQArray* (*allocate)(Heap*, size_t);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* ArrayMethods_1414D5B90[];
extern "C" void Resize_140B241F0(Array*, int, const Value&);
}

static FORCEINLINE void InitArray(Array* values, int context, int count)
{
    values->context = context;
    values->data = nullptr;
    values->count = 0;
    Value empty;
    empty.tag = 0x1000001;
    empty.object = nullptr;
    Resize_140B241F0(values, count, empty);
}

// @decomp va=0x140b1d460 symbol=NewArray_140B1D460 status=cleaned name=NewArray subsys=particles
extern "C" DECOMP_NOINLINE SQArray* NewArray_140B1D460(State* state, int count)
{
    Bytes_14D4F3900[state->context] += sizeof(SQArray);
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    SQArray* array = Heap_14D40B538->methods->allocate(Heap_14D40B538, sizeof(SQArray));
    int context = state->context;
    Total_14D4F38F8 += sizeof(SQArray);
    array->refs = 0;
    array->weakRef = nullptr;
    array->context = context;
    array->methods = ArrayMethods_1414D5B90;
    InitArray(&array->values, context, count);
    static_cast<volatile SQArray*>(array)->next = nullptr;
    array->previous = nullptr;
    array->state = state;
    array->next = state->head;
    if (state->head)
        state->head->previous = array;
    state->head = array;
    return array;
}
