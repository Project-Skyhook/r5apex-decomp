// Squirrel VM stack helpers for creating tables, arrays, objects, and strings
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
static FORCEINLINE void ReleaseObject(RefCounted* obj)
{
    u32 refs;
    _addcarry_u32(0, obj->refs, ~0u, &refs);
    obj->refs = refs;
    if (!refs)
        obj->Release();
}

static FORCEINLINE void PushObject(VM* vm, const Value& value)
{
    // The temporary and the destination slot each take a reference.
    RefCounted* object = value.object;
    ++object->refs;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ++object->refs;
    ReplaceSlot(slot, value);
    ReleaseObject(object);
}
}

extern "C" RefCounted* SQAlloc_B364(SharedState*, int);

// @decomp va=0x141063280 symbol=Miles_PushStruct_141063280 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_PushStruct_141063280(VM* vm, int count)
{
    Value value;
    static_cast<volatile Value&>(value).tag = 0x08200000;
    value.object = SQAlloc_B364(vm->shared, count);
    PushObject(vm, value);
    return 0;
}
