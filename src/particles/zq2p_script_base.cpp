// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace SQBaseLibrary
{
struct RefCounted
{
    virtual ~RefCounted() {}
    virtual void Release() = 0;
    u32 m_uiRef;
    void* m_pWeakRef;
};

struct SQString : RefCounted
{
    byte reserved[0x10];
    void* state;
};
struct SQSharedState
{
    byte reserved[0x4048];
    void* strings;
};

struct SQObject
{
    u32 _type;
    u32 _pad;
    RefCounted* _unVal;
};

struct SQObjectPtr : SQObject
{
    FORCEINLINE SQObjectPtr(int val) : SQObject{0x5000002, 0, nullptr}
    {
        *reinterpret_cast<int*>(&_unVal) = val;
    }
    FORCEINLINE SQObjectPtr(SQString* s) : SQObject{0x8000010, 0, s}
    {
        _unVal->m_uiRef++;
    }
    FORCEINLINE ~SQObjectPtr()
    {
        if ((_type & 0x8000000u) && --_unVal->m_uiRef == 0)
            _unVal->Release();
    }
    FORCEINLINE SQObjectPtr& operator=(const SQObjectPtr& o)
    {
        if (o._type & 0x8000000u)
            o._unVal->m_uiRef++;
        if (_type & 0x8000000u)
        {
            RefCounted* old = _unVal;
            *static_cast<SQObject*>(this) = o;
            if (--old->m_uiRef == 0)
                old->Release();
        }
        else
            *static_cast<SQObject*>(this) = o;
        return *this;
    }
};

struct VM
{
    byte reserved[0x60];
    SQSharedState* shared;
    byte reserved68[0x10];
    u32 top;
    byte reserved7C[0xc];
    SQObjectPtr* stack;
    byte reserved90[0x50];
    SQObjectPtr root;

    FORCEINLINE void Push(const SQObjectPtr& value)
    {
        u32 index = top++;
        stack[index] = value;
    }
};

struct Registration
{
    const char* name;
    void* function;
    const char* types;
    int args;
    bool variadic;
    int result;
};

extern "C" Registration g_BaseFunctions_141724610[];
extern "C" SQString* InternScriptString_140B34C60(void*, const char*, int);
extern "C" void SQ_PushString(VM*, const char*, int);
extern "C" void RegisterClosure(VM*, const char*, void*, bool, void*);
extern "C" {
static DECOMP_NOINLINE void Miles_RegisterNative_141062AE0(VM* vm, const char* name, void* function, int, bool flag, void* context, int)
{
    RegisterClosure(vm, name, function, flag, context);
}
}
extern "C" __declspec(dllexport) void KeepNativeRegistration(VM* vm, const char* name, void* function, bool flag, void* context)
{
    Miles_RegisterNative_141062AE0(vm, name, function, 0, flag, context, 0);
}

extern "C" int Miles_BindClosureType_1410627F0(VM*, u32, const char*, int, bool, const char*);
extern "C" void NewSlot_141064250(VM*, int);

static FORCEINLINE SQString* MakeString(SQSharedState* state, const char* text)
{
    auto* value = InternScriptString_140B34C60(state->strings, text, -1);
    value->state = state;
    return value;
}

// @decomp va=0x140b1ee40 symbol=RegisterScriptBase_140B1EE40 status=cleaned name=RegisterScriptBase subsys=particles
extern "C" DECOMP_NOINLINE void RegisterScriptBase_140B1EE40(VM* vm)
{
    vm->Push(vm->root);
    for (int i = 0; const char* name = g_BaseFunctions_141724610[i].name; ++i)
    {
        Registration& entry = g_BaseFunctions_141724610[i];
        SQ_PushString(vm, name, -1);
        Miles_RegisterNative_141062AE0(vm, entry.name, g_BaseFunctions_141724610[i].function, 0, false, nullptr, 0);
        Miles_BindClosureType_1410627F0(vm, g_BaseFunctions_141724610[i].result,
            g_BaseFunctions_141724610[i].types, g_BaseFunctions_141724610[i].args,
            g_BaseFunctions_141724610[i].variadic, nullptr);
        NewSlot_141064250(vm, -3);
    }

    vm->Push(MakeString(vm->shared, "_version_"));
    vm->Push(MakeString(vm->shared, "Squirrel 2.2.3 stable"));
    NewSlot_141064250(vm, -3);
    vm->Push(MakeString(vm->shared, "_charsize_"));
    vm->Push(1);
    NewSlot_141064250(vm, -3);
    vm->Push(MakeString(vm->shared, "_intsize_"));
    vm->Push(4);
    NewSlot_141064250(vm, -3);
    vm->Push(MakeString(vm->shared, "_floatsize_"));
    vm->Push(4);
    NewSlot_141064250(vm, -3);

    u32 pos = vm->top - 1;
    vm->top = pos;
    auto& last = vm->stack[pos];
    u32 oldType = last._type;
    last._type = 0x1000001;
    last._pad = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(oldType & 0x8000000)))
    {
        RefCounted* old = last._unVal;
        last._unVal = nullptr;
        if (--old->m_uiRef == 0)
            old->Release();
    }
    else
        last._unVal = nullptr;
}
}
