// Source Engine particles: GetScriptMode implementation.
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

struct Engine
{
    struct Methods
    {
        void* reserved[167];
        int (*GetMode)(Engine*);
    }* methods;
};
extern "C" Engine* g_Engine_14D4EC388;

static FORCEINLINE int GetMode()
{
    switch (g_Engine_14D4EC388->methods->GetMode(g_Engine_14D4EC388))
    {
    case 1:
    case 3:
        return 1;
    case 2:
        return 2;
    }
    return 2;
}
}

// @decomp va=0x140bc71f0 symbol=GetScriptMode_140BC71F0 status=cleaned name=GetScriptMode subsys=particles
extern "C" DECOMP_NOINLINE int GetScriptMode_140BC71F0(VM* vm)
{
    int mode = GetMode();
    Object value;
    value.type = 0x5000002;
    value.pad = 0;
    value.raw = 0;
    value.integer = mode;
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
