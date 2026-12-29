// Squirrel script callback dispatcher pushing a single string argument.
#include "tier0/platform.h"
#include <intrin.h>

namespace SqDispatchStr
{
struct ScriptReference
{
    void** vtable;
    unsigned references;
    void Release()
    {
        if (!(references += -1))
            reinterpret_cast<void (*)(ScriptReference*)>(vtable[1])(this);
    }
};

struct ScriptValue
{
    unsigned type;
    unsigned reserved;
    ScriptReference* reference;
    void Assign(const ScriptValue& value)
    {
        if (value.type & 0x8000000)
            ++value.reference->references;
        if (type & 0x8000000)
        {
            ScriptReference* previous = reference;
            *this = value;
            previous->Release();
        }
        else
        {
            *this = value;
        }
    }
    void Clear()
    {
        const auto previousType = type;
        type = 0x1000001;
        reserved = 0;
        const unsigned referenceFlag = previousType & 0x8000000;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(referenceFlag)) != 0)
        {
            ScriptReference* previous = reference;
            reference = nullptr;
            previous->Release();
        }
        else
        {
            reference = nullptr;
        }
    }
};

struct ScriptSharedState
{
    char pad00[0x4250];
    struct ScriptStack* root;
};

struct ScriptStack
{
    char pad00[0x60];
    ScriptSharedState* shared;
    char pad68[0x10];
    unsigned int top;
    char pad7c[0xc];
    ScriptValue* values;
};

struct ScriptVM
{
    void** vtable;
    ScriptStack* stack;
};

extern "C" ScriptVM* g_ScriptVM_14D4D9700;
extern "C" ScriptValue* g_Callback_141722768;
extern "C" ScriptValue g_NullContext_142348B20;
extern "C" void sq_pushstring_141061A50(ScriptStack*, const char*, int);
extern "C" void CallScript_141055F90(ScriptVM*, int, int);
}
using namespace SqDispatchStr;

// @decomp va=0x140772150 symbol=DispatchScriptCallbackStr_140772150 status=cleaned name=sub_140772150 subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchScriptCallbackStr_140772150(const char* text)
{
    if (!g_Callback_141722768)
        return;

    ScriptStack* stack = g_ScriptVM_14D4D9700->stack->shared->root;
    ScriptValue value = *g_Callback_141722768;
    const auto referenceFlag = value.type & 0x8000000;
    if (referenceFlag)
        ++value.reference->references;

    const unsigned callbackIndex = stack->top++;
    stack->values[callbackIndex].Assign(value);
    if (referenceFlag)
        value.reference->Release();

    const auto index = stack->top;
    stack->top = index + 1;
    ScriptValue* slot = &stack->values[index];
    slot->Assign(g_NullContext_142348B20);
    sq_pushstring_141061A50(stack, text, -1);
    CallScript_141055F90(g_ScriptVM_14D4D9700, 2, 0);
    const unsigned finalIndex = stack->top - 1;
    stack->top = finalIndex;
    stack->values[finalIndex].Clear();
}
