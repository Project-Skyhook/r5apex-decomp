// @decomp-ltcg
#include "vscript/script_instance.h"

namespace ClientScriptTraceList
{
using namespace ScriptBinding;
struct List
{
    void** data;
    u8 pad[0x98];
    s64 count;
};
struct Filter { u8 pad[0x28]; List ignored; };
extern "C" Value g_null_142348B20;
extern "C" SQTypeTag g_entityTag_141F30CF0;
extern "C" int Next_141065D70(VM*);
extern "C" void AddToTail_1408FE730(List*);
static FORCEINLINE void PushRef(VM* vm, const Value& value)
{
    u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (value.type & 0x08000000u)
        ++value.object->refs;
    ReplaceSlot(slot, value);
}
static FORCEINLINE void Pop(VM* vm, size_t count)
{
    do
    {
        u32 index = vm->top - 1;
        vm->top = index;
        Value& slot = vm->stack[index];
        u32 type = slot.type & 0x08000000u;
        slot.tag = 0x1000001;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)))
        {
            RefCounted* old = slot.object;
            slot.object = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
            slot.object = nullptr;
    } while (--count);
}
}
using namespace ClientScriptTraceList;

extern "C" __declspec(dllexport) void* KeepClientTraceCast(VM* vm, const Value* value, const SQTypeTag* tag)
{
    return CastType(vm, value, tag);
}

// @decomp va=0x1408b4b00 symbol=AddIgnoredEntities_1408B4B00 status=cleaned name=AddIgnoredEntities subsys=client_entities
extern "C" DECOMP_NOINLINE bool AddIgnoredEntities_1408B4B00(VM* vm, int index, Filter* filter)
{
    u32 top = vm->top;
    Value* stack = vm->stack;
    const Value& array = index >= 0 ? (vm->args - 1)[index] : stack[top + index];
    u64 address;
    _addcarry_u64(0, u64(top) * sizeof(Value), reinterpret_cast<u64>(stack), &address);
    Value& dest = *reinterpret_cast<Value*>(address);
    vm->top = top + 1;
    if (array.type & 0x08000000u)
        ++array.object->refs;
    ReplaceSlot(dest, array);
    PushRef(vm, g_null_142348B20);
    while (Next_141065D70(vm) >= 0)
    {
        Value arg = vm->stack[vm->top - 1];
        void* entity = CastType(vm, &arg, &g_entityTag_141F30CF0);
        if (!entity)
            return false;
        s64 pos = filter->ignored.count;
        AddToTail_1408FE730(&filter->ignored);
        filter->ignored.data[pos] = entity;
        Pop(vm, 2);
    }
    Pop(vm, 2);
    return true;
}
