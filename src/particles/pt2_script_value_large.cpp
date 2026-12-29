// Source Engine particles: GetScriptValue implementation.
#include "tier0/platform.h"

namespace
{
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    unsigned refs;
};
struct Object
{
    unsigned type, pad;
    union { int integer; float number; u64 raw; Ref* ref; };

    FORCEINLINE int AsInt() const
    {
        return type == 0x5000002 ? integer : int(number);
    }
};
struct Shared
{
    byte pad[0x4428];
    void* handler;
    byte pad2[8];
    int error;
};
struct VM
{
    byte pad[0x58];
    Object* args;
    Shared* shared;
    byte reserved[16];
    volatile unsigned top;
    byte pad2[12];
    Object* stack;
};
extern "C" void HandleError_141055B50(void*, VM*);

extern "C" int GetValue_140BB5BB0(int, int);
}

// @decomp va=0x140bc6280 symbol=GetScriptValue_140BC6280 status=cleaned name=GetScriptValue subsys=particles
extern "C" DECOMP_NOINLINE int GetScriptValue_140BC6280(VM* vm)
{
    int second = vm->args[2].AsInt();
    int first = vm->args[1].AsInt();
    Object value;
    value.type = 0x5000002;
    value.pad = 0;
    value.raw = 0;
    value.integer = GetValue_140BB5BB0(first, second);
    unsigned top = vm->top;
    vm->top = top + 1;
    Object& out = vm->stack[top];
    if (out.type & 0x8000000)
    {
        Ref* old = out.ref;
        out = value;
        if (--old->refs == 0)
            old->Release();
    }
    else
        out = value;
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
