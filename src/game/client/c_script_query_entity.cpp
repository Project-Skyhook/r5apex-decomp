#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct SQRefCounted { virtual void Dtor0() = 0; virtual void Release() = 0; u32 refs; };
struct SQVal { u32 type; u32 pad04; union { s32 i; float f; SQRefCounted* ref; u64 u; }; };
struct SQSharedState { u8 pad[0x4428]; void* errCtx; u8 pad4430[8]; s32 errFlag; };
struct SQVM { u8 pad00[0x58]; SQVal* stackBase; SQSharedState* shared; u8 pad68[0x10]; u32 top; u8 pad7c[0x0c]; SQVal* stack; };

extern "C" {
    void HandleErr_141055B50(void*, SQVM*);
    s32 QueryEnt_1408B42D0(const SQVal*, s32);
}

static FORCEINLINE s32 Finish(SQVM* vm, s32 ret)
{
    SQSharedState* ss = vm->shared;
    if (!ss->errFlag) return ret;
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
        if (!--old->refs) old->Release();
    }
    else dst = obj;
}

}

extern "C" {

// @decomp va=0x1408f5740 symbol=Script_QueryEntity_1408F5740 status=cleaned name=Script_QueryEntity_1408F5740 subsys=client_entities
DECOMP_NOINLINE s32 Script_QueryEntity_1408F5740(SQVM* vm)
{
    SQVal* base = vm->stackBase;
    SQVal arg1;
    s32 idx;
    if (base[2].type == 0x05000002u)
    {
        _ReadBarrier();
        arg1 = base[1];
        idx = base[2].i;
    }
    else
    {
        _ReadBarrier();
        arg1 = base[1];
        idx = static_cast<s32>(base[2].f);
    }
    s32 res = QueryEnt_1408B42D0(arg1.type == 0x01000001u ? nullptr : &arg1, idx);
    PushIntVal(vm, res);
    return Finish(vm, 1);
}
}
