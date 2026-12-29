// Source Engine codecs/miles script VM: binds closure type metadata onto callable objects.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Input { const char* start; const char* end; const char* cursor; };
extern "C" const char CompilerName_1415B91C0[];
extern "C" void Begin_141068E60(void*, VM*, Input*, const char*);
extern "C" bool Compile_141069F70(void*, void**);
extern "C" int Raise_1410651E0(VM*, const char*);
extern "C" const char ExpectedNative_1415B6088[];
extern "C" const char InvalidParams_1415B6070[];
extern "C" bool ReadParams_140B2F620(SharedState*, void**, int*, const char*);
extern "C" void* MakeType_140B354A0(SharedState*, void*, void**, int, int, bool);
extern "C" void Finish_1410625F0(RefCounted*);
}

// @decomp va=0x1410627f0 symbol=Miles_BindClosureType_1410627F0 status=cleaned name=Miles_BindClosureType subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_BindClosureType_1410627F0(VM* vm, u32 id, const char* params, int count, bool flag, const char* result)
{
    struct { void* type; Input source; } work;
    Value closure = vm->stack[vm->top - 1];
    if (closure.type != 0x08000200)
        return Raise_1410651E0(vm, ExpectedNative_1415B6088);

    void* arguments[32];
    int size;
    if (params)
    {
        int parsed;
        if (!ReadParams_140B2F620(vm->shared, arguments, &parsed, params))
            return Raise_1410651E0(vm, InvalidParams_1415B6070);
        size = parsed;
    }
    else
    {
        arguments[0] = *reinterpret_cast<void**>(vm->shared->pad + 0x4008);
        size = 1;
    }

    if (result)
    {
        work.source.start = result;
        work.source.end = result + std::strlen(result);
        work.source.cursor = result;
        void* compiler = *reinterpret_cast<void**>(vm->shared->pad + 0x4238);
        Begin_141068E60(compiler, vm, &work.source, CompilerName_1415B91C0);
        if (!Compile_141069F70(compiler, &work.type))
            return -1;
    }
    else
    {
        u32 index = (((id + 1) * 0x9e3779b9u) / 62617u) & 0x3fff;
        auto* types = *reinterpret_cast<Value**>(vm->shared->pad + 0x4208);
        work.type = &types[index];
    }

    void* type = MakeType_140B354A0(vm->shared, work.type, arguments, size, count, flag);
    *reinterpret_cast<void**>(reinterpret_cast<u8*>(closure.object) + 0x90) = type;
    Finish_1410625F0(closure.object);
    return 0;
}
