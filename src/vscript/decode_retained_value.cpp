#include "tier0/pointer_bits.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Entry
{
    Value value;
    int refs;
};
struct Context
{
    u8 reserved[0x42a0];
    VM* vm;
};
extern "C" Context* g_DecodeContext_1660AB2E8;
extern "C" void DecodeValue_141097690(Value*, const Value*, const void**, int);
extern "C" Entry* Lookup_140B34650(void*, Value*, void**, void**, bool);
}

// @decomp va=0x141050a80 symbol=SQ_DecodeRetainedValue_141050A80 status=cleaned subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_DecodeRetainedValue_141050A80(Value* value, const Value* input, const void** cursor, int category)
{
    DecodeValue_141097690(value, input, cursor, category);
    if (!(static_cast<volatile Value*>(value)->type & 0x08000000))
        return;
    {
        void* slot;
        void* previous;
        auto table = g_DecodeContext_1660AB2E8->vm->shared->pad + 0x4050;
        ++Lookup_140B34650(table, value, &slot, &previous, true)->refs;
    }
    if (!(static_cast<volatile Value*>(value)->type & 0x08000000) || --value->object->refs != 0)
        return;
    return PointerOps::ThroughCarry(value)->object->Release();
}
