// Client entity system Squirrel script bindings.
#include "tier0/platform.h"

namespace AgW6kEntSysSq
{
struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct SQVal
{
    u32 type;
    u32 pad04;
    union { s32 i; float f; SQRefCounted* ref; u64 u; };
};
static_assert(sizeof(SQVal) == 0x10, "SQVal size");

struct SQSharedState
{
    u8 pad[0x4428];
    void* errCtx;
    u8 pad4430[8];
    s32 errFlag;
};

struct SQVM
{
    u8 pad00[0x58];
    SQVal* stackBase;
    SQSharedState* shared;
    u8 pad68[0x10];
    u32 top;
    u8 pad7c[0x0c];
    SQVal* stack;
};

struct EntSysVtbl
{
    u8 pad[0xd78];
    bool (*Query)(void*, s32*, s32*, s32*, bool*);
};

struct EntSys
{
    EntSysVtbl* vtbl;
};

extern "C"
{
    extern EntSys* g_EntSys_14D415040;
    void HandleErr_141055B50(void*, SQVM*);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->shared;
    if (!ss->errFlag)
        return ret;
    HandleErr_141055B50(ss->errCtx, vm);
    return -1;
}

static FORCEINLINE void PushIntVal(SQVM* vm, s32 val)
{
    SQVal obj;
    obj.type = 0x05000002u;
    obj.pad04 = 0;
    obj.u = 0;
    obj.i = val;
    u32 idx = vm->top++;
    SQVal& dst = vm->stack[idx];
    if (dst.type & 0x08000000u)
    {
        SQRefCounted* old = dst.ref;
        dst = obj;
        if (!--old->refs)
            old->Release();
    }
    else
    {
        dst = obj;
    }
}

} // namespace AgW6kEntSysSq

using namespace AgW6kEntSysSq;

extern "C" {

// @decomp va=0x1407a87c0 symbol=sub_1407a87c0 status=cleaned name=sub_1407a87c0 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407a87c0(SQVM* vm)
{
    s32 a, b, c;
    bool d;
    s32 res = -1;
    if (g_EntSys_14D415040->vtbl->Query(g_EntSys_14D415040, &a, &b, &c, &d))
        res = c;
    PushIntVal(vm, res);
    return Finish(vm, 1);
}

// @decomp va=0x1407a8700 symbol=sub_1407a8700 status=cleaned name=sub_1407a8700 subsys=client_entities
DECOMP_NOINLINE s32 sub_1407a8700(SQVM* vm)
{
    s32 a, b, c;
    bool d;
    s32 res = -1;
    if (g_EntSys_14D415040->vtbl->Query(g_EntSys_14D415040, &a, &b, &c, &d))
        res = a;
    PushIntVal(vm, res);
    return Finish(vm, 1);
}

} // extern "C"
