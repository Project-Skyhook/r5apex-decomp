#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::Value;
struct FunctionProto;
struct SharedState
{
    byte reserved[0x4288];
    FunctionProto* head;
};

struct WeakRef
{
    byte reserved[0x28];
    u32 type, flags;
    u64 target;
};

struct FunctionProto
{
    const void* const* methods;
    int refs;
    WeakRef* weak;
    byte reserved[0x10];
    FunctionProto* next;
    FunctionProto* previous;
    SharedState* state;
    byte pad40[8];
    Value source, name;
    byte pad68[8];
    Value returnType;
    byte storage[0xb0];
};
static_assert(sizeof(FunctionProto) == 0x130, "Function prototype size");

extern "C" const void* ProtoMethods_1415B9BA0[];
extern "C" const void* RefCountedVtable_1414D5BC0[];
extern "C" void Delete_14117FCF0(void*, size_t);

static FORCEINLINE void Unlink(FunctionProto*& head, FunctionProto* self)
{
    FunctionProto* previous = self->previous;
    FunctionProto* next = self->next;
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
}

// @decomp va=0x141084160 symbol=SQFunctionProto_Delete status=cleaned name=SQFunctionProto::DeletingDestructor subsys=squirrel_vm
extern "C" DECOMP_NOINLINE FunctionProto* SQFunctionProto_Delete(FunctionProto* self, unsigned flags)
{
    self->methods = ProtoMethods_1415B9BA0;
    if (self->refs >= 0)
        Unlink(self->state->head, self);
    Release(self->returnType);
    Release(self->name);
    Release(self->source);
    self->methods = RefCountedVtable_1414D5BC0;
    if (self->weak)
    {
        self->weak->type = 0x01000001;
        self->weak->flags = 0;
        self->weak->target = 0;
    }
    if (flags & 1)
        Delete_14117FCF0(self, sizeof(FunctionProto));
    return self;
}
