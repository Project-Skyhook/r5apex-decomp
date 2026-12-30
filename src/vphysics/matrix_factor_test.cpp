#include "mathlib/vmatrix.h"
#include <intrin.h>
#include <malloc.h>

extern "C" int TryFactorMatrix_140F77DC0(matrix3x4_t* p);

// @decomp va=0x140f782b0 symbol=CanFactorMatrix_140F782B0 status=cleaned name=CanFactorMatrix subsys=particles
extern "C" DECOMP_NOINLINE int CanFactorMatrix_140F782B0(const matrix3x4_t* src)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(src), &address);
    src = reinterpret_cast<const matrix3x4_t*>(address);
    matrix3x4_t* p = static_cast<matrix3x4_t*>(_alloca(sizeof(matrix3x4_t)));
    const __m128 v0 = _mm_loadu_ps(src->m_flMatVal[0]);
    _ReadWriteBarrier();
    const __m128 v1 = _mm_loadu_ps(src->m_flMatVal[1]);
    _mm_storeu_ps(p->m_flMatVal[0], v0);
    const __m128 v2 = _mm_loadu_ps(src->m_flMatVal[2]);
    _mm_storeu_ps(p->m_flMatVal[1], v1);
    _mm_storeu_ps(p->m_flMatVal[2], v2);
    return TryFactorMatrix_140F77DC0(p);
}
