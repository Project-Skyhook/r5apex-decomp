#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::Value;
using ScriptNumeric::RefCounted;

struct SQVM
{
    byte pad[0x54];
    u32 stackBase;
    Value* frame;
    byte reserved[0x18];
    u32 top;
    byte gap[12];
    Value* stack;
    byte tail[0xA4];
    int suspended;
};

struct SQArray
{
    byte pad[0x50];
    int count;
};

extern "C"
{
    void SQVM_RaiseError(SQVM*, const char*, ...);
    bool GetTypedValue_141061510(SQVM*, int, u32, Value**);
    int SQ_Throw_1410651E0(SQVM*, const char*);
    void SQArray_Append_140B2B920(SQArray*, const Value*);
    bool NewSlot_1410A21C0(SQVM*, Value&, const Value&, const Value&, bool);
    bool Call_1410A2540(SQVM*, Value&, int, u32, Value&, int, int);
    void SQPopMany(SQVM*, int);
}

static FORCEINLINE void ClearSlot(Value& slot, u32 flags, RefCounted* const& zero)
{
    // Invalidate the slot before releasing its previous object.
    slot.tag = 0x01000001;
    if (flags)
    {
        RefCounted* old = slot.object;
        slot.object = zero;
        --old->refs;
        if (!old->refs)
            old->Release();
    }
    else
        slot.object = zero;
}

static FORCEINLINE void PopValue(SQVM* vm)
{
    RefCounted* zero;
    std::memset(&zero, 0, sizeof(zero));
    u32 top = vm->top - 1;
    vm->top = top;
    Value& slot = vm->stack[top];
    u32 flags = slot.type & 0x08000000;
    ClearSlot(slot, flags, zero);
}

static FORCEINLINE void PopPair(SQVM* vm)
{
    for (int i = 0; i < 2; ++i)
    {
        u32 top = vm->top - 1;
        vm->top = top;
        Value& slot = vm->stack[top];
        u32 flags;
        _addcarry_u32(0, slot.type & 0x08000000, 0, &flags);
        ClearSlot(slot, flags, nullptr);
    }
}

static FORCEINLINE void Assign(Value& dst, const Value& src)
{
    if (src.type & 0x08000000)
        ++src.object->refs;
    ScriptNumeric::ReplaceSlot(dst, src);
}

static FORCEINLINE void Release(Value& value)
{
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
}
}

// @decomp va=0x1410621f0 symbol=sq_arrayappend_1410621F0 status=cleaned name=sq_arrayappend subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int sq_arrayappend_1410621F0(SQVM* vm, int index)
{
    if (int(vm->top - vm->stackBase) < 2)
    {
        SQVM_RaiseError(vm, "not enough params in the stack");
        return -1;
    }
    SQArray* array;
    {
        Value* value;
        if (!GetTypedValue_141061510(vm, index, 0x08000040, &value))
            return -1;
        array = reinterpret_cast<SQArray*>(value->object);
    }
    if (array->count >= 1000000)
        return SQ_Throw_1410651E0(vm, "Array size exceeds one million");
    SQArray_Append_140B2B920(array, &vm->stack[vm->top - 1]);
    PopValue(vm);
    return 0;
}

// @decomp va=0x141065280 symbol=sq_call_141065280 status=cleaned name=sq_call subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int sq_call_141065280(SQVM* vm, int params, int retval, int raiseError)
{
    Value value;
    value.tag = 0x01000001;
    value.object = nullptr;
    u32 base = vm->top - params;
    Value* closure = &vm->stack[base - 1];
    int result = 0;
    if (closure->type == 0x01000001 ||
        !Call_1410A2540(vm, *closure, params, base, value, raiseError != 0, closure->type))
    {
        SQPopMany(vm, params);
        result = -1;
    }
    else
    {
        if (!vm->suspended)
            SQPopMany(vm, params);
        if (retval)
        {
            u32 index = vm->top++;
            Value& slot = vm->stack[index];
            Assign(slot, value);
        }
    }
    Release(value);
    return result;
}

// @decomp va=0x141064250 symbol=sq_newslot_141064250 status=cleaned name=sq_newslot subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int sq_newslot_141064250(SQVM* vm, int index)
{
    if (int(vm->top - vm->stackBase) < 3)
    {
        SQVM_RaiseError(vm, "not enough params in the stack");
        return -1;
    }
    Value* object = index >= 0 ? vm->frame + index - 1 : vm->stack + (vm->top + index);
    if (object->type == 0x0A000020 || object->type == 0x08004000)
    {
        Value* key = &vm->stack[vm->top - 2];
        if (key->type == 0x01000001)
            return SQ_Throw_1410651E0(vm, "null is not a valid key");
        NewSlot_1410A21C0(vm, *object, *key, vm->stack[vm->top - 1], false);
        PopPair(vm);
    }
    return 0;
}
