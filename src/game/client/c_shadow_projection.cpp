#include "tier0/pointer_bits.h"
// @decomp-ltcg
#include "mathlib/matrix_multiply.h"
#include "mathlib/vmatrix.h"
#include <xmmintrin.h>
#include <cstring>

namespace
{
struct Shadow
{
    byte prefix[0x2c];
    Vector mins;
    Vector maxs;
    byte reserved[0x2c];
    Mat4x4 projection;
    Mat4x4 view;
    Mat4x4 world;
    byte tail[0x10];
};

static_assert(sizeof(Shadow) == 0x140, "Shadow entry size");

struct ShadowManager
{
    byte prefix[0x1d0];
    Shadow* shadows;
};
}

static DECOMP_NOINLINE void MatrixMultiply_1404329B0(const Mat4x4* left, const Mat4x4* right, Mat4x4* out)
{
    MatrixMultiplyImpl(left, right, out);
}

static FORCEINLINE void CopyBounds(Shadow& shadow, const Vector* mins, const Vector* const& maxs)
{
    const float minX = mins->x;
    const auto* upper = PointerOps::ThroughSimd(maxs);
    shadow.mins.x = minX;
    shadow.mins.y = mins->y;
    shadow.mins.z = mins->z;
    shadow.maxs.x = upper->x;
    shadow.maxs.y = upper->y;
    shadow.maxs.z = upper->z;
}

// @decomp va=0x1405d0390 symbol=ShadowManager_UpdateProjection_1405D0390 status=cleaned name=CClientShadowMgr::vfunc_26 subsys=rendering
extern "C" DECOMP_NOINLINE Mat4x4* ShadowManager_UpdateProjection_1405D0390(
    ShadowManager* manager, u16 handle, const matrix3x4_t* matrix, const Vector* mins, const Vector* maxs)
{
    auto& shadow = manager->shadows[handle];
    auto& world = shadow.world;
    std::memcpy(world.m, matrix->m_flMatVal, sizeof(matrix->m_flMatVal[0]) * 2);
    _mm_storeu_ps(world.m + 8, _mm_loadu_ps(matrix->m_flMatVal[2]));
    const u64 zero = 0;
    std::memcpy(world.m + 12, &zero, sizeof(zero));
    world.m[14] = 0.0f;
    world.m[15] = 1.0f;
    auto* result = &shadow.projection;
    MatrixMultiply_1404329B0(&shadow.view, &world, result);
    CopyBounds(shadow, mins, maxs);
    return result;
}
