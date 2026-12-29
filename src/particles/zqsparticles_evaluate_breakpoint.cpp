// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Debugger;
struct Reference
{
    struct Methods
    {
        void* reserved;
        void (*Release)(Reference*);
    }* methods;
    unsigned count;
};
struct Value
{
    int type;
    unsigned reserved;
    union
    {
        Reference* ref;
        float decimal;
        int integer;
    };
};
struct VM
{
    byte pad[0x60];
    byte* shared;
    byte pad68[0x10];
    unsigned top;
    byte pad7c[0xc];
    Value* stack;
    byte pad90[0x50];
    Value root;
};
extern "C" const char g_Evaluate_1414D5C58[];
extern "C" const char g_Signature_1414D5C70[];
extern "C" void Begin_140B25360(Debugger*, VM*, Value*);
extern "C" void End_140B25430(Debugger*, VM*, Value*);
extern "C" bool Find_140B24F50(Debugger*, const char*, Value*, const char*);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void RemoveRef_140B34440(byte*, Value*);
extern "C" int Call_141065280(VM*, int, int, int);

static FORCEINLINE void Release(Reference* ref)
{
    if (--ref->count == 0)
        ref->methods->Release(ref);
}

static FORCEINLINE void Push(VM* vm, const Value& value)
{
    unsigned top = vm->top;
    unsigned index;
    _addcarry_u32(0, top, 0, &index);
    Value& slot = vm->stack[index];
    vm->top = top + 1;
    if (value.type & 0x8000000)
        ++value.ref->count;
    if (slot.type & 0x8000000)
    {
        auto* ref = slot.ref;
        slot = value;
        Release(ref);
    }
    else
        slot = value;
}

static FORCEINLINE void PushClosure(VM* vm, const Value& value, int referenced, Reference* oldRef)
{
    unsigned top = vm->top;
    vm->top = top + 1;
    unsigned index;
    _addcarry_u32(0, top, 0, &index);
    Value& slot = vm->stack[index];
    if (referenced)
        ++oldRef->count;
    if (slot.type & 0x8000000)
    {
        auto* ref = slot.ref;
        slot = value;
        Release(ref);
    }
    else
        slot = value;
}

static FORCEINLINE void Pop(VM* vm)
{
    unsigned top = vm->top - 1;
    vm->top = top;
    Value& slot = vm->stack[u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(top)))];
    int type = slot.type;
    slot.type = 0x1000001;
    slot.reserved = 0;
    type &= 0x8000000;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)))
    {
        auto* ref = slot.ref;
        slot.ref = nullptr;
        Release(ref);
    }
    else
        slot.ref = nullptr;
}
}

// @decomp va=0x140b259d0 symbol=EvaluateBreakpointCondition_140B259D0 status=cleaned name=SQDbgServer::EvaluateBreakpointCondition subsys=particles
extern "C" DECOMP_NOINLINE bool EvaluateBreakpointCondition_140B259D0(Debugger* debugger, VM* vm, const char* condition)
{
    Value previous;
    Begin_140B25360(debugger, vm, &previous);
    Value closure;
    if (!Find_140B24F50(debugger, g_Evaluate_1414D5C58, &closure, g_Signature_1414D5C70))
    {
        End_140B25430(debugger, vm, &previous);
        return false;
    }

    Push(vm, vm->root);
    int referenced = closure.type & 0x8000000;
    Reference* ref = closure.ref;
    if (referenced)
        ++ref->count;
    PushClosure(vm, closure, referenced, ref);
    if (referenced)
        Release(ref);
    Push(vm, vm->root);
    PushString_141061A50(vm, condition, -1);
    if (referenced)
        RemoveRef_140B34440(vm->shared + 0x4050, &closure);
    if (Call_141065280(vm, 2, 1, 1) >= 0)
    {
        closure = vm->stack[vm->top - 1];
        for (size_t remaining = 3; remaining; --remaining)
            Pop(vm);
        End_140B25430(debugger, vm, &previous);
        switch (closure.type)
        {
        case 0x1000001:
            return false;
        case 0x1000008:
        case 0x5000002:
            return closure.integer != 0;
        case 0x5000004:
            return closure.decimal != 0.0f;
        default:
            return true;
        }
    }
    End_140B25430(debugger, vm, &previous);
    Pop(vm);
    return false;
}

