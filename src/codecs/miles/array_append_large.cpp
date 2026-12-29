// Source Engine codecs/miles script VM: appends strings and objects to script arrays.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Script { void* methods; VM* vm; };
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushObject_141059660(Script*, void*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty;
    std::memset(&empty, 0, sizeof(empty));
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}

static FORCEINLINE void PushArray(VM* vm, const Value* array)
{
    Value source = *array;
    u32 ref = source.type & 0x08000000;
    RefCounted* object = static_cast<volatile Value&>(source).object;
    if (ref)
        ++object->refs;
    u32 top = vm->top++;
    Value& dest = vm->stack[top];
    if (ref)
        ++object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
    if (ref && --object->refs == 0)
        object->Release();
}
}

// @decomp va=0x141056c70 symbol=Miles_AppendString_141056C70 status=cleaned name=Miles_AppendString subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_AppendString_141056C70(Script* self, const Value* array, const char* value)
{
    PushArray(self->vm, array);
    PushString_141061A50(self->vm, value, -1);
    Append_1410621F0(self->vm, -2);
    Pop(self->vm);
    return true;
}

// @decomp va=0x141056d80 symbol=Miles_AppendObject_141056D80 status=cleaned name=Miles_AppendObject subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_AppendObject_141056D80(Script* self, const Value* array, void* value)
{
    PushArray(self->vm, array);
    PushObject_141059660(self, value);
    Append_1410621F0(self->vm, -2);
    Pop(self->vm);
    return true;
}
