// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct ScriptContext
{
    void* methods;
    VM* vm;
};

struct InputCode
{
    int code;
    char name[32];
};

extern "C"
{
    extern s32 g_ButtonIndex_168590E90[310];
    extern const InputCode g_ButtonNames_141720780[139];
    extern const InputCode g_AnalogNames_1417206A0[6];
    void PushString_141061A50(VM*, const char*, int);
    void AddSlot_141064250(VM*, int);
}

static FORCEINLINE void AddInputCode(VM* vm, Value& number, const char* name, int index)
{
    PushString_141061A50(vm, name, -1);
    const u32 top = vm->top;
    number.object = nullptr;
    number.integer = index;
    vm->top = top + 1;
    ReplaceSlot(vm->stack[top], number);
    AddSlot_141064250(vm, -3);
}
}

// @decomp va=0x140783060 symbol=RegisterInputCodeConstants_140783060 status=cleaned name=RegisterInputCodeConstants subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterInputCodeConstants_140783060(ScriptContext* script)
{
    auto* vm = script->vm;
    const u32 top = vm->top;
    const auto& constants = *reinterpret_cast<const Value*>(reinterpret_cast<const byte*>(vm->shared) + 0x40e8);
    vm->top = top + 1;
    auto& slot = vm->stack[top];
    if (constants.type & 0x08000000)
        ++constants.object->refs;
    ReplaceSlot(slot, constants);

    auto* output = reinterpret_cast<volatile u64*>(g_ButtonIndex_168590E90);
    for (size_t remaining = 19; remaining; --remaining)
    {
        output[0] = ~0ull;
        output[1] = ~0ull;
        output[2] = ~0ull;
        output += 8;
        output[-5] = ~0ull;
        output[-4] = ~0ull;
        output[-3] = ~0ull;
        output[-2] = ~0ull;
        output[-1] = ~0ull;
    }
    output[0] = ~0ull;
    output[1] = ~0ull;
    output[2] = ~0ull;
    Value number;
    number.tag = 0x5000002;
    for (int i = 0; i < 139; ++i)
    {
        const InputCode& input = g_ButtonNames_141720780[i];
        g_ButtonIndex_168590E90[input.code] = i;
        AddInputCode(vm, number, input.name, i);
    }
    int analog = 0;
    number.tag = 0x5000002;
    const InputCode* input = g_AnalogNames_1417206A0;
    do
    {
        AddInputCode(vm, number, input->name, analog);
        ++analog;
        ++input;
    } while (analog < 6);

    const u32 newTop = vm->top - 1;
    const u64 offset = newTop;
    _WriteBarrier();
    vm->top = newTop;
    auto& old = vm->stack[offset];
    const u32 type = old.type;
    old.tag = 0x1000001;
    const u32 refType = type & 0x08000000;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(refType)))
    {
        auto* object = old.object;
        old.object = nullptr;
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
    else
        old.object = nullptr;
    return 0;
}

