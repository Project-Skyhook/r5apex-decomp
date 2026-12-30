#include "vscript/script_reference_flag.h"
#include "tier0/platform.h"

namespace
{
struct ScriptReference
{
    void** vtable;
    unsigned references;

    void Release()
    {
        if (--references == 0)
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
        if (value.type & 0x08000000)
            ++value.reference->references;
        if (type & 0x08000000)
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
        const ScriptNumeric::ReferenceFlag referenceFlag(type);
        type = 0x1000001;
        reserved = 0;
        if (referenceFlag)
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

struct ScriptStack
{
    byte pad00[0x60];
    struct SharedState* shared;
    byte gap68[0x10];
    unsigned top;
    char pad7c[0xc];
    ScriptValue* values;
};
struct ClientScriptVM
{
    void** vtable;
    ScriptStack* stack;
};

extern "C" ClientScriptVM* g_ClientVM_14D4151F0;
extern "C" ScriptValue g_NullContext_142348B20;
extern "C" void CallScript_141055F90(ClientScriptVM*, int, int);

struct SharedState
{
    byte pad[0x4048];
    void* strings;
    byte gap[0x4250 - 0x4050];
    ScriptStack* root;
};
struct StringObject : ScriptReference
{
    byte pad[0x28 - sizeof(ScriptReference)];
    SharedState* shared;
};
extern "C" ScriptValue* g_UICallback_1417226A8;
extern "C" ScriptValue* g_GameCallback_141720548;
extern "C" ClientScriptVM* g_UIVM_14D4D9700;
extern "C" void PushText_141061A50(ScriptStack*, const char*, int);
extern "C" StringObject* MakeString_140B34C60(void*, const char*, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);

static FORCEINLINE SharedState* GetShared(ScriptStack* stack)
{
    return stack->shared;
}

static FORCEINLINE void DispatchId(const char* text, u64 id, ScriptValue* callback, ClientScriptVM*& vm)
{
    if (!callback)
        return;
    char buffer[32];
    Format_14047CBE0(buffer, sizeof(buffer), "%llu", id);

    ScriptStack* stack = GetShared(vm->stack)->root;
    ScriptValue value = *callback;
    const auto referenceFlag = value.type & 0x08000000;
    if (referenceFlag)
        ++value.reference->references;
    unsigned index = stack->top++;
    stack->values[index].Assign(value);
    if (referenceFlag)
        value.reference->Release();

    unsigned next = stack->top;
    stack->top = next + 1;
    stack->values[next].Assign(g_NullContext_142348B20);
    PushText_141061A50(stack, text, -1);

    SharedState* shared = GetShared(stack);
    StringObject* obj = MakeString_140B34C60(shared->strings, buffer, -1);
    obj->shared = shared;
    value.reference = obj;
    value.type = 0x8000010;
    value.reserved = 0;
    ++value.reference->references;
    unsigned pos = stack->top;
    stack->top = pos + 1;
    stack->values[pos].Assign(value);
    obj->Release();

    CallScript_141055F90(vm, 3, 0);
    unsigned last = stack->top - 1;
    stack->top = last;
    stack->values[last].Clear();
}

// @decomp va=0x1407722d0 symbol=DispatchUIId_1407722D0 status=cleaned name=DispatchUIId subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchUIId_1407722D0(const char* text, u64 id)
{
    DispatchId(text, id, g_UICallback_1417226A8, g_UIVM_14D4D9700);
}

// @decomp va=0x14078b460 symbol=DispatchGameId_14078B460 status=cleaned name=DispatchGameId subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchGameId_14078B460(const char* text, u64 id)
{
    DispatchId(text, id, g_GameCallback_141720548, g_ClientVM_14D4151F0);
}
}
