// Source Engine codecs/miles script VM: formats script errors and pushes string results.
#include "tier0/platform.h"


#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
namespace
{
struct Entry { Value value; int count; };
struct Script { void* methods; VM* vm; void* reserved; Value error; };
extern "C" Entry* Lookup_140B34650(void*, Value*, void**, void**, bool);
extern "C" RefCounted* SQ_InternString_140B34C60(void*, const char*, int);
extern "C" const char Text_1415B5C54[];
}

// @decomp va=0x141057610 symbol=Miles_SetScriptError_141057610 status=cleaned name=Miles_SetScriptError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE bool Miles_SetScriptError_141057610(Script* script, const char* text)
{
    SharedState* shared = script->vm->shared;
    RefCounted* string = SQ_InternString_140B34C60(*reinterpret_cast<void**>(shared->pad + 0x4048), text, -1);
    Value value;
    value.object = string;
    static_cast<volatile Value&>(value).tag = 0x8000010;
    *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(string) + 0x28) = shared;
    _addcarry_u32(0, string->refs, 1, &string->refs);
    script->error = value;
    if (script->error.type & 0x8000000)
    {
        void* slot;
        void* previous;
        ++Lookup_140B34650(script->vm->shared->pad + 0x4050, &script->error, &slot, &previous, true)->count;
    }
    script->vm->shared->hasError = 1;

    if (--string->refs == 0)
        string->Release();
    return true;
}

// @decomp va=0x141060b50 symbol=Miles_PushText_141060B50 status=cleaned name=Miles_PushText subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_PushText_141060B50(VM* vm)
{
    SharedState* shared = vm->shared;
    RefCounted* string = SQ_InternString_140B34C60(*reinterpret_cast<void**>(shared->pad + 0x4048), Text_1415B5C54, -1);
    Value value;
    value.object = string;
    static_cast<volatile Value&>(value).tag = 0x8000010;
    *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(string) + 0x28) = shared;
    _addcarry_u32(0, string->refs, 1, &string->refs);
    const u32 index = vm->top;
    ++vm->top;
    Value* dest = &vm->stack[index];
    ++string->refs;
    ReplaceSlot(*dest, value);

    if (--string->refs == 0)
        string->Release();
    return 1;
}

// @decomp va=0x1410651e0 symbol=Miles_RaiseError_1410651E0 status=cleaned name=Miles_RaiseError subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_RaiseError_1410651E0(VM* vm, const char* text)
{
    SharedState* shared = vm->shared;
    RefCounted* string = SQ_InternString_140B34C60(*reinterpret_cast<void**>(shared->pad + 0x4048), text, -1);
    Value value;
    static_cast<volatile Value&>(value).tag = 0x8000010;
    value.object = string;
    *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(string) + 0x28) = shared;
    // Both the temporary and the error slot retain the string.
    _addcarry_u32(0, string->refs, 2, &string->refs);
    Value* dest = reinterpret_cast<Value*>(reinterpret_cast<u8*>(vm) + 0xf0);
    ReplaceSlot(*dest, value);

    if (--string->refs == 0)
        string->Release();
    return -1;
}
