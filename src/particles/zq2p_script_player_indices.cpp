#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct Entity
{
    struct
    {
        void* pad[93];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
};
extern "C" Value g_NullValue_142348B20;
extern "C" byte g_EntityType_1423A29D0;
extern "C" int GetNext_141065D70(VM*);
extern "C" Entity* SQUserData_CastType(u64, const Value*, const byte*);
extern "C" void DevWarning_8ddb70(const char*, ...);

static FORCEINLINE void PushCounted(VM* vm, Value* stack, u32 index, const Value& value)
{
    u32 slotIndex;
    _addcarry_u32(0, index, 0, &slotIndex);
    auto& slot = stack[slotIndex];
    vm->top = index + 1;
    if (value.type & 0x08000000u)
        ++value.object->refs;
    ReplaceSlot(slot, value);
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

// @decomp va=0x140bb6350 symbol=ReadScriptPlayerIndices_140BB6350 status=cleaned name=ReadScriptPlayerIndices subsys=particles
extern "C" DECOMP_NOINLINE int ReadScriptPlayerIndices_140BB6350(VM* vm, void*, short* output)
{
    PushCounted(vm, vm->stack, vm->top, vm->args[1]);
    PushCounted(vm, vm->stack, vm->top, g_NullValue_142348B20);
    int count = 0;
    while (GetNext_141065D70(vm) >= 0)
    {
        const u64 index = static_cast<u32>(vm->top - 1) * 2ull;
        const Value value = reinterpret_cast<const Value*>(
            reinterpret_cast<const byte*>(vm->stack) + index * sizeof(u64))[0];
        auto* entity = SQUserData_CastType(index, &value, &g_EntityType_1423A29D0);
        if (!entity)
        {
            DevWarning_8ddb70("entity in list is not a valid entity");
            break;
        }
        if (!entity->methods->IsPlayer(entity))
        {
            const short index = entity->index;
            DevWarning_8ddb70("entNum %i is not a player", index != -1 ? index : 0);
            break;
        }
        _ReadBarrier();
        const short indexValue = entity->index;
        ++count;
        *output++ = indexValue;
        for (s64 i = 2; i; --i)
            Pop(vm);
    }
    for (s64 i = 2; i; --i)
        Pop(vm);
    return count;
}
