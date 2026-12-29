// @decomp-flags /volatile:iso
// Squirrel const table start and object stack push helpers
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

// @decomp va=0x141063730 symbol=sq_startconsttable status=cleaned name=sq_startconsttable subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void sq_startconsttable(VM* vm)
{
    const Value& result = *reinterpret_cast<Value*>(reinterpret_cast<u8*>(vm->shared) + 0x40e8);
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (result.type & 0x08000000)
        ++result.object->refs;
    ReplaceSlot(slot, result);
}

// @decomp va=0x141065150 symbol=SQ_PushObject_141065150 status=cleaned name=SQ_PushObject subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_PushObject_141065150(VM* vm, const Value* source)
{
    Value result = *source;
    RefCounted* object = static_cast<volatile Value&>(result).object;
    const u32 reference = result.type & 0x08000000;
    if (reference)
        ++object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (reference)
        ++object->refs;
    ReplaceSlot(slot, result);
    if (reference)
    {
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
}
