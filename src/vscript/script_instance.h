#pragma once
#include "vscript/script_numeric.h"

extern "C" s32 g_NullUserDataWarnCount_169924FF8;

namespace ScriptBinding
{
using namespace ScriptNumeric;

struct SQTypeTag
{
    u8 _pad00[0x18];
    SQTypeTag* m_pBase;          // +0x18
};

struct SQClassEx
{
    u8 _pad00[0xa8];
    SQTypeTag* m_pTypeTag;       // +0xa8
};

struct SQInstanceEx
{
    u8 _pad00[0x48];
    SQClassEx* m_pClass;         // +0x48
    void* m_pUserPointer;        // +0x50
};

// Local definition of SQUserData_CastType (0x141056980) lets the compiler
// preserve live arguments across instance lookups.
template<class Unused>
static DECOMP_NOINLINE void* CastType(Unused, const Value* pObj, const SQTypeTag* pTargetType)
{
    if (!pObj)
    {
        if (g_NullUserDataWarnCount_169924FF8 < 1)
            g_NullUserDataWarnCount_169924FF8++;
        return nullptr;
    }
    if ((pObj->type & 0x00408000U) == 0)
        return nullptr;
    SQInstanceEx* pInst = reinterpret_cast<SQInstanceEx*>(pObj->object);
    void* pUserPtr = pInst->m_pUserPointer;
    if (!pUserPtr)
        return nullptr;
    if (pTargetType)
    {
        SQTypeTag* pTag = pInst->m_pClass->m_pTypeTag;
        if (pTag == pTargetType)
            goto success;
        if (((u64)pTag & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
            return nullptr;
        for (SQTypeTag* pBase = pTag->m_pBase; pBase; pBase = pBase->m_pBase)
        {
            if (pBase == pTargetType)
                goto success;
        }
        return nullptr;
    }
success:
    return pUserPtr;
}

static FORCEINLINE int Finish(VM* vm, int count)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

template<class Method>
static FORCEINLINE int ApplyString(VM* vm, const SQTypeTag* type, Method method)
{
    Value arg = vm->args[1];
    const char* str = vm->args[2].stringObject;
    void* instance = CastType(vm, &arg, type);
    method(instance, str + 0x40);
    return Finish(vm, 0);
}

template<class Method>
static FORCEINLINE int ReadIndexedFloat(VM* vm, const SQTypeTag* type, Method method)
{
    const Value& index = vm->args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    Value arg = vm->args[1];
    void* instance = CastType(arg.tagLane, &arg, type);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(instance, value);
    return Push(vm, arg);
}

template<class Method>
static FORCEINLINE int ReadPairFloat(VM* vm, const SQTypeTag* type, const SQTypeTag* second, Method method)
{
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, second);
    arg = vm->args[1];
    void* instance = CastType(arg.tagLane, &arg, type);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(instance, other);
    return Push(vm, arg);
}

template<class Method>
static FORCEINLINE int TestPair(VM* vm, const SQTypeTag* type, const SQTypeTag* second, Method method)
{
    Value arg = vm->args[2];
    void* other = CastType(vm, &arg, second);
    arg = vm->args[1];
    void* instance = CastType(arg.tagLane, &arg, type);
    SQ_PushBool_141061CD0(vm, method(instance, other));
    return Finish(vm, 1);
}

template<class Method>
static FORCEINLINE int ReadInteger(VM* vm, const SQTypeTag* type, Method method)
{
    Value arg = vm->args[1];
    void* instance = CastType(arg.tagLane, &arg, type);
    arg.tag = 0x05000002;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.integer = method(instance);
    return Push(vm, arg);
}

template<class Method>
static FORCEINLINE int Test(VM* vm, const SQTypeTag* type, Method method)
{
    Value arg = vm->args[1];
    void* instance = CastType(arg.tagLane, &arg, type);
    SQ_PushBool_141061CD0(vm, method(instance));
    return Finish(vm, 1);
}

template<class Method>
static FORCEINLINE int SetValidFlag(VM* vm, const SQTypeTag* type, u32 mask, Method method)
{
    Value arg = vm->args[1];
    int enabled = vm->args[2].integer;
    void* instance = CastType(vm, &arg, type);
    if (instance)
        method(instance, enabled != 0, mask);
    return Finish(vm, 0);
}

template<class Method>
static FORCEINLINE int SetFlag(VM* vm, const SQTypeTag* type, u32 mask, Method method)
{
    Value arg = vm->args[1];
    int enabled = vm->args[2].integer;
    void* instance = CastType(vm, &arg, type);
    method(instance, enabled != 0, mask);
    return Finish(vm, 0);
}

template<class Method>
static FORCEINLINE int SetIndexed(VM* vm, const SQTypeTag* type, Method method)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value arg = vm->args[2];
    void* instance = SQ_GetInstance_141056980(arg.tagLane, &arg, type);
    const Value& index = vm->args[1];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    method(entity, value, instance);
    return Finish(vm, 0);
}

template<class Method>
static FORCEINLINE int SetNamed(VM* vm, const SQTypeTag* type, Method method)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value arg = vm->args[2];
    void* instance = SQ_GetInstance_141056980(arg.tagLane, &arg, type);
    method(entity, vm->args[1].stringObject + 0x40, instance);
    return Finish(vm, 0);
}

template<class Method>
static FORCEINLINE int SetInstanceIndex(VM* vm, const SQTypeTag* type, Method method)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& index = vm->args[2];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    Value arg = vm->args[1];
    void* instance = CastType(arg.tagLane, &arg, type);
    method(entity, instance, value);
    return Finish(vm, 0);
}

template<class Method>
static FORCEINLINE int ReadEntityFloat(VM* vm, const SQTypeTag* type, Method method)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value arg = vm->args[1];
    void* instance = SQ_GetInstance_141056980(arg.tagLane, &arg, type);
    arg.tag = 0x05000004;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.number = method(entity, instance);
    return Push(vm, arg);
}

template<class Method>
static FORCEINLINE int ReadEntityInt(VM* vm, const SQTypeTag* type, Method method)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Value arg = vm->args[1];
    void* instance = SQ_GetInstance_141056980(arg.tagLane, &arg, type);
    arg.tag = 0x05000002;
    std::memset(&arg.object, 0, sizeof(arg.object));
    arg.integer = method(entity, instance);
    return Push(vm, arg);
}
}
