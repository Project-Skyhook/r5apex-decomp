// Rendering: evaluates a bytecode integer expression program.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <emmintrin.h>

namespace
{
union Value
{
    int integer;
    float real;
};

struct State
{
    const byte* code;
    unsigned depth;
    Value stack[29];
};

using IntOp = int (*)(int, State*);
using FloatOp = float (*)(float, State*);
extern "C" IntOp g_IntOps_141312D40[];
extern "C" FloatOp g_FloatOps_141312AB0[];
}

// @decomp va=0x1404384b0 symbol=EvaluateExpression_1404384B0 status=cleaned name=EvaluateExpression subsys=rendering
extern "C" DECOMP_NOINLINE int EvaluateExpression_1404384B0(const byte* code)
{
    __declspec(align(64)) State state;
    state.code = code;
    state.depth = 0;
    Value result;
    result.integer = 0;
    byte op = *state.code;
    for (;;)
    {
        if (op & 0x40)
        {
            int value = result.integer;
            do
            {
                ++state.code;
                value = g_IntOps_141312D40[op](value, &state);
                op = *state.code;
            } while (op & 0x40);
            result.integer = value;
            continue;
        }
        if (op & 0x80)
        {
            float value = result.real;
            do
            {
                ++state.code;
                value = g_FloatOps_141312AB0[op](value, &state);
                op = *state.code;
            } while (op & 0x80);
            result.real = value;
            continue;
        }
        // The compiler emits conversion and comparison opcodes in the range 1 through 14.
        switch (op)
        {
        case 1: return result.integer;
        case 2: result.integer = state.stack[--state.depth].real == result.real; break;
        case 3: result.integer = state.stack[--state.depth].real != result.real; break;
        case 4: result.integer = state.stack[--state.depth].real > result.real; break;
        case 5: result.integer = state.stack[--state.depth].real < result.real; break;
        case 6: result.integer = state.stack[--state.depth].real >= result.real; break;
        case 7: result.integer = state.stack[--state.depth].real <= result.real; break;
        case 8: result.integer = result.real != 0; break;
        case 9:
        case 10:
        {
            Value& value = state.stack[state.depth - _mm_cvtsi128_si32(_mm_cvtsi32_si128(op - 8))];
            value.integer = value.real != 0;
            break;
        }
        case 11: result.real = float(result.integer); break;
        case 12:
        case 13:
        {
            Value& value = state.stack[state.depth - _mm_cvtsi128_si32(_mm_cvtsi32_si128(op - 11))];
            value.real = float(value.integer);
            break;
        }
        case 14: result.integer = int(result.real); break;
        default: __assume(0);
        }
        ++state.code;
        op = *state.code;
    }
}
