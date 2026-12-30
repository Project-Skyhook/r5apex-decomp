#include <intrin.h>
// @decomp-ltcg
#include "vscript/script_numeric.h"
#include "tier0/memalloc.h"

namespace
{
using namespace ScriptNumeric;
struct WeakRef
{
    u8 pad[0x28];
    u32 type;
    u32 offset;
    void* object;
};

struct Prototype
{
    const void* vtable;
    int refs;
    WeakRef* weak;
    byte reserved[16];
    Value source;
    u64 sourceInfo;
    Value name;
    u64 nameInfo;
    Value signature;
    u64 signatureInfo;
    int context;
    Value* values;
    unsigned count;
    unsigned capacity;
    byte tail[16];
};
static_assert(sizeof(Prototype) == 0x98, "prototype size");

extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" const void* RefCountedVtable_1414D5BC0[];
extern "C" void Free_14117FCF0(void*, size_t);

static FORCEINLINE void Release(Value& value)
{
    if ((value.type & 0x8000000) && --value.object->refs == 0)
        value.object->Release();
}
}

static FORCEINLINE void FreeValues(Prototype* __restrict self)
{
    unsigned capacity = self->capacity;
    if (capacity)
    {
        unsigned bytes = capacity * sizeof(Value);
        Bytes_14D4F3900[self->context] -= bytes;
        Total_14D4F38F8 -= bytes;
        Value* values = self->values;
        MemAlloc_Get()->FreeImpl(values);
        self->values = nullptr;
        self->count = self->capacity = 0;
    }
}

// @decomp va=0x141068b80 symbol=SQ_DestroyPrototype_141068B80 status=cleaned name=SQFunctionProto::Destroy subsys=squirrel_vm
extern "C" DECOMP_NOINLINE Prototype* SQ_DestroyPrototype_141068B80(Prototype* self, int flags)
{
    unsigned flagsValueBits;
    _addcarry_u32(0, static_cast<unsigned>(flags), 0, &flagsValueBits);
    flags = static_cast<int>(flagsValueBits);

    FreeValues(self);
    Release(self->signature);
    Release(self->name);
    Release(self->source);
    self->vtable = RefCountedVtable_1414D5BC0;
    if (self->weak)
    {
        self->weak->type = 0x01000001;
        self->weak->offset = 0;
        self->weak->object = nullptr;
    }
    if (flags & 1)
        Free_14117FCF0(self, sizeof(Prototype));
    return self;
}
