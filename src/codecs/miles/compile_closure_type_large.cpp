// Source Engine vscript (codecs/miles): Miles_CompileClosureType implementation.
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
extern "C" const char Signature_1415B6058[];
extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void Finish_1410625F0(RefCounted*);
}

// @decomp va=0x141062990 symbol=Miles_CompileClosureType_141062990 status=cleaned name=Miles_CompileClosureType subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_CompileClosureType_141062990(VM* vm, const char* result, const char* params)
{
    struct { Input source; Value closure; } work;
    work.closure = vm->stack[vm->top - 1];
    if (work.closure.type != 0x08000200)
        return Raise_1410651E0(vm, ExpectedNative_1415B6088);

    char buffer[1024];
    Format_14047CBE0(buffer, sizeof(buffer), Signature_1415B6058, result, params);
    work.source.start = buffer;
    work.source.end = buffer + std::strlen(buffer);
    work.source.cursor = buffer;
    void* compiler = *reinterpret_cast<void**>(vm->shared->pad + 0x4238);
    Begin_141068E60(compiler, vm, &work.source, CompilerName_1415B91C0);
    RefCounted* closure = work.closure.object;
    auto* type = reinterpret_cast<void**>(reinterpret_cast<u8*>(closure) + 0x90);
    if (!Compile_141069F70(compiler, type))
        return -1;
    Finish_1410625F0(closure);
    return 0;
}
