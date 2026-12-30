// Squirrel VM stack helpers for creating tables, arrays, objects, and strings
#include "vscript/script_numeric.h"
#include "vscript/native_calls.h"

using namespace ScriptNumeric;

namespace
{
static FORCEINLINE void ReleaseObject(RefCounted* obj)
{
    u32 refs;
    _addcarry_u32(0, obj->refs, ~0u, &refs);
    obj->refs = refs;
    if (!refs)
        obj->Release();
}

static FORCEINLINE void PushObject(VM* vm, const Value& value)
{
    // The temporary and the destination slot each take a reference.
    RefCounted* object = value.object;
    ++object->refs;
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ++object->refs;
    ReplaceSlot(slot, value);
    ReleaseObject(object);
}
}

extern "C" RefCounted* SQ_CreateTable_140B1D370(SharedState*, int, int);
extern "C" RefCounted* SQ_CreateArray_140B1D460(SharedState*, int);
extern "C" RefCounted* SQ_CreateObject_140B2EB20(SharedState*, void*);

// @decomp va=0x141061fb0 symbol=SQ_NewTable status=cleaned name=sq_newtable subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_NewTable(VM* vm)
{
    Value value;
    static_cast<volatile Value&>(value).tag = 0x0a000020;
    value.object = SQ_CreateTable_140B1D370(vm->shared, 0, *reinterpret_cast<int*>(vm->shared->reserved));
    RefCounted* table = value.object;
    ++table->refs;
    const u32 index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(vm->top));
    vm->top = index + 1;
    Value& slot = vm->stack[index];
    ++table->refs;
    ReplaceSlot(slot, value);
    ReleaseObject(table);
}

// @decomp va=0x141062040 symbol=SQ_NewArray status=cleaned name=sq_newarray subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_NewArray(VM* vm, int count)
{
    Value value;
    static_cast<volatile Value&>(value).tag = 0x08000040;
    value.object = SQ_CreateArray_140B1D460(vm->shared, count);
    PushObject(vm, value);
}

// @decomp va=0x141062480 symbol=SQ_PushObject_141062480 status=cleaned name=SQ_PushObject_141062480 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_PushObject_141062480(VM* vm, void* arg)
{
    Value value;
    value.object = SQ_CreateObject_140B2EB20(vm->shared, arg);
    static_cast<volatile Value&>(value).tag = 0x08000200;
    PushObject(vm, value);
}

extern "C" RefCounted* SQ_InternString_140B34C60(void*, const char*, int);
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

// @decomp va=0x141061a50 symbol=SQ_PushString status=cleaned name=sq_pushstring subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_PushString(VM* vm, const char* text, int length)
{
    if (text)
    {
        SharedState* shared = vm->shared;
        auto* table = *reinterpret_cast<void**>(shared->pad + 0x4048);
        Value value;
        auto* str = SQ_InternString_140B34C60(table, text, length);
        value.object = str;
        static_cast<volatile Value&>(value).tag = 0x08000010;
        *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(str) + 0x28) = shared;
        PushObject(vm, value);
    }
    else
    {
        PushNull(vm);
    }
}

// @decomp va=0x141061b50 symbol=SQ_PushAsset status=cleaned name=sq_pushasset subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_PushAsset(VM* vm, const char* text, int length)
{
    if (text)
    {
        SharedState* shared = vm->shared;
        auto* table = *reinterpret_cast<void**>(shared->pad + 0x4048);
        Value value;
        auto* str = SQ_InternString_140B34C60(table, text, length);
        value.object = str;
        static_cast<volatile Value&>(value).tag = 0x08000400;
        const Value held = value;
        *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(str) + 0x28) = shared;
        // Hold both temporary references until the old stack value has been released.
        _addcarry_u32(0, str->refs, 2, &str->refs);
        const u32 index = vm->top++;
        u64 address;
        _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
        Value& slot = *reinterpret_cast<Value*>(address);
        ++str->refs;
        ReplaceSlot(slot, held);
        u32 refs = --str->refs;
        if (!refs)
        {
            str->Release();
            refs = str->refs;
        }
        _subborrow_u32(0, refs, 1, &str->refs);
        if (!str->refs)
            str->Release();
    }
    else
    {
        PushNull(vm);
    }
}
