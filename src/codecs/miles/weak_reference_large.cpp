// Source Engine vscript (codecs/miles): creates a script weak reference (sq_weakref).
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" const char Invalid_1415B6160[];
extern "C" int Raise_1410651E0(VM*, const char*);
extern "C" RefCounted* Weak_140B2D610(RefCounted*, u32);
}

// @decomp va=0x141065c20 symbol=Miles_WeakRef_141065C20 status=cleaned name=sq_weakref subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_WeakRef_141065C20(VM* vm, int index)
{
    Value& arg = index >= 0 ? vm->args[index - 1] : vm->stack[vm->top + index];
    const u32 type = arg.type;
    if (!(type & 0x08000000))
    {
        Value source = arg;
        u32 ref = source.type & 0x08000000;
        RefCounted* object = static_cast<volatile Value&>(source).object;
        if (ref)
            ++object->refs;
        u32 top = vm->top++;
        Value& dest = vm->stack[top];
        if (ref)
            ++object->refs;
        ReplaceSlot(dest, source);
        if (ref && --object->refs == 0)
            object->Release();
    }
    else
    {
        u32 offset;
        std::memcpy(&offset, reinterpret_cast<const u8*>(&arg.tag) + 4, sizeof(offset));
        if (type == 0x08200000 && offset)
            return Raise_1410651E0(vm, Invalid_1415B6160);
        Value weak;
        static_cast<volatile Value&>(weak).tag = 0x08010000;
        RefCounted* object = Weak_140B2D610(arg.object, type);
        weak.object = object;
        ++object->refs;
        u32 top = vm->top;
        ++vm->top;
        Value& dest = vm->stack[top];
        ++object->refs;
        ReplaceSlot(dest, weak);
        if (--object->refs == 0)
            object->Release();
    }
    return 0;
}
