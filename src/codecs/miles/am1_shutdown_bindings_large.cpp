// Source Engine codecs/miles: Miles_ShutdownBindings implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct BindingContext
{
    u8 reserved[0x4050];
    u8 references[0x250];
    struct Services
    {
        virtual void Reserved0() = 0;
        virtual void Reserved1() = 0;
        virtual void Reserved2() = 0;
        virtual void Shutdown() = 0;
    }* services;
    u8 padding[0x188];
    int context;
    int reserved4434;
    int initialized;
    u8 reserved443c[0x14];
};
static_assert(sizeof(BindingContext) == 0x4450, "binding context size");

struct VmBindings
{
    u8 reserved[8];
    VM* vm;
    u8 reserved10[8];
    Value pendingError;
    u8 reserved28[0x18];
    u8 localTable[0x98];
    Value nativeValues[37];
};
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };

extern "C" void PrepareShutdown_14104D9E0(VM*);
extern "C" void ReleaseShared_140B34440(void*, Value*);
extern "C" Value Empty_142348B20;
extern "C" int SQ_Collect_140B334A0(SharedState*);
extern "C" int Miles_SetRootTable_1410638A0(VM*);
extern "C" void CSquirrelVM_DestroyDebugger(VmBindings*);
extern "C" void DestroyContext_140B31E30(BindingContext*);
extern "C" void ClearTable_14105AEB0(void*);
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" Allocator* Heap_14D40B538;
extern "C" Allocator* GetHeap_140462930();
}

// @decomp va=0x141055290 symbol=Miles_ShutdownBindings_141055290 status=cleaned name=Miles_ShutdownBindings subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_ShutdownBindings_141055290(VmBindings* bindings)
{
    if (bindings->vm)
    {
        PrepareShutdown_14104D9E0(bindings->vm);
        if (bindings->pendingError.type & 0x08000000)
            ReleaseShared_140B34440(bindings->vm->shared->pad + 0x4050, &bindings->pendingError);

        bindings->pendingError = Empty_142348B20;
        reinterpret_cast<BindingContext*>(bindings->vm->shared)->initialized = 0;
        Value* value = bindings->nativeValues;
        size_t count = sizeof(bindings->nativeValues) / sizeof(Value);
        do
        {
            if (value->type & 0x08000000)
                ReleaseShared_140B34440(bindings->vm->shared->pad + 0x4050, value);
            value->type = 0x1000001;
            value->object = nullptr;
            ++value;
        } while (--count);

        SQ_Collect_140B334A0(bindings->vm->shared);
        VM* vm = bindings->vm;
        const u32 index = vm->top++;
        u64 address;
        _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
        if (Empty_142348B20.type & 0x08000000)
            ++Empty_142348B20.object->refs;
        ReplaceSlot(*reinterpret_cast<Value*>(address), Empty_142348B20);
        Miles_SetRootTable_1410638A0(bindings->vm);
        CSquirrelVM_DestroyDebugger(bindings);
        auto* context = reinterpret_cast<BindingContext*>(bindings->vm->shared);
        context->services->Shutdown();
        DestroyContext_140B31E30(context);
        const ptrdiff_t id = context->context;
        u64& bytes = Bytes_14D4F3900[id];
        Total_14D4F38F8 -= sizeof(BindingContext);
        bytes -= sizeof(BindingContext);
        if (!Heap_14D40B538)
            Heap_14D40B538 = GetHeap_140462930();
        Heap_14D40B538->methods->free(Heap_14D40B538, context);
        bindings->vm = nullptr;
    }
    ClearTable_14105AEB0(&bindings->localTable);
}
