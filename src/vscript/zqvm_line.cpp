// Squirrel VM: appends source line info records during compilation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct LineInfo
{
    int line;
    int instruction;
};
struct FuncState
{
    byte reserved[0x4408];
    int instruction;
    byte reserved2[0x8c];
    int context;
    LineInfo* lines;
    unsigned count, capacity;
    byte reserved3[0x50];
    int lastLine;
};
extern "C" void* SQ_Realloc(void*, unsigned, unsigned, int);
}

// @decomp va=0x141086570 symbol=AddLineInfo_141086570 status=cleaned name=AddLineInfo subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void AddLineInfo_141086570(FuncState* state, int line, bool force)
{
    if (state->lastLine != line || force)
    {
        LineInfo info = {line, state->instruction};
        if (state->capacity <= state->count)
        {
            unsigned capacity = state->count * 2;
            capacity = capacity ? capacity : 4;
            state->lines = static_cast<LineInfo*>(SQ_Realloc(state->lines, state->capacity * 8, capacity * 8, state->context));
            state->capacity = capacity;
        }
        LineInfo* dest = reinterpret_cast<LineInfo*>(
            _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&state->lines[state->count++]))));
        *dest = info;
        state->lastLine = line;
    }
}
