// Source Engine codecs/miles script VM: queries element counts for script collections.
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

struct ExtendedVM : VM { u8 gap[0x50]; Value table; };
struct Handle { u32 type, flags; RefCounted* object; };
struct Script { void* methods; ExtendedVM* vm; };
extern "C" void Push_141065150(VM*, Handle);
extern "C" int GetSize_1410615D0(VM*, u32);
}

// @decomp va=0x1410573f0 symbol=Miles_GetCollectionSize_1410573F0 status=cleaned name=Miles_GetCollectionSize subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_GetCollectionSize_1410573F0(Script* self, const Handle* collection)
{
    if (!collection)
    {
        ExtendedVM* vm = self->vm;
        u32 top = vm->top++;
        Store(vm->stack[top], vm->table);
    }
    else
    {
        if (collection == reinterpret_cast<const Handle*>(-1) ||
            (collection->object == reinterpret_cast<RefCounted*>(-1) &&
             collection->type == 0xffffffff && collection->flags == 0xffffffff))
            return 0;
        if (collection->type != 0x0a000020 && collection->type != 0x08000040)
            return 0;
        Push_141065150(self->vm, *collection);
    }

    VM* vm = self->vm;
    Value& source = vm->stack[vm->top - 1];
    u32 type = source.type;
    int count;
    switch (int(type))
    {
    case 0x08000010:
    case 0x08000400:
        count = *reinterpret_cast<int*>(reinterpret_cast<u8*>(source.object) + 0x30);
        break;
    case 0x08000040:
        count = *reinterpret_cast<int*>(reinterpret_cast<u8*>(source.object) + 0x50);
        break;
    case 0x0a000020:
        count = *reinterpret_cast<int*>(reinterpret_cast<u8*>(source.object) + 0x54);
        break;
    case 0x0a000080:
        count = *reinterpret_cast<int*>(reinterpret_cast<u8*>(source.object) + 0x48);
        break;
    default:
        count = GetSize_1410615D0(vm, type);
    }
    Pop(self->vm);
    return count;
}
