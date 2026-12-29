#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Context
{
    byte pad[0x58];
    u64 tag;
    u32 id;
};
struct Slot
{
    void* entity;
    u32 serial;
    byte pad[20];
};
struct Trace
{
    byte prefix[0x30];
    float fraction;
    byte beforeEntity[0x2c];
    void* entity;
    byte data[0x13c];
    u32 handle;
    byte tail[0x18];
};
struct Request
{
    int index;
    int state;
    byte pad[0x38];
    void* lock;
    byte gap[0x38];
    Trace result;
};
static_assert(sizeof(Request) == 0x240, "request stride");
extern "C" Slot g_Slots_141F33F58[];
extern "C" Request g_Requests_1647E8C40[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" void PushFloat_141061DA0(VM*, float);
extern "C" void Complete_1408ACD80(Request*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

static FORCEINLINE bool GetContext(VM* vm, Context*& out)
{
    Value* arg = vm->args + 1;
    if (arg->type != 0x0a000080)
    {
        Value type;
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "userdata", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = reinterpret_cast<Context*>(arg->object);
    return out->tag == 0xfff7fff700000008ull;
}

static FORCEINLINE int Poll(u32 id, Trace*& out)
{
    Request& req = g_Requests_1647E8C40[_mm_cvtsi128_si32(_mm_cvtsi32_si128(id)) & 0x1fff];
    if (req.state == 1)
    {
        AcquireSRWLockExclusive(&req.lock);
        if (req.state == 1)
        {
            Complete_1408ACD80(reinterpret_cast<Request*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&req)))));
            req.state = 2;
        }
        ReleaseSRWLockExclusive(reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(&req.lock)))));
    }
    if (req.state == 2)
    {
        union
        {
            unsigned h;
            struct { unsigned keyIndex : 16; unsigned serial : 16; };
        };
        h = req.result.handle;
        void* entity = nullptr;
        if (h != ~0u)
        {
            Slot& slot = g_Slots_141F33F58[keyIndex];
            if (slot.serial == serial)
                entity = slot.entity;
        }
        req.result.entity = entity;
        out = &req.result;
        return 1;
    }
    return req.state == 3 ? 2 : 0;
}
}

// @decomp va=0x1408b8010 symbol=GetDeferredTraceResultFraction_1408B8010 status=cleaned name=GetDeferredTraceResultFraction subsys=client_entities
extern "C" DECOMP_NOINLINE int GetDeferredTraceResultFraction_1408B8010(VM* vm)
{
    Context* ctx;
    if (!GetContext(vm, ctx))
    {
        ReportError_1408DDB70("GetDeferredTraceResultFraction: Argument wasn't a deferred trace context.\n");
        return -1;
    }
    Trace* trace = nullptr;
    if (ctx->id == -1 || _mm_cvtsi128_si32(_mm_cvtsi32_si128(Poll(ctx->id, trace))) == 2)
    {
        ReportError_1408DDB70("GetDeferredTraceResultFraction: Deferred trace was cancelled.\n");
        return -1;
    }
    u64 address;
    _addcarry_u64(0, 0, u64(trace), &address);
    trace = reinterpret_cast<Trace*>(address);
    PushFloat_141061DA0(vm, trace->fraction);
    return 1;
}

