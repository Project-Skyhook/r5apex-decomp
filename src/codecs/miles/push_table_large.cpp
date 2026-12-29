// Source Engine vscript (codecs/miles): Miles_PushTable implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Script
{
    void* vtable;
    VM* vm;
};

extern "C" void PushObject_141065150(VM*, Value);
}

// @decomp va=0x141056a10 symbol=Miles_PushTable_141056A10 status=cleaned name=Miles_PushTable subsys=audio_and_miles
extern "C" __declspec(noinline) bool Miles_PushTable_141056A10(Script* self, const Value* table)
{
    if (!table)
    {
        VM* vm = self->vm;
        Value& root = *reinterpret_cast<Value*>(reinterpret_cast<u8*>(vm) + 0xe0);
        u32 top = vm->top++;
        Value& slot = vm->stack[top];
        if (root.type & 0x08000000)
            ++root.object->refs;
        if (slot.type & 0x08000000)
        {
            RefCounted* old = slot.object;
            slot = root;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot = root;
        return true;
    }

    if (table == reinterpret_cast<const Value*>(-1)
        || (table->object == reinterpret_cast<RefCounted*>(-1) && table->type == ~0u
            && reinterpret_cast<const u32*>(table)[1] == ~0u)
        || table->type != 0x0a000020)
        return false;

    PushObject_141065150(self->vm, *table);
    return true;
}
