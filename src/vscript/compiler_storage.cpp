// @decomp-flags /GA
#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct SharedState
{
    byte reserved[0x4230];
    int compileDepth;
    void* compiler;
    byte padding[32];
    byte* start;
    byte* cursor;
    byte* limit;
    byte reserved2[0x1b8];
    int context;
};
struct VM
{
    byte reserved[0x60];
    SharedState* shared;
};
extern "C" IMemAlloc* CreateGlobalMemAlloc();
extern "C" void* CreateCompiler_141083010();
extern "C" u64 g_ContextBytes_14D4F3900[];
extern "C" u64 g_CompileBytes_14D4F38F8;
}

// The VM initializer passes a fourth argument in R9B. This implementation only uses the VM.
// @decomp va=0x1410655e0 symbol=AllocCompileBuffer_1410655E0 status=cleaned name=SQVM_AllocCompileBuffer subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void AllocCompileBuffer_1410655E0(VM* vm, int, int, bool)
{
    if (!vm->shared->compileDepth)
    {
        if (!vm->shared->compiler)
        {
            void* compiler = CreateCompiler_141083010();
            const __m128i owner = _mm_cvtsi64_si128(reinterpret_cast<s64>(vm->shared));
            reinterpret_cast<SharedState*>(_mm_cvtsi128_si64(owner))->compiler = compiler;
        }
        auto state = vm->shared;
        constexpr size_t size = 3 * 1024 * 1024;
        g_ContextBytes_14D4F3900[state->context] += size;
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        auto buffer = static_cast<byte*>(g_pMemAlloc_14D40B538->AllocImpl(size));
        g_CompileBytes_14D4F38F8 += size;
        state->start = buffer;
        state->cursor = buffer;
        state->limit = buffer + size;
    }
    _ReadWriteBarrier();
    ++vm->shared->compileDepth;
}
