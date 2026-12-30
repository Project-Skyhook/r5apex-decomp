#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponScriptQuery
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct Argument
{
    u32 type;
    u32 component;
    union
    {
        char* string;
        float number;
        int integer;
    };

    float Float() const
    {
        return type == 0x05000004 ? number : static_cast<float>(integer);
    }
    const char* Text() const { return string + 0x40; }
};

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
};

extern "C" void CSquirrelVM_PopPendingError(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void Miles_PushVariant_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

static FORCEINLINE int PushResult(VM* vm, __m128 value)
{
    alignas(16) Variant arg;
    _mm_store_ps(reinterpret_cast<float*>(&arg), value);
    Miles_PushVariant_141059A60(vm, &arg);
    if (arg.type == 0x23)
    {
        Value* old = arg.object;
        if (old && (arg.flags & 2))
        {
            if (old->type & 0x08000000)
                ReleaseObject_140B34440(reinterpret_cast<u8*>(vm->shared) + 0x4050, old);
            _ReadWriteBarrier();
            if (arg.flags & 1)
                FreeValue_14117FCF0(old, 8);
        }
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    CSquirrelVM_PopPendingError(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE int PushResult(VM* vm, const Variant* result)
{
    return PushResult(vm, _mm_loadu_ps(reinterpret_cast<const float*>(result)));
}
}
