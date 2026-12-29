// Dispatch and clear a script callback list.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

namespace
{
extern "C" void Unlink_140B34440(void*, Value*);
static FORCEINLINE void PushObject(VM* vm, const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot, tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}

template<bool inner = false>
static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = vm->top - 1;
    vm->top = index;
    u64 address;
    if (inner)
        address = u64(&vm->stack[index]);
    else
        _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}

}

struct Callbacks { byte pad[0x60]; Value list; };
extern "C" int Next_141065D70(VM*);
extern "C" bool Call_1410A2540(VM*, Value&, int, u32, Value&, int, u32);
extern "C" const Value Empty_14131FFC0;

// @decomp va=0x14104bae0 symbol=DispatchCallbacks_14104BAE0 status=cleaned name=DispatchCallbacks subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void DispatchCallbacks_14104BAE0(VM* vm, void** current, Callbacks* callbacks)
{
    Value& list = callbacks->list;
    if (list.type == 0x1000001)
        return;
    void* saved = *current;
    *current = nullptr;
    PushObject(vm, list);
    if (list.type & 0x8000000)
        Unlink_140B34440(reinterpret_cast<byte*>(vm->shared) + 0x4050, &list);
    list = Empty_14131FFC0;
    PushNull(vm);
    while (Next_141065D70(vm) >= 0)
    {
        const Value& root = *reinterpret_cast<Value*>(reinterpret_cast<byte*>(vm) + 0xe0);
        u32 i = vm->top++;
        Value& slot = vm->stack[i];
        if (root.type & 0x08000000)
            ++root.object->refs;
        ReplaceSlot(slot, root);
        Value result;
        result.tag = 0x1000001;
        result.object = nullptr;
        Value& fn = vm->stack[vm->top - 2];
        if (fn.type == 0x1000001 ||
            !Call_1410A2540(vm, fn, 1, vm->top - 1, result, 1, fn.type) ||
            !*reinterpret_cast<int*>(reinterpret_cast<byte*>(vm) + 0x134))
            Pop(vm);
        if ((result.type & 0x8000000) && !--result.object->refs)
            result.object->Release();
        // Drop the current key and callback.
        for (size_t count = 2; count; --count)
            Pop<true>(vm);
    }
    // Drop the list and iterator.
    for (size_t count = 2; count; --count)
        Pop(vm);
    *current = saved;
}
