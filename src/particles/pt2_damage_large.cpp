// Source Engine particles: GetDamageDirection and GetDamagePosition implementations.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct DamageInfo
{
    float magnitude;
    Vector direction;
    Vector position;
};
struct Handle
{
    DamageInfo* writable;
    const DamageInfo* info;
};
struct Shared
{
    byte reserved[0x4428];
    void* handler;
    byte pad[8];
    int error;
};
struct Ref
{
    virtual void Reserved() = 0;
    virtual void Release() = 0;
    u32 refs;
};
struct Object
{
    union
    {
        struct { u32 type; Vector v; };
        struct
        {
            u64 pad;
            Ref* ref;
        };
    };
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
extern "C" Handle* GetHandle_141056980(VM*, Object*, void*);
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" void HandleError_141055B50(void*, VM*);
extern "C" Vector g_ZeroVector_167215060;
extern "C" byte g_DamageInfoType_142348D70;

template<Vector DamageInfo::*member>
static FORCEINLINE Vector GetVector(VM* vm)
{
    Object arg = vm->args[1];
    if (arg.type != 0x1000001)
    {
        Handle* handle = GetHandle_141056980(vm, &arg, &g_DamageInfoType_142348D70);
        if (handle)
            return handle->info->*member;
    }
    Report_1408DDB70("first parameter is not a ScriptDamageInfo object");
    return g_ZeroVector_167215060;
}

static FORCEINLINE int PushVector(VM* vm, const Vector& v)
{
    unsigned top = vm->top;
    vm->top = top + 1;
    Object& out = vm->stack[top];
    Object value;
    value.type = 0x40000;
    value.v.x = v.x;
    value.v.y = v.y;
    value.v.z = v.z;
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
}

// @decomp va=0x140bc5040 symbol=GetDamageDirection_140BC5040 status=cleaned name=GetDamageDirection subsys=particles
extern "C" DECOMP_NOINLINE int GetDamageDirection_140BC5040(VM* vm)
{
    return PushVector(vm, GetVector<&DamageInfo::direction>(vm));
}

// @decomp va=0x140bc59d0 symbol=GetDamagePosition_140BC59D0 status=cleaned name=GetDamagePosition subsys=particles
extern "C" DECOMP_NOINLINE int GetDamagePosition_140BC59D0(VM* vm)
{
    return PushVector(vm, GetVector<&DamageInfo::position>(vm));
}
