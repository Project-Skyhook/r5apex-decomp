// Squirrel native query result wrapper thunks.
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

extern "C" Value* Query_14097B110(void*, Value*, const void*);

// @decomp va=0x1409c36e0 symbol=ScriptQuery_1409C36E0 status=cleaned name=ScriptQuery_1409C36E0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptQuery_1409C36E0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    return PushResult(vm, *Query_14097B110(receiver, &result, vm->stack + 0x14));
}

extern "C" Value* Query_14097AE80(void*, Value*, const void*);

// @decomp va=0x1409c38c0 symbol=ScriptQuery_1409C38C0 status=cleaned name=ScriptQuery_1409C38C0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptQuery_1409C38C0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    return PushResult(vm, *Query_14097AE80(receiver, &result, vm->stack + 0x14));
}

extern "C" Value* Query_14097ADE0(void*, Value*, const void*);

// @decomp va=0x1409c3990 symbol=ScriptQuery_1409C3990 status=cleaned name=ScriptQuery_1409C3990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptQuery_1409C3990(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    return PushResult(vm, *Query_14097ADE0(receiver, &result, vm->stack + 0x14));
}

extern "C" Value* Query_1409E4010(void*, Value*, const void*);

// @decomp va=0x140a1d0e0 symbol=ScriptQuery_140A1D0E0 status=cleaned name=ScriptQuery_140A1D0E0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptQuery_140A1D0E0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    return PushResult(vm, *Query_1409E4010(receiver, &result, *reinterpret_cast<byte**>(vm->stack + 0x18) + 0x40));
}

extern "C" Value* Query_140A50D20(void*, Value*, const void*);

// @decomp va=0x140a661d0 symbol=ScriptQuery_140A661D0 status=cleaned name=ScriptQuery_140A661D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptQuery_140A661D0(VM* vm)
{
    void* receiver;
    if (!GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    return PushResult(vm, *Query_140A50D20(receiver, &result, *reinterpret_cast<byte**>(vm->stack + 0x18) + 0x40));
}
