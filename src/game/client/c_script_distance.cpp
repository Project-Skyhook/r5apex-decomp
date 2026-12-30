#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;

static FORCEINLINE __m128 LoadPoint(const Position& value)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(&value)));
    return _mm_movelh_ps(xy, _mm_set_ss(value.z));
}

// @decomp va=0x1407a5640 symbol=SQ_NegativeDistance_1407A5640 status=cleaned name=SQ_NegativeDistance subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_NegativeDistance_1407A5640(VM* vm)
{
    Position b = *VectorArg(vm->args[2]);
    Position a = *VectorArg(vm->args[1]);
    __m128 end = LoadPoint(b);
    __m128 start = LoadPoint(a);
    __m128 delta = _mm_sub_ps(end, start);
    __m128 squares = _mm_mul_ps(delta, delta);
    __m128 pairs = squares;
    pairs = _mm_add_ps(pairs, _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pairs), 0xb1)));
    __m128 length = _mm_sqrt_ps(_mm_add_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pairs), 0x1b)), pairs));
    __m128i rounded = _mm_cvtps_epi32(length);
    s16 distance = static_cast<s16>(_mm_cvtsi128_si32(_mm_packs_epi32(rounded, rounded)));
    Value result = {};
    result.tag = 0x05000002;
    result.integer = static_cast<s16>(-distance);
    return Push(vm, result);
}
