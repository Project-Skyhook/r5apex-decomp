// Source Engine particles: GetDamageForce implementation.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    Vector() = default;
    Vector(float x, float y, float z) : x(x), y(y), z(z) {}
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

static FORCEINLINE Vector GetForce(VM* vm, Object& arg)
{
    arg = vm->args[1];
    if (arg.type != 0x1000001)
    {
        Handle* handle = GetHandle_141056980(vm, &arg, &g_DamageInfoType_142348D70);
        if (handle)
        {
            const DamageInfo* info = handle->info;
            return { info->magnitude * info->direction.x,
                     info->magnitude * info->direction.y,
                     info->magnitude * info->direction.z };
        }
    }
    Report_1408DDB70("first parameter is not a ScriptDamageInfo object");
    return { g_ZeroVector_167215060.x, g_ZeroVector_167215060.y, g_ZeroVector_167215060.z };
}

static FORCEINLINE int PushVector(VM* vm, Object& value, const Vector& v)
{
    unsigned top = vm->top;
    vm->top = top + 1;
    Object& out = vm->stack[top];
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


// @decomp va=0x140bc5150 symbol=GetDamageForce_140BC5150 status=cleaned name=GetDamageForce subsys=particles
extern "C" DECOMP_NOINLINE int GetDamageForce_140BC5150(VM* vm)
{
    Object value;
    return PushVector(vm, value, GetForce(vm, value));
}
