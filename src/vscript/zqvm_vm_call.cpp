#include <intrin.h>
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
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() : Object{0x01000001, 0, nullptr} {}

    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};

struct VM
{
    byte state[0x88];
    Object* stack;
};
extern "C" __declspec(noalias) bool CreateInstance_1410A0BD0(VM*, RefCounted*, ObjectPtr&, Object&);
extern "C" __declspec(noalias) Object* SQValue_Assign(Object*, const Object*);
extern "C" bool Execute_14109D460(VM*, Object&, u32, int, u32, ObjectPtr&, int, int);
extern "C" bool SQVM_CallNativeParamCountCheck(VM*, RefCounted*, int);
extern "C" bool CallNative_1410A11F0(VM*, RefCounted*, int, int, ObjectPtr&, bool& __restrict, bool, int);
}

// @decomp va=0x1410a2540 symbol=Call_1410A2540 status=matched name=SQVM::Call subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool Call_1410A2540(VM* vm, Object& callable, int count, u32 base, ObjectPtr& result, int raise, int type)
{
    bool suspended;
    switch (type)
    {
    case 0x08000100:
        return Execute_14109D460(vm, callable, count, count, base, result, raise, 0);
    case 0x08000200:
    {
        const int nativeCount = _mm_cvtsi128_si32(_mm_cvtsi32_si128(count));
        if (!SQVM_CallNativeParamCountCheck(vm, callable.ref, nativeCount))
            return false;
        if (!CallNative_1410A11F0(vm, callable.ref, nativeCount, base, result, suspended, true, raise))
            return false;
        break;
    }
    case 0x08004000:
    {
        ObjectPtr constructor, ignored;
        CreateInstance_1410A0BD0(vm, callable.ref, result, constructor);
        if (constructor.type != 0x01000001)
        {
            SQValue_Assign(&vm->stack[base], &result);
            int ctorType = constructor.type;
            if (ctorType != 0x01000001)
                return Call_1410A2540(vm, constructor, count, base, ignored, raise, ctorType);
            return false;
        }
        return true;
    }
    default:
        return false;
    }
    return true;
}
