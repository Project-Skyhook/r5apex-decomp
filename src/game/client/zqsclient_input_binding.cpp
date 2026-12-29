#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct InputArrays
{
    bool* initialized;
    VM* vm;
    const Value* table;
};

struct InputBinding
{
    int index;
    byte reserved[0x15];
    bool alternate;
};

extern "C"
{
    extern Value g_NullValue_142348B20;
    void SQ_NewArray_141062040(VM*, int);
    void SQ_ArrayAppend_1410621F0(VM*, int);
}

static FORCEINLINE void AddReference(const Value& value)
{
    if (value.type & 0x08000000)
        ++value.object->refs;
}

static FORCEINLINE void PushCopy(VM* vm, const Value& value)
{
    const u32 index = vm->top;
    vm->top = index + 1;
    auto& dest = vm->stack[index];
    AddReference(value);
    ReplaceSlot(dest, value);
}
}

// @decomp va=0x14071f040 symbol=AppendInputBinding_14071F040 status=matched name=AppendInputBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void AppendInputBinding_14071F040(InputArrays* arrays, InputBinding* binding, bool alternate)
{
    if (!*arrays->initialized)
    {
        *arrays->initialized = true;
        auto* vm = arrays->vm;
        const Value table = *arrays->table;
        AddReference(table);
        PushCopy(vm, table);
        if (table.type & 0x08000000)
        {
            auto* object = table.object;
            _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
            if (!object->refs)
                object->Release();
        }
        PushCopy(arrays->vm, g_NullValue_142348B20);
        SQ_NewArray_141062040(arrays->vm, 0);
        SQ_NewArray_141062040(arrays->vm, 0);
    }
    binding->alternate = alternate;
    VM* vm = arrays->vm;
    Value index;
    _addcarry_u64(0, 0, 0, reinterpret_cast<u64*>(&index.object));
    const int value = binding->index;
    index.integer = value;
    index.tag = 0x5000002;
    PushValue(vm, index);
    u32 arrayIndex;
    _addcarry_u32(0, int(alternate) ^ 1, -3u, &arrayIndex);
    SQ_ArrayAppend_1410621F0(arrays->vm, static_cast<int>(arrayIndex));
}

