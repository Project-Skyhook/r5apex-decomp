#include "tier0/platform.h"

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;

    FORCEINLINE void Release()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ObjectPtr(const Object& value) : Object(value)
    {
        if (type & 0x08000000)
            ++ref->refs;
    }

    FORCEINLINE ObjectPtr& operator=(const Object& obj)
    {
        if (obj.type & 0x08000000u)
            ++obj.ref->refs;
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            static_cast<Object&>(*this) = obj;
            if (--old->refs == 0)
                old->Release();
        }
        else
            static_cast<Object&>(*this) = obj;
        return *this;
    }

    FORCEINLINE ~ObjectPtr() { Release(); }
};

static DECOMP_NOINLINE const char* TypeName_140B2BD50(s32 nType)
{
    switch (nType)
    {
    case 0x00000000: return "var";
    case 0x00040000: return "vector";
    case 0x01000001: return "null";
    case 0x01000008: return "bool";
    case 0x04000000: return "float or int";
    case 0x05000002: return "int";
    case 0x05000004: return "float";
    case 0x08000010: return "string";
    case 0x08000040: return "array";
    case 0x08000100: return "function";
    case 0x08000200: return "function";
    case 0x08000400: return "asset";
    case 0x08001000: return "thread";
    case 0x08002000: return "function";
    case 0x08004000: return "class";
    case 0x08010000: return "weakref";
    case 0x08080000: return "unimplemented function";
    case 0x08100000: return "structdef";
    case 0x08200000: return "struct instance";
    case 0x0a000020: return "table";
    case 0x0a000080: return "userdata";
    case 0x00000800: return "userdata";
    case 0x0a008000: return "instance";
    case 0x0a400000: return "entity";
    default: return nullptr;
    }
}

struct CallInfo
{
    void* ip;
    byte reserved[8];
    ObjectPtr closure, generator;
    int traps, previousBase, previousTop, target, root;
    union { int varargs; s16 count; };
};

struct Instruction
{
    int op, source, target;
    u16 first, count;
};
struct VM
{
    byte pad[0x40];
    CallInfo* current;
    byte extra[12];
    u32 base;
    ObjectPtr* frame;
    byte reserved[0x28];
    ObjectPtr* stack;
    byte gap[0x20];
    ObjectPtr temporary;
    byte state[0x70];
    int nativeDepth;
    int suspended;
    int root;
    int unknown;
    int target;
    int traps;
    int varargs;
    int pending;
    ObjectPtr pendingResult;
};
extern "C" void SQVM_PopCallArgs(VM*, const s16*);
extern "C" __declspec(noalias) void SQValue_Assign(Object&, const Object&);
extern "C" __declspec(noalias) bool CreateInstance_1410A0BD0(VM*, RefCounted*, Object&, Object&);
extern "C" bool SQVM_CallNativeParamCountCheck(VM*, RefCounted*, int);
extern "C" __declspec(noalias) bool CallNative_1410A11F0(VM*, RefCounted*, int, int, ObjectPtr&, bool&, bool, int);
extern "C" byte StartCall_14109B8C0(VM*, RefCounted*, int, int, int, bool);
extern "C" void SQVM_RaiseError(VM*, const char*, ...);
}

// @decomp va=0x141099d10 symbol=CallOp_141099D10 status=matched name=SQVM::Call_Op subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool CallOp_141099D10(VM* vm, Instruction* op, ObjectPtr& result, int* traps, bool tail)
{
    ObjectPtr& fn = vm->temporary;
    int target;
    int base;
    if (tail)
    {
        fn = static_cast<const Object&>(vm->frame[op->source]);
        if (fn.type == 0x08000100)
        {
            if (vm->current->count)
                SQVM_PopCallArgs(vm, &vm->current->count);
            for (int i = 0; i < op->count; ++i)
            {
                ObjectPtr* frame = vm->frame;
                const Object& arg = frame[op->first + i];
                ObjectPtr& output = frame[i];
                output = arg;
            }
            target = vm->current->target;
            base = vm->base;
        }
        else
        {
            tail = false;
            target = op->target;
            SQValue_Assign(fn, vm->frame[op->source]);
            base = vm->base + op->first;
        }
    }
    else
    {
        target = op->target;
        fn = static_cast<const Object&>(vm->frame[op->source]);
        base = vm->base + op->first;
    }

    for (;;)
    {
        ObjectPtr value(static_cast<const Object&>(fn));
        switch (value.type)
        {
        case 0x08000100:
            return StartCall_14109B8C0(vm, value.ref, target, op->count, base, tail);
        case 0x08000200:
        {
            if (!SQVM_CallNativeParamCountCheck(vm, value.ref, op->count))
                return false;
            bool suspended;
            if (!CallNative_1410A11F0(vm, value.ref, op->count, base, value, suspended, true, 1))
                return false;
            if (suspended || (vm->pending && vm->nativeDepth == 1))
            {
                vm->suspended = 1;
                vm->target = target;
                vm->root = vm->current->root;
                vm->traps = *traps;
                vm->varargs = vm->current->varargs;
                SQValue_Assign(result, vm->pending ? vm->pendingResult : value);
                vm->pending = 0;
                return true;
            }
            else if (target != -1)
                vm->frame[target] = static_cast<const Object&>(value);
            return true;
        }
        case 0x08004000:
        {
            Object instance{0x01000001, 0, nullptr};
            if (!CreateInstance_1410A0BD0(vm, value.ref, instance, fn))
            {
                instance.Release();
                goto failed;
            }
            vm->frame[target] = instance;
            target = -1;
            if (fn.type == 0x01000001)
            {
                instance.Release();
                return true;
            }
            // Re-enter dispatch with the constructor and the new receiver.
            vm->stack[base] = instance;
            instance.Release();
            break;
        }
        default:
            SQVM_RaiseError(vm, "attempt to call '%s'", TypeName_140B2BD50(value.type));
        failed:
            return false;
        }
    }
}
