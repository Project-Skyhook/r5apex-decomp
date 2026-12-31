// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string.h>
extern "C" const __m128 g_FltMin_141312b90;
extern "C" const __m128 g_Unit_141312bb0;

struct BC8State
{
    u8* pc;  // +0x00
    u32 idx; // +0x08
};

struct BC8Exec
{
    u8 pad00[0x18];
    BC8State* st; // +0x18
    u8 pad20[0x40];
    u8 regs[1];   // +0x60
};

static FORCEINLINE u8* Transform(BC8State* st, u8* pc, u8 count)
{
    do
    {
        u16 id, start, end;
        memcpy(&id, pc, 2);
        const auto fltMin = g_FltMin_141312b90;
        const auto one = g_Unit_141312bb0;
        memcpy(&start, pc + 2, 2);
        memcpy(&end, pc + 4, 2);
        auto* records = reinterpret_cast<float*>(reinterpret_cast<u8*>(st) + (static_cast<u64>(id) + 0x25a) * 0x20);
        auto* denominators = reinterpret_cast<const float*>(reinterpret_cast<u8*>(st) + (static_cast<u64>(id) + 0x3e9) * 0x10);
        pc += 6;
        const auto base = _mm_loadu_ps(records + 4);
        __m128 d = _mm_max_ps(fltMin, _mm_load_ps(denominators));
        __m128 r = _mm_rcp_ps(d);
        __m128 e = _mm_sub_ps(one, _mm_mul_ps(r, d));
        __m128 inv = _mm_add_ps(_mm_mul_ps(_mm_add_ps(_mm_mul_ps(e, e), e), r), r);
        __m128 s = _mm_mul_ps(inv, _mm_load_ps(records));
        __m128 s0 = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(s), 0xcc));
        __m128 s1 = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(s), 0x66));

        for (u16 k = start; k != end; ++k)
        {
            auto* q = reinterpret_cast<float*>(reinterpret_cast<u8*>(st) + (static_cast<u64>(k) + 0x25a) * 0x20);
            __m128 q0 = _mm_loadu_ps(q);
            __m128 q1 = _mm_loadu_ps(q + 4);
            _mm_storeu_ps(q, _mm_add_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(q0), 0xb1)), s1), _mm_mul_ps(q0, s0)));
            _mm_storeu_ps(q + 4, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(q1), 0xb1)), s1), _mm_mul_ps(q1, s0)), base));
        }
    } while (--count != 0);

    return pc;
}

// @decomp va=0x1402f30f0 symbol=Bytecode_OpPropagate status=cleaned name=Bytecode_OpPropagate subsys=network
extern "C" DECOMP_NOINLINE void Bytecode_OpPropagate(BC8Exec* ctx)
{
    BC8State* st = ctx->st;
    u8* const stream = st->pc;
    st->pc = Transform(st, stream + 1, *stream);
}
