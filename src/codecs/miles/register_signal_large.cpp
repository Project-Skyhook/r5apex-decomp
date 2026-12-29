// Source Engine codecs/miles script VM: registers named script signal descriptors.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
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

struct Object { u8 reserved[0x3a8]; Value table; };
extern "C" int GetSize_1410615D0(VM*, u32);
extern "C" void PushInt_141061C70(VM*, int);
extern "C" void SetSlot_141064250(VM*, int);
static FORCEINLINE void PushKey(VM* vm, const Value& key, Value& source)
{
    source = key;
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

// @decomp va=0x14104cf20 symbol=Miles_RegisterSignal_14104CF20 status=cleaned name=Miles_RegisterSignal subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_RegisterSignal_14104CF20(VM* vm, Object* object, const Value* key)
{
    Value temp;
    PushKey(vm, object->table, temp);
    PushKey(vm, *key, temp);

    Value& source = vm->stack[vm->top - 2];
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
    if (count >= 65536)
        return false;
    PushInt_141061C70(vm, count);
    SetSlot_141064250(vm, -3);
    Pop(vm);
    return true;
}
