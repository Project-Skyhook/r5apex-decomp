// Copies script values into a record and releases the previous values.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RefObject
{
    struct
    {
        void* reserved;
        void (*Release)(RefObject*);
    }* methods;
    int refs;
    void* weakRef;
    int context;
};
struct Value
{
    u32 type;
    u32 flags;
    RefObject* object;
};
struct State;
struct Collectable : RefObject
{
    void* reserved;
    Collectable* next;
    Collectable* previous;
    State* state;
};
struct Array : Collectable
{
    byte pad[8];
    Value* values;
    int count;
};
struct Record : Collectable
{
    int count;
    Value values[1];
};
struct State
{
    byte pad[0x4004];
    bool busy;
    byte pad2[0x4098 - 0x4005];
    bool pending;
    byte pad3[7];
    Value source, record;
    byte pad4[0x4288 - 0x40c0];
    Collectable* head;
    byte pad5[0x4430 - 0x4290];
    int context;
};
struct Allocator
{
    struct
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_ScriptBytes_14D4F38F8;
extern "C" void* g_RecordMethods_1414D61B8[];

static FORCEINLINE void Release(RefObject* value)
{
    auto& refs = *reinterpret_cast<u32*>(&value->refs);
    _addcarry_u32(0, refs, ~0u, &refs);
    if (!refs)
        value->methods->Release(value);
}

static FORCEINLINE void InitRecordFields(Record* record, int context)
{
    record->refs = 0;
    _ReadWriteBarrier();
    record->weakRef = nullptr;
    record->context = context;
}

}

// @decomp va=0x140b34ff0 symbol=FinalizeScriptRecord_140B34FF0 status=matched name=FinalizeScriptRecord subsys=particles
extern "C" DECOMP_NOINLINE void FinalizeScriptRecord_140B34FF0(State* self)
{
    if (self->busy)
        return;

    const Value source = self->source;
    auto* array = static_cast<Array*>(source.object);
    self->pending = true;
    const unsigned refFlag = source.type & 0x8000000;
    if (refFlag)
        ++array->refs;

    const int count = array->count;
    const unsigned allocationSize = (static_cast<unsigned>(count) + 9u) * 16u;
    auto* counter = &g_ContextBytes_14D4F3900[self->context];
    _ReadWriteBarrier();
    *counter += allocationSize;
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* record = static_cast<Record*>(allocator->methods->Alloc(allocator, allocationSize));

    const int context = self->context;
    g_ScriptBytes_14D4F38F8 += allocationSize;

    auto* methods = reinterpret_cast<decltype(record->methods)>(g_RecordMethods_1414D61B8);
    InitRecordFields(record, context);
    record->methods = methods;
    record->next = nullptr;
    record->previous = nullptr;
    record->state = self;
    record->next = self->head;
    if (self->head)
        self->head->previous = record;
    self->head = record;
    record->count = count;
    for (int i = 0; i < record->count; ++i)
    {
        Value& value = record->values[i];
        value = array->values[static_cast<unsigned>(i)];
        if (value.type & 0x8000000)
            ++value.object->refs;
    }
    if (refFlag)
        Release(array);

    const Value value = {0x8200000, 0, record};
    record->refs += 2;
    if (self->record.type & 0x8000000)
    {
        auto* oldValue = self->record.object;
        self->record = value;
        Release(oldValue);
    }
    else
        self->record = value;
    Release(record);

    const u32 oldType = self->source.type;
    self->source.type = 0x1000001;
    self->source.flags = 0;
    u32 oldRefFlag;
    _addcarry_u32(0, oldType & 0x8000000, 0, &oldRefFlag);
    if (oldRefFlag)
    {
        auto* oldSource = self->source.object;
        self->source.object = nullptr;
        Release(oldSource);
    }
    else
        self->source.object = nullptr;
}
