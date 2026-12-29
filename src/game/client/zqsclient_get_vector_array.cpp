#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct Vec { float x,y,z; };
struct VectorList
{
    Vec* data;
    byte pad[0x10];
    int count;
};
extern "C"
{
    extern Value g_Null_142348B20;
    int Next_141065D70(VM*);
    const Vec* GetVector_141063A40(VM*, int);
    void AddToTail_140223740(VectorList*,int);
    void Warning_1408DDB70(const char*);
}
static FORCEINLINE void PushCounted(VM* vm,Value* stack,u32 index,const Value& value)
{
    auto& slot = stack[index];
    vm->top = index + 1;
    if (value.type & 0x08000000u)
        ++value.object->refs;
    ReplaceSlot(slot,value);
}
static FORCEINLINE void Pop(VM* vm)
{
    const u32 index = vm->top - 1;
    vm->top = index;
    auto& slot = vm->stack[index];
    const auto type = slot.type;
    slot.tag = 0x01000001;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x08000000u)))
    {
        auto* old = slot.object;
        slot.object = nullptr;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = nullptr;
}
}

// @decomp va=0x1408b6a20 symbol=GetVectorArray_1408B6A20 status=matched name=GetVectorArray subsys=client_entities
extern "C" void GetVectorArray_1408B6A20(VM* vm,int index,VectorList* out)
{
    out->count = 0;
    const auto top = vm->top;
    auto* stack = vm->stack;
    const Value* value;
    if (index >= 0)
    {
        const auto* args = vm->args-1;
        value = &args[index];
    }
    else
        value = &stack[top+index];
    PushCounted(vm,stack,top,*value);
    const u32 next = _mm_cvtsi128_si32(_mm_cvtsi32_si128(vm->top));
    auto& nextSlot = vm->stack[next];
    ++vm->top;
    if (g_Null_142348B20.type & 0x08000000u)
        ++g_Null_142348B20.object->refs;
    ReplaceSlot(nextSlot,g_Null_142348B20);
    const s64 popCount = 2;
    while (Next_141065D70(vm) >= 0)
    {
        const auto* vector = GetVector_141063A40(vm,-1);
        if (!vector)
        {
            Warning_1408DDB70("GetVectorArray: Invalid vector");
            return;
        }
        const auto tail = out->count;
        AddToTail_140223740(out,1);
        out->data[tail] = *vector;
        for (s64 i=popCount; i; --i)
            Pop(vm);
    }
    for (s64 i=popCount; i; --i)
        Pop(vm);
}
