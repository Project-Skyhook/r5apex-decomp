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

    FORCEINLINE void Null()
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x01000001;
            flags = 0;
            ref = nullptr;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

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

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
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
    s16 varargs, first;
};

struct VM;
struct Type
{
    u64 tag;
    s16* args;
};
struct Native : RefCounted
{
    byte reserved[0x30];
    bool dynamic;
    byte field[0xf];
    u32* masks;
    int maskCount;
    byte gap[12];
    Object* captured;
    int captureCount;
    int (*invoke)(VM*);
    Object name;
    Type* signature;
};

struct VM
{
    byte reserved[0x40];
    CallInfo* current;
    CallInfo* calls;
    int depth;
    u32 base;
    ObjectPtr* frame;
    byte state[24];
    int top;
    int pad, context;
    ObjectPtr* stack;
    int size;
    byte storage[0x2c];
    int capacity;
    byte gap[0x2c];
    ObjectPtr lastError;
    byte data[0x30];
    int nativeDepth;

    FORCEINLINE void Leave(u32 oldBase, int oldTop)
    {
        base = oldBase;
        top = oldTop;
        frame = stack + oldBase;
        --depth;
        current->closure.Null();
        current->generator.Null();
        current = depth ? &calls[depth - 1] : nullptr;
    }
};
extern "C" void SQ_GrowNodeTable_S5(VM*);
extern "C" void SQVec_ResizeGS(void*, int, const Object&);
extern "C" void SQVM_RaiseError(VM*, const char*, ...);
extern "C" const char* TypeName_140B2D120(Type*);

static FORCEINLINE bool CheckArgs(VM* vm, Native* fn, int count, int base)
{
    if (!fn->dynamic)
    {
        const char* name = fn->name.ref ? reinterpret_cast<const char*>(fn->name.ref) + 0x40 : "unknown";
        SQVM_RaiseError(vm, "Cannot call \"%s\" without compile-time type checking; ensure the type of the function and the type of the object it is called on are known", name);
        return false;
    }
    if (fn->maskCount)
    {
        int n = count < fn->maskCount ? count : fn->maskCount;
        int i = 0;
        if (n <= 0)
            return true;
        const u32* mask = fn->masks;
        const ObjectPtr* value = vm->stack + base;
        for (; i < n; ++i, ++value, ++mask)
        {
            u32 type = value->type;
            if ((*mask & type) != type)
            {
                const char* expected = TypeName_140B2D120(fn->signature + fn->signature->args[i + 3]);
                SQVM_RaiseError(vm, "parameter %d has invalid type \"%s\"; expected \"%s\"", i, TypeName_140B2BD50(vm->stack[base + i].type), expected);
                return false;
            }
        }
    }
    return true;
}
}

// @decomp va=0x1410a11f0 symbol=CallNative_1410A11F0 status=matched name=SQVM::CallNative subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool CallNative_1410A11F0(VM* vm, Native* fn, int count, int base,
    ObjectPtr& result, bool& __restrict suspended, bool check, int mode)
{
    if (check && !CheckArgs(vm, fn, count, base))
        return false;
    if (++vm->nativeDepth > 100 && (mode || vm->nativeDepth > 110))
    {
        --vm->nativeDepth;
        SQVM_RaiseError(vm, "Native stack overflow");
        return false;
    }
    if (vm->top + 10 > vm->size)
    {
        SQVec_ResizeGS(&vm->context, vm->size + 20, Object{0x01000001, 0, nullptr});
        vm->frame = vm->stack + vm->base;
    }

    u32 oldBase = vm->base;
    int oldTop = vm->top;
    vm->top = count + base;
    if (vm->depth == vm->capacity)
        SQ_GrowNodeTable_S5(vm);
    vm->current = &vm->calls[vm->depth++];
    {
        Object closure{0x08000200, 0, fn};
        ++fn->refs;
        vm->current->closure = closure;
        if (--fn->refs == 0)
            fn->Release();
    }
    vm->current->generator.Null();
    vm->current->traps = 0;
    vm->current->previousBase = base - vm->base;
    vm->current->previousTop = oldTop - oldBase;
    vm->frame = vm->stack + u32(base);
    vm->base = base;

    int captured = fn->captureCount;
    if (captured > 0)
    {
        size_t offset = 0;
        size_t remaining = u32(captured);
        do
        {
            const Object& arg = *reinterpret_cast<Object*>(reinterpret_cast<byte*>(fn->captured) + offset);
            u32 index = vm->top++;
            vm->stack[index] = arg;
            offset += sizeof(Object);
        } while (--remaining);
    }

    int status = fn->invoke(vm);
    bool* output = &suspended;
    --vm->nativeDepth;
    *output = false;
    if (!status)
        result.Null();
    else
    {
        if (status < 0)
        {
            if (status == -666)
                suspended = true;
            else
            {
                vm->Leave(oldBase, oldTop);
                vm->lastError = static_cast<const Object&>(vm->lastError);
                return false;
            }
        }
        result = static_cast<const Object&>((vm->stack + vm->top)[-1]);
        (vm->stack + vm->top)[-1].Null();
    }
    vm->Leave(oldBase, oldTop);
    return true;
}
