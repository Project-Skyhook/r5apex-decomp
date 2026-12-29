// Source Engine: Bridges vector-and-float-pair script queries and pushes their results.
#include "tier0/platform.h"

namespace ScriptResult
{
struct Shared
{
    byte pad[0x4050];
    byte objects[0x3d8];
    void* handler;
    byte reserved[8];
    int error;
};
struct VM
{
    byte reserved[0x58];
    byte* stack;
    Shared* shared;
};
struct Value
{
    u32* data;
    int length;
    u16 flags;
    u16 type;
};
extern "C" bool GetReceiver_1410586E0(VM*, void**);
extern "C" void PushValue_141059A60(VM*, Value*);
extern "C" void Unlink_140B34440(void*, void*);
extern "C" void Free_14117FCF0(void*, int);
extern "C" void HandleError_141055B50(void*, VM*);

static FORCEINLINE int PushResult(VM* vm, Value value)
{
    PushValue_141059A60(vm, &value);
    if (value.type == 0x23)
    {
        u32* data = value.data;
        if (data && (value.flags & 2))
        {
            if (*data & 0x8000000)
                Unlink_140B34440(vm->shared->objects, data);
            if (value.flags & 1)
                Free_14117FCF0(data, 8);
        }
    }
    if (!vm->shared->error)
        return 1;
    HandleError_141055B50(vm->shared->handler, vm);
    return -1;
}
}
using namespace ScriptResult;

namespace
{
struct Arg
{
    int type, pad;
    union { int integer; float number; };
    int reserved;
    FORCEINLINE float AsFloat() const
    {
        return type == 0x5000004 ? number : float(integer);
    }
};
}

extern "C" Value* Query_14097B140(void*, Value*, const void*, float, float);

// @decomp va=0x1409c3470 symbol=ScriptQuery_1409C3470 status=cleaned name=ScriptQuery_VectorFloatPairA subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptQuery_1409C3470(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Arg* args = reinterpret_cast<const Arg*>(vm->stack);
    Value result;
    return PushResult(vm, *Query_14097B140(receiver, &result,
        vm->stack + 0x14, args[2].AsFloat(), args[3].AsFloat()));
}

extern "C" Value* Query_14097AEB0(void*, Value*, const void*, float, float);

// @decomp va=0x1409c37b0 symbol=ScriptQuery_1409C37B0 status=cleaned name=ScriptQuery_VectorFloatPairB subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptQuery_1409C37B0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Arg* args = reinterpret_cast<const Arg*>(vm->stack);
    Value result;
    return PushResult(vm, *Query_14097AEB0(receiver, &result,
        vm->stack + 0x14, args[2].AsFloat(), args[3].AsFloat()));
}
