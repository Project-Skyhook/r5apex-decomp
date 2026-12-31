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
    union { u64 tag; u32 type; float tagLane; };
    union
    {
        RefCounted* object;
        const char* stringObject;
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
    u8 pad[0x58];
    Value* args;
    SharedState* shared;
    u8 reserved[0x10];
    u32 top;
    u8 gap[0xc];
    Value* stack;
};

extern "C" bool SQ_GetReceiver_1410586E0(VM*, void**);
extern "C" void SQ_HandleError_141055B50(void*, VM*);

static_assert(sizeof(Value) == 16, "Squirrel stack slot size");

static FORCEINLINE void ReplaceSlot(Value& slot, const Value& result)
{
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
}

// Replace the stack slot before releasing its old reference. Release may
// re-enter the VM, so it must see the updated value and stack top.
static FORCEINLINE void PushValue(VM* vm, const Value& result)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    ReplaceSlot(slot, result);
}

static FORCEINLINE int Push(VM* vm, const Value& result)
{
    PushValue(vm, result);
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

template<class Getter>
static FORCEINLINE int ReadIndexedEntity(VM* vm, Getter read)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = read(entity, value);
    return Push(vm, result);
}

template<class Getter>
static FORCEINLINE int ReadIndexedFloat(VM* vm, Getter read)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = read(entity, value);
    return Push(vm, result);
}

template<class Getter>
static FORCEINLINE int ReadIndexed(VM* vm, Getter read)
{
    const Value& arg = vm->args[1];
    int value = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = read(value);
    return Push(vm, result);
}

template<class Getter>
static FORCEINLINE int ReadGlobal(VM* vm, Getter read)
{
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = read();
    return Push(vm, result);
}

template<class Getter>
static FORCEINLINE int ReadString(VM* vm, Getter read)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = static_cast<volatile VM*>(vm)->args[1];
    const char* value = arg.stringObject + 0x40;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = read(entity, value);
    return Push(vm, result);
}

template<class Getter>
static FORCEINLINE int ReadStringFloat(VM* vm, Getter read)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = static_cast<volatile VM*>(vm)->args[1];
    const char* value = arg.stringObject + 0x40;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = read(entity, value);
    return Push(vm, result);
}

template<class Getter>
static FORCEINLINE int ReadOptional(VM* vm, Getter read)
{
    Value arg = vm->args[1];
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    result.integer = read(arg.type == 0x1000001 ? nullptr : &arg);
    return Push(vm, result);
}

template<class Getter>
static FORCEINLINE int ReadOptionalFloat(VM* vm, Getter read)
{
    Value arg = vm->args[1];
    Value result;
    result.tag = 0x05000004;
    result.object = nullptr;
    result.number = read(arg.type == 0x1000001 ? nullptr : &arg);
    return Push(vm, result);
}

// The native instance lookup reads only RDX and R8. Use the tag lane
// already in XMM0 for the unused first argument slot.
extern "C" void* SQ_GetInstance_141056980(float, Value*, const void*);
extern "C" void SQ_PushBool_141061CD0(VM*, int);
extern "C" void sq_pushuserpointer(VM*, void*);

template<class Method>
static FORCEINLINE int ApplyInstance(VM* vm, const void* type, Method method)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;

    Value arg = vm->args[1];
    void* instance = SQ_GetInstance_141056980(arg.tagLane, &arg, type);
    method(entity, instance);
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

template<class Method>
static FORCEINLINE int TestInstance(VM* vm, const void* type, Method method)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;

    Value arg = vm->args[1];
    void* instance = SQ_GetInstance_141056980(arg.tagLane, &arg, type);
    SQ_PushBool_141061CD0(vm, method(entity, instance));
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// At these call sites the VM is still in RCX when we check the instance.
extern "C" void* SQ_CheckInstance_141056980(VM*, Value*, const void*);
extern "C" void SQ_ReportError_1408DDB70(const char*);

static FORCEINLINE int ReadIntField(VM* vm, const void* type, const char* error,
                                     u32 dataOffset, u32 fieldOffset)
{
    Value arg = vm->args[1];
    void* instance;
    int value;
    if (arg.type != 0x1000001 && (instance = SQ_CheckInstance_141056980(vm, &arg, type)))
    {
        auto data = static_cast<u8**>(instance)[dataOffset / sizeof(void*)];
        value = *reinterpret_cast<int*>(data + fieldOffset);
    }
    else
    {
        SQ_ReportError_1408DDB70(error);
        value = 0;
    }
    Value& result = arg;
    result.object = nullptr;
    result.tag = 0x05000002;
    result.integer = value;
    return Push(vm, result);
}

static FORCEINLINE int ReadFloatField(VM* vm, const void* type, const char* error,
                                     u32 dataOffset, u32 fieldOffset)
{
    Value arg = vm->args[1];
    void* instance;
    float value;
    if (arg.type != 0x1000001 && (instance = SQ_CheckInstance_141056980(vm, &arg, type)))
    {
        auto data = static_cast<u8**>(instance)[dataOffset / sizeof(void*)];
        value = *reinterpret_cast<float*>(data + fieldOffset);
    }
    else
    {
        SQ_ReportError_1408DDB70(error);
        value = 0;
    }
    Value& result = arg;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = value;
    return Push(vm, result);
}
}
