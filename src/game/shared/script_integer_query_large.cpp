// Source Engine: Bridges a six-integer script query call and pushes its result value.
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
    FORCEINLINE int AsInt() const
    {
        return type == 0x5000002 ? integer : int(number);
    }
};
}

extern "C" Value* Query_14097B430(void*, Value*, int, int, int, int, int, int);

// @decomp va=0x1409c3580 symbol=ScriptQuery_1409C3580 status=cleaned name=ScriptQuery_IntegerArgs subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptQuery_1409C3580(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Arg* args = reinterpret_cast<const Arg*>(vm->stack);
    Value result;
    return PushResult(vm, *Query_14097B430(receiver, &result,
        args[1].AsInt(), args[2].AsInt(), args[3].AsInt(),
        args[4].AsInt(), args[5].AsInt(), args[6].AsInt()));
}
