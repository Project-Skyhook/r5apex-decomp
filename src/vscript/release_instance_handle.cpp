#include "vscript/script_reference_flag.h"
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;

struct Script
{
    void* methods;
    VM* vm;
};

extern "C" int NullReleaseCount_169924FFC;
extern "C" void RaiseError_1410651E0(VM*, const char*);
extern "C" void ReleaseShared_140B34440(void*, Value*);
extern "C" void Free_14117FCF0(void*, size_t);

static FORCEINLINE void PushOwnedCopy(VM* vm, const Value& source)
{
    Value copy = source;
    auto* object = copy.object;
    const u32 refs = copy.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 top = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(top) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    if (refs)
        ++object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), copy);
    if (refs && --object->refs == 0)
        object->Release();
}
}

// @decomp va=0x1410567b0 symbol=ReleaseScriptInstance_1410567B0 status=cleaned name=ReleaseInstanceHandle subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void ReleaseScriptInstance_1410567B0(Script* script, Value* handle)
{
    if (!handle)
    {
        const int count = NullReleaseCount_169924FFC;
        if (count < 1)
            NullReleaseCount_169924FFC = count + 1;
        return;
    }

    PushOwnedCopy(script->vm, *handle);
    VM* vm = script->vm;
    const Value& instance = vm->stack[vm->top - 1];
    if (!(instance.type & 0x408000))
        RaiseError_1410651E0(vm, "the object is not a class instance");
    else
        reinterpret_cast<void**>(instance.object)[0x50 / sizeof(void*)] = nullptr;

    vm = script->vm;
    const u32 top = vm->top;
    const auto base = *reinterpret_cast<const u32*>(vm->pad + 0x54);
    if (static_cast<s32>(top - base) >= 1)
    {
        const Value& topValue = vm->stack[top - 1];
        switch (topValue.type)
        {
        case 0x08004000:
            reinterpret_cast<void**>(topValue.object)[0xc0 / sizeof(void*)] = nullptr;
            break;
        case 0x0a000080:
            reinterpret_cast<void**>(topValue.object)[0x50 / sizeof(void*)] = nullptr;
            break;
        case 0x0a008000:
        case 0x0a400000:
            reinterpret_cast<void**>(topValue.object)[0x58 / sizeof(void*)] = nullptr;
            break;
        }
    }

    vm = script->vm;
    const u32 last = vm->top - 1;
    vm->top = last;
    Value& slot = vm->stack[last];
    const ScriptNumeric::ReferenceFlag refs(slot.type);
    slot.tag = 0x1000001;
    if (refs)
    {
        RefCounted* previous = slot.object;
        slot.object = nullptr;
        if (--previous->refs == 0)
            previous->Release();
    }
    else
    {
        slot.object = nullptr;
    }

    if (handle->type & 0x08000000)
        ReleaseShared_140B34440(script->vm->shared->pad + 0x4050, handle);
    Free_14117FCF0(handle, sizeof(Value));
}
