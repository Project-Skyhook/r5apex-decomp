// Source Engine vscript (codecs/miles): Miles_RegisterTableType implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Input { const char* start; const char* end; const char* cursor; };
extern "C" const char TypeName_1414707E8[];
extern "C" const char CompilerName_1415B91C0[];
extern "C" void Begin_141068E60(void*, VM*, Input*, const char*);
extern "C" bool Compile_141069F70(void*, void**);
extern "C" RefCounted* SQ_InternString_140B34C60(void*, const char*, int);
extern "C" void Set_140B37490(void*, Value*, Value*);

static FORCEINLINE void Release(Value& value)
{
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
}
}

// @decomp va=0x141063790 symbol=Miles_RegisterTableType_141063790 status=cleaned name=Miles_RegisterTableType subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_RegisterTableType_141063790(VM* vm, const char* name, void* type)
{
    // The input is consumed before the key is constructed in the same storage.
    union { Input source; Value key; };
    source.start = TypeName_1414707E8;
    source.end = TypeName_1414707E8 + 20;
    source.cursor = TypeName_1414707E8;
    void* compiler = *reinterpret_cast<void**>(vm->shared->pad + 0x4238);
    Begin_141068E60(compiler, vm, &source, CompilerName_1415B91C0);
    Compile_141069F70(compiler, &type);

    SharedState* shared = vm->shared;
    RefCounted* string = SQ_InternString_140B34C60(*reinterpret_cast<void**>(shared->pad + 0x4048), name, -1);
    *reinterpret_cast<SharedState**>(reinterpret_cast<u8*>(string) + 0x28) = shared;
    key.object = string;
    static_cast<volatile Value&>(key).tag = 0x08000010;
    ++string->refs;
    Value value;
    value.tag = 0x800;
    value.object = static_cast<RefCounted*>(type);
    Set_140B37490(*reinterpret_cast<void**>(vm->shared->pad + 0x4100), &key, &value);
    Release(value);
    Release(key);
}
