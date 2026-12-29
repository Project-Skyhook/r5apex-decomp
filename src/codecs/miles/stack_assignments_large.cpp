// Source Engine codecs/miles script VM: frame member, root table, and error handler assignment helpers.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
static FORCEINLINE void Store(Value& dest, const Value& source)
{
    if (source.type & 0x08000000)
        ++source.object->refs;
    if (dest.type & 0x08000000)
    {
        RefCounted* old = dest.object;
        dest = source;
        if (--old->refs == 0)
            old->Release();
    }
    else
        dest = source;
}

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

struct Frame { u8 pad[0x48]; Value values[1]; };
struct ExtendedVM : VM
{
    u8 gap[0x50];
    Value table, error, handler;
};
extern "C" const char Error_1415B5F48[];
extern "C" int Raise_1410651E0(VM*, const char*);
extern "C" void Convert_14109AED0(VM*, Value*, Value*);
}

// @decomp va=0x1410633b0 symbol=Miles_SetFrameMember_1410633B0 status=cleaned name=Miles_SetFrameMember subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SetFrameMember_1410633B0(VM* vm, int index)
{
    Value& frame = vm->stack[vm->top - 2];
    Value& source = vm->stack[vm->top - 1];
    auto* data = reinterpret_cast<Frame*>(frame.object);
    int first;
    std::memcpy(&first, reinterpret_cast<const u8*>(&frame.tag) + 4, sizeof(first));
    Store(data->values[first + index], source);
    Pop(vm);
    return 0;
}

// @decomp va=0x1410638a0 symbol=Miles_SetRootTable_1410638A0 status=cleaned name=Miles_SetRootTable subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SetRootTable_1410638A0(ExtendedVM* vm)
{
    Value source = vm->stack[vm->top - 1];
    if (source.type != 0x0a000020 && source.type != 0x01000001)
        return Raise_1410651E0(vm, Error_1415B5F48);
    Store(vm->table, source);
    Pop(vm);
    return 0;
}

// @decomp va=0x1410617d0 symbol=Miles_SetErrorHandler_1410617D0 status=cleaned name=Miles_SetErrorHandler subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_SetErrorHandler_1410617D0(ExtendedVM* vm)
{
    Value source = vm->stack[vm->top - 1];
    if (source.type == 0x08000100 || source.type == 0x08000200 || source.type == 0x01000001)
    {
        Store(vm->handler, source);
        Pop(vm);
    }
}

// @decomp va=0x141063980 symbol=Miles_ConvertStackValue_141063980 status=cleaned name=Miles_ConvertStackValue subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ConvertStackValue_141063980(VM* vm, int index)
{
    Value* source = index >= 0 ? &vm->args[index - 1] : &vm->stack[vm->top + index];
    Value value;
    value.tag = 0x01000001;
    std::memset(&value.object, 0, sizeof(value.object));
    Convert_14109AED0(vm, source, &value);
    u32 dest = vm->top++;
    Store(vm->stack[dest], value);
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
}
