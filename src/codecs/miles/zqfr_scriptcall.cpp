// Call a script function with an optional receiver and output variant.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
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

static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = reinterpret_cast<volatile VM*>(vm)->top - 1;
    vm->top = index;
    u64 address;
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

struct Variant { byte data[14]; u16 type; };
struct ScriptState { byte pad[0xa78]; bool active; };
struct Script { void* table; VM* vm; ScriptState* state; Value error; byte gap[12]; int depth, mode; };
extern "C" void Prepare_1410555A0(Script*);
extern "C" void PushRaw_141065150(VM*, const Value&);
extern "C" void PushArg_141059660(Script*, Variant*);
extern "C" void SQ_PushActiveContext_M(Script*);
extern "C" int Call_141065280(VM*, int, int, int);
extern "C" int MainThread_14171BC84, CurrentThread_1641E443C;
extern "C" int Deferred_14D4EE8BC, Active_14D4EE8B8;
extern "C" void ToVariant_1410598C0(const Value&, Variant*);
extern "C" bool Error_141055B50(Script*, VM*);
}

// @decomp va=0x141055bf0 symbol=ScriptCall_141055BF0 status=cleaned name=ScriptCall subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int ScriptCall_141055BF0(Script* script, Value* function, Variant* args, int count, Variant* output, Value* receiver)
{
    receiver = (Value*)_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(receiver)));
    if (script->state && !script->state->active)
        Prepare_1410555A0(script);
    if (function && script->error.type == 0x1000001)
    {
        PushObject(script->vm, *function);
        // The receiver and return value can share the same aligned slot.
        __declspec(align(16)) Value temp;
        if (receiver)
        {
            if ((receiver->object == (RefCounted*)-1 && receiver->type == ~0u && reinterpret_cast<u32*>(receiver)[1] == ~0u)
                || (receiver->type != 0xa000020 && receiver->type != 0xa008000))
            {
                Pop(script->vm);
                return -1;
            }
            temp = *receiver;
            PushRaw_141065150(script->vm, temp);
        }
        else
        {
            VM* vm = script->vm;
            const Value& root = *reinterpret_cast<Value*>(reinterpret_cast<byte*>(vm) + 0xe0);
            u32 i = vm->top++;
            Value& slot = vm->stack[i];
            if (root.type & 0x08000000)
                ++root.object->refs;
            ReplaceSlot(slot, root);
        }
        for (int i = 0; i < count; ++i)
        {
            PushArg_141059660(script, args);
            ++args;
        }
        SQ_PushActiveContext_M(script);
        int status = Call_141065280(script->vm, count + 1, output != nullptr, 1);
        int* depth;
        if (!script->mode && MainThread_14171BC84 != -1 && MainThread_14171BC84 != CurrentThread_1641E443C)
            depth = &Deferred_14D4EE8BC;
        else
            depth = &Active_14D4EE8B8;
        --*depth;
        --script->depth;
        VM* vm = script->vm;
        if (status >= 0)
        {
            if (output)
            {
                temp = vm->stack[reinterpret_cast<volatile VM*>(vm)->top - 1];
                ToVariant_1410598C0(temp, output);
                vm = script->vm;
                for (size_t remaining = 2; remaining; --remaining)
                    Pop(vm);
            }
            else
                Pop(vm);
            return Error_141055B50(script, script->vm) ? -1 : 0;
        }
        Pop(vm);
    }
    if (output)
        output->type = 0;
    return -1;
}
