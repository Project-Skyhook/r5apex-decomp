// Source Engine codecs/miles: Miles_CompileBuffer implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Input
{
    const char* start;
    const char* end;
    const char* cursor;
};
extern "C" void Begin_141068E60(void*, VM*, Input*, const char*);
extern "C" bool Compile_141069520(void*, bool, void*, int, void*, int);
}

// @decomp va=0x141065fe0 symbol=Miles_CompileBuffer_141065FE0 status=cleaned name=Miles_CompileBuffer subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_CompileBuffer_141065FE0(VM* vm, const char* buffer, int size, const char* filename)
{
    Input input;
    input.start = buffer;
    input.end = buffer + size;
    input.cursor = buffer;
    void* compiler = *reinterpret_cast<void**>(vm->shared->pad + 0x4238);
    Begin_141068E60(compiler, vm, &input, filename);
    const int context = *reinterpret_cast<int*>(vm->shared->pad + 0x4430);
    return Compile_141069520(compiler, false, nullptr, context, nullptr, -1) ? 0 : -1;
}
