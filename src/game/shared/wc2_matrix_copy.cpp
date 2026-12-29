// Source Engine game/shared: CopyCompactMatrix implementation.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <cstring>
#include <intrin.h>

namespace
{
struct PaddedMatrix
{
    u8 pad_00[0x60];
    f32 rows[3][4];
};
struct CompactMatrix
{
    f32 elements[9];
};
}

extern "C" const CompactMatrix g_DefaultCompactMatrix_14131FD68;

// @decomp va=0x140a700c0 symbol=CopyCompactMatrix_140A700C0 status=cleaned name=CopyCompactMatrix subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CompactMatrix* CopyCompactMatrix_140A700C0(
    CompactMatrix* output, const PaddedMatrix* source)
{
    if (source)
    {
        const f32 (*m)[4] = source->rows;
        const CompactMatrix result = {{
            m[0][0], m[0][1], m[0][2],
            m[1][0], m[1][1], m[1][2],
            m[2][0], m[2][1], m[2][2]
        }};
        *output = result;
        return output;
    }
    const auto* elements = g_DefaultCompactMatrix_14131FD68.elements;
    u32 tail;
    std::memcpy(&tail, elements + 8, sizeof(tail));
    const __m128 first = _mm_loadu_ps(elements);
    const __m128 second = _mm_loadu_ps(elements + 4);
    _ReadWriteBarrier();
    _mm_storeu_ps(output->elements, first);
    _mm_storeu_ps(output->elements + 4, second);
    std::memcpy(output->elements + 8, &tail, sizeof(tail));
    return output;
}
