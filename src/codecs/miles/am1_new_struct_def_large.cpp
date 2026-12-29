// Source Engine codecs/miles: Miles_NewStructDef implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct SQStructDef;
struct State
{
    byte reserved[0x4288];
    SQStructDef* head;
    byte pad[0x1a0];
    int context;
};
struct Array
{
    int context;
    void* data;
    u64 count;
};
struct SQStructDef
{
    void* methods;
    u32 refs;
    void* weakRef;
    int context;
    void* reserved;
    SQStructDef* next;
    SQStructDef* previous;
    State* state;
    Value name;
    Array fields;
    Value members;
    Array types;
    int reserved2;
    int size;
    bool sealed;
    bool valid;
};
static_assert(sizeof(SQStructDef) == 0xa0, "structure definition size");
struct Heap;
struct Methods
{
    void* unused;
    SQStructDef* (*allocate)(Heap*, size_t);
};
struct Heap { Methods* methods; };
extern "C" Heap* Heap_14D40B538;
extern "C" Heap* GetHeap_140462930();
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* StructDefMethods_1414D61E8[];
extern "C" RefCounted* NewTable_140B1D370(State*, int, int);
}

// @decomp va=0x141068cf0 symbol=Miles_NewStructDef_141068CF0 status=cleaned name=Miles_NewStructDef subsys=audio_and_miles
extern "C" DECOMP_NOINLINE SQStructDef* Miles_NewStructDef_141068CF0(State* state)
{
    Bytes_14D4F3900[state->context] += sizeof(SQStructDef);
    if (!Heap_14D40B538)
        Heap_14D40B538 = GetHeap_140462930();
    SQStructDef* def = Heap_14D40B538->methods->allocate(Heap_14D40B538, sizeof(SQStructDef));
    int context = state->context;
    Total_14D4F38F8 += sizeof(SQStructDef);
    def->refs = 0;
    def->weakRef = nullptr;
    def->context = context;
    def->methods = StructDefMethods_1414D61E8;
    def->name.tag = 0x1000001;
    def->name.object = nullptr;
    def->fields.context = context;
    def->fields.data = nullptr;
    def->fields.count = 0;
    def->members.tag = 0x1000001;
    def->members.object = nullptr;
    def->types.context = context;
    def->types.data = nullptr;
    def->types.count = 0;
    static_cast<volatile SQStructDef*>(def)->next = nullptr;
    def->previous = nullptr;
    def->state = state;
    def->next = state->head;
    if (state->head)
        state->head->previous = def;
    state->head = def;
    def->size = 0;
    def->sealed = false;
    def->valid = true;
    Value table;
    table.tag = 0xA000020;
    RefCounted* object = NewTable_140B1D370(state, 0, state->context);
    table.object = object;
    object->refs += 2;
    ReplaceSlot(def->members, table);
    if (--object->refs == 0)
        object->Release();
    return def;
}
