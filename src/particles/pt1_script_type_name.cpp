// Source Engine particles: PushScriptTypeName implementation.
#include "vscript/script_numeric.h"
#include <xmmintrin.h>

namespace
{
using namespace ScriptNumeric;
struct ScriptString : RefCounted
{
    byte reserved[0x18];
    SharedState* shared;
};

extern "C" const char* SQ_IdType2NameS1(s32 type);
extern "C" ScriptString* CreateScriptString_140B34C60(void* strings, const char* text, int length);
}

// @decomp va=0x140b1ed00 symbol=PushScriptTypeName_140B1ED00 status=cleaned name=PushScriptTypeName subsys=particles
extern "C" DECOMP_NOINLINE int PushScriptTypeName_140B1ED00(VM* vm)
{
    const char* typeName = SQ_IdType2NameS1(vm->args[1].type);
    SharedState* shared = vm->shared;
    void* strings;
    std::memcpy(&strings, reinterpret_cast<byte*>(shared) + 0x4048, sizeof(strings));
    ScriptString* string = CreateScriptString_140B34C60(strings, typeName, -1);

    _ReadWriteBarrier();
    Value result;
    result.object = string;
    result.tag = 0x08000010u;
    // Snapshot the slot before changing the string owner and reference count.
    const __m128 bits = _mm_loadu_ps(reinterpret_cast<const float*>(&result));
    string->shared = shared;
    _ReadWriteBarrier();
    ++string->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    ++string->refs;
    auto& slot = *reinterpret_cast<Value*>(address);
    if (slot.type & 0x8000000u)
    {
        auto* old = slot.object;
        _mm_storeu_ps(reinterpret_cast<float*>(&slot), bits);
        _addcarry_u32(0, old->refs, 0xffffffffu, &old->refs);
        if (!old->refs)
            old->Release();
    }
    else
        _mm_storeu_ps(reinterpret_cast<float*>(&slot), bits);
    if (--string->refs == 0)
        string->Release();
    return 1;
}
