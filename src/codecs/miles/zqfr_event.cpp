// @decomp-ltcg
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
    _subborrow_u32(0, depth, 1, reinterpret_cast<unsigned*>(count));
}

struct Scheduler;
extern "C" Scheduler* Schedulers_14131FFD0[];
extern "C" void NewTable_141061FB0(VM*);
extern "C" void Set_141064250(VM*, int);
extern "C" void PushArg_141059660(Context*, Variant*);
extern "C" void Signal_14104AC30(VM*, Scheduler*, Handle*, Value*, Value*);
extern "C" Context* Stack_14D4EE8C0[];
static FORCEINLINE void Enter(Context* ctx)
{
    int* count;
    int depth;
    size_t base;
    if (!ctx->mode && MainThread_14171BC84 != -1 && MainThread_14171BC84 != CurrentThread_1641E443C)
    {
        depth = Deferred_14D4EE8BC;
        base = 512;
        count = &Deferred_14D4EE8BC;
    }
    else
    {
        depth = Active_14D4EE8B8;
        base = 0;
        count = &Active_14D4EE8B8;
    }
    ++ctx->depth;
    Stack_14D4EE8C0[base + depth] = ctx;
    *count = depth + 1;
}
extern "C" {
static DECOMP_NOINLINE void Push_1410576D0(Context* ctx) { Enter(ctx); }
}

struct Argument { int key; int pad; Variant value; };
}

// @decomp va=0x141059c00 symbol=SignalEvent_141059C00 status=cleaned name=ScriptSignalEvent subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SignalEvent_141059C00(Context* ctx, Handle* target, int name, Handle* sender, Variant* value, Argument* args, int count)
{
    if (target) ++target->refs;
    if (sender) ++sender->refs;
    Push_1410576D0(ctx);
    NewTable_141061FB0(ctx->vm);
    PushObject(ctx->vm, ctx->keys[29]);
    PushObject(ctx->vm, target->object);
    Set_141064250(ctx->vm, -3);
    PushObject(ctx->vm, ctx->keys[4]);
    PushObject(ctx->vm, target->object);
    Set_141064250(ctx->vm, -3);
    if (sender)
    {
        PushObject(ctx->vm, ctx->keys[0]);
        PushObject(ctx->vm, sender->object);
        Set_141064250(ctx->vm, -3);
    }
    if (value->type)
    {
        PushObject(ctx->vm, ctx->keys[36]);
        PushArg_141059660(ctx, value);
        Set_141064250(ctx->vm, -3);
    }
    for (int i = 0; i < count; ++i)
    {
        PushObject(ctx->vm, ctx->keys[args[i].key]);
        PushArg_141059660(ctx, &args[i].value);
        Set_141064250(ctx->vm, -3);
    }
    {
        // Use the interned name for this event and copy the completed table.
        Value* key;
        _addcarry_u64(0, u64(&ctx->keys[name]), 0, reinterpret_cast<u64*>(&key));
        VM* vm = ctx->vm;
        Value top = vm->stack[vm->top - 1];
        SharedState* state = vm->shared;

        Value table;
        _mm_storeu_ps((float*)&table, _mm_loadu_ps((float*)&top));
        int index = *reinterpret_cast<int*>(reinterpret_cast<byte*>(state) + 0x4430);
        Signal_14104AC30(vm, Schedulers_14131FFD0[index], target, key, &table);
        Pop(ctx->vm);
    }
    Leave(ctx);
    if (sender) --sender->refs;
    --target->refs;
}
