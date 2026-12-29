// Queue a script signal with its object and optional sender.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
static FORCEINLINE void PushObject(VM* vm, const Value& src)
{
    Value tmp = src;
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (tmp.type & 0x8000000)
        ++tmp.object->refs;
    ReplaceSlot(slot, tmp);
    if (tmp.type & 0x8000000)
    {
        auto* ref = tmp.object;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
}

static FORCEINLINE void Pop(VM* vm)
{
    unsigned index = reinterpret_cast<volatile VM*>(vm)->top - 1;
    vm->top = index;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), u64(vm->stack), &address);
    Value& value = *reinterpret_cast<Value*>(address);
    u32 type = value.type;
    value.type = 0x1000001;
    reinterpret_cast<u32*>(&value)[1] = 0;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto* ref = value.object;
        value.object = nullptr;
        _addcarry_u32(0, ref->refs, 0xffffffffu, &ref->refs);
        if (!ref->refs)
            ref->Release();
    }
    else
        value.object = nullptr;
}

struct Variant { byte data[14]; u16 type; };
struct Handle { Value object; int refs; };
struct Context
{
    void* methods;
    VM* vm;
    byte gap[0x24];
    int depth, mode, reserved;
    byte gap2[0x98];
    Value keys[40];
};
extern "C" void SQ_PushActiveContext_M(Context*);
extern "C" int MainThread_14171BC84, CurrentThread_1641E443C;
extern "C" int Deferred_14D4EE8BC, Active_14D4EE8B8;

static FORCEINLINE void Leave(Context* context)
{
    int* count;
    int depth;
    if (context->mode == 0 && MainThread_14171BC84 != -1 && MainThread_14171BC84 != CurrentThread_1641E443C)
    {
        depth = Deferred_14D4EE8BC;
        count = &Deferred_14D4EE8BC;
    }
    else
    {
        depth = Active_14D4EE8B8;
        count = &Active_14D4EE8B8;
    }
    --context->depth;
    *count = depth - 1;
}


struct Scheduler;
extern "C" Context* Global_14D4EA680;
extern "C" Scheduler* Schedulers_14131FFD0[];
extern "C" Value Null_142348B20;
extern "C" void NewTable_141061FB0(VM*);
extern "C" void Set_141064250(VM*, int);
extern "C" void PushArg_141059660(Context*, Variant*);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void Signal_14104AC30(VM*, Scheduler*, Handle*, Value*, Value*);
static FORCEINLINE void PushNull(VM* vm)
{
    unsigned i = vm->top++;
    Value& slot = vm->stack[i];
    if (Null_142348B20.type & 0x8000000)
        ++Null_142348B20.object->refs;
    ReplaceSlot(slot, Null_142348B20);
}
}

// @decomp va=0x14105a2d0 symbol=Signal_14105A2D0 status=cleaned name=ScriptSignal subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Signal_14105A2D0(void*, Handle* target, const char* name, Handle* sender, Handle* owner, Variant* value)
{
    Context* ctx = Global_14D4EA680;
    if (target) ++target->refs;
    if (sender) ++sender->refs;
    if (owner) ++owner->refs;
    SQ_PushActiveContext_M(ctx);
    NewTable_141061FB0(ctx->vm);
    // Fill the signal table before copying its handle off the VM stack.
    PushObject(ctx->vm, ctx->keys[29]);
    PushObject(ctx->vm, target->object);
    Set_141064250(ctx->vm, -3);
    PushObject(ctx->vm, ctx->keys[4]);
    PushObject(ctx->vm, target->object);
    Set_141064250(ctx->vm, -3);
    PushObject(ctx->vm, ctx->keys[0]);
    if (sender)
        PushObject(ctx->vm, sender->object);
    else
        PushNull(ctx->vm);
    Set_141064250(ctx->vm, -3);
    PushObject(ctx->vm, ctx->keys[36]);
    PushArg_141059660(ctx, value);
    Set_141064250(ctx->vm, -3);
    {
        VM* vm = ctx->vm;
        Value table = vm->stack[vm->top - 1];
        PushString_141061A50(vm, name, -1);
        vm = ctx->vm;
        Value top = vm->stack[vm->top - 1];
        SharedState* state = vm->shared;
        Value key;
        _mm_storeu_ps((float*)&key, _mm_loadu_ps((float*)&top));
        int index = *reinterpret_cast<int*>(reinterpret_cast<byte*>(state) + 0x4430);
        Signal_14104AC30(vm, Schedulers_14131FFD0[index], target, &key, &table);
        vm = ctx->vm;
        for (size_t i = 2; i; --i)
            Pop(vm);
    }
    Leave(ctx);
    if (owner) --owner->refs;
    if (sender) --sender->refs;
    --target->refs;
}
