#include <intrin.h>
struct ScriptReference {
    void **vtable;
    unsigned references;
    void Release() {
        if (!(references += -1))
            reinterpret_cast<void (*)(ScriptReference *)>(vtable[1])(this);
    }
};

struct ScriptValue {
    unsigned type;
    unsigned reserved;
    ScriptReference *reference;
    void Assign(const ScriptValue &value) {
        if (value.type & 0x8000000)
            ++value.reference->references;
        if (type & 0x8000000) {
            ScriptReference *previous = reference;
            *this = value;
            previous->Release();
        } else {
            *this = value;
        }
    }
    void Clear() {
        const auto previousType = type;
        type = 0x1000001;
        reserved = 0;
        const unsigned referenceFlag = previousType & 0x8000000;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(referenceFlag)) != 0) {
            ScriptReference *previous = reference;
            reference = nullptr;
            previous->Release();
        } else {
            reference = nullptr;
        }
    }
};

struct ScriptStack {
    char pad00[0x78];
    unsigned int top;
    char pad7c[0xc];
    ScriptValue *values;
};
struct ClientScriptVM {
    void **vtable;
    ScriptStack *stack;
};

extern "C" void ***g_ClientEngine_14D415040;
extern "C" ClientScriptVM *g_ClientVM_14D4151F0;
extern "C" ScriptValue *g_ClientCallback_1417204A8;
extern "C" ScriptValue g_NullContext_142348B20;
extern "C" void PushCallbackArgument_1408CAD90(ScriptStack *, void *);
extern "C" void CallScript_141055F90(ClientScriptVM *, int, int);

// @decomp va=0x1408cb0f0 symbol=DispatchClientCallback status=cleaned name=DispatchClientCallback subsys=client_entities
extern "C" void DispatchClientCallback(void *context) {
    auto engine = g_ClientEngine_14D415040;
    if (!reinterpret_cast<bool (*)(void *)>((*engine)[0xd4])(engine))
        return;

    const ScriptValue *callback = g_ClientCallback_1417204A8;
    ClientScriptVM *vm = g_ClientVM_14D4151F0;
    if (!callback)
        return;

    ScriptValue value = *callback;
    ScriptStack *stack = vm->stack;
    const auto referenceFlag = value.type & 0x8000000;
    if (referenceFlag)
        ++value.reference->references;

    const unsigned callbackIndex = stack->top++;
    stack->values[callbackIndex].Assign(value);
    if (referenceFlag)
        value.reference->Release();

    const auto index = stack->top;
    stack->top = index + 1;
    ScriptValue *slot = &stack->values[index];
    slot->Assign(g_NullContext_142348B20);
    PushCallbackArgument_1408CAD90(stack, context);
    CallScript_141055F90(vm, 2, 0);
    const unsigned finalIndex = stack->top - 1;
    stack->top = finalIndex;
    stack->values[finalIndex].Clear();
}
