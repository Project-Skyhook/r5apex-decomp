#pragma once
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace ScriptNumeric
{
struct RefCounted
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Value
{
    union { u64 tag; u32 type; };
    union
    {
        RefCounted* object;
        s32 integer;
        f32 number;
    };
};

struct SharedState
{
    u8 pad[0x4428];
    void* errorHandler;
    u8 reserved[8];
    int hasError;
};

struct VM
{
    u8 pad[0x60];
    SharedState* shared;
    u8 reserved[0x10];
    u32 top;
    u8 gap[0xc];
    Value* stack;
};

extern "C" bool SQ_GetReceiver_1410586E0(VM*, void**);
extern "C" void SQ_HandleError_141055B50(void*, VM*);

static_assert(sizeof(Value) == 16, "Squirrel stack slot size");

// Replace the stack slot before releasing its old reference. Release may
// re-enter the VM, so it must see the updated value and stack top.
static FORCEINLINE int Push(VM* vm, const Value& result)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (slot.type & 0x08000000)
    {
        RefCounted* old = slot.object;
        slot = result;
        // Add -1 modulo 2^32 to decrement the reference count.
        _addcarry_u32(0, old->refs, 0xffffffffu, &old->refs);
        if (!old->refs)
            old->Release();
    }
    else
    {
        slot = result;
    }

    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

template<class Getter>
static FORCEINLINE int GetFloat(VM* vm, Getter read)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;

    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = read(entity);
    return Push(vm, result);
}

template<class Getter>
static FORCEINLINE int GetInt(VM* vm, Getter read)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;

    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = read(entity);
    return Push(vm, result);
}
}
