// @decomp-flags /volatile:iso
// Squirrel compiler break resolution and jump patching helpers
#include "vscript/script_numeric.h"

namespace SQJump
{
struct Instruction
{
    u32 opcode;
    int delta;
    int aux[2];
};
struct State
{
    char base[0x4378];
    u32* breaks;
    u32 breakCount;
    char pad[0x7c];
    Instruction* instructions;
    u32 count;
    char pad3[0x1c];
    int jumpTarget;
    char pad4[0xdc];
    bool canOptimize;
};
struct Compiler { void* methods; State* state; };
struct Jumps { int n; u32 indexes[1]; };
}
using namespace SQJump;

// @decomp va=0x141078c90 symbol=SQ_ResolveBreaks_141078C90 status=cleaned name=SQ_ResolveBreaks subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_ResolveBreaks_141078C90(Compiler* self, State* state, int n)
{
    while (n-- > 0)
    {
        u32 idx = state->breaks[state->breakCount - 1];
        --state->breakCount;
        volatile State* code = state;
        code->instructions[idx].delta = code->count - idx - 1;
    }
}

// @decomp va=0x14107e960 symbol=SQ_PatchJumps_14107E960 status=cleaned name=SQ_PatchJumps subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void SQ_PatchJumps_14107E960(Compiler* self, Jumps* jumps, int dest)
{
    for (int i = 0, n = jumps->n; i < n; ++i)
    {
        u32 idx = jumps->indexes[i];
        self->state->instructions[idx].delta = dest - static_cast<u64>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(idx)));
    }
    State* state = self->state;
    state->jumpTarget = state->count;
    state->canOptimize = false;
}
