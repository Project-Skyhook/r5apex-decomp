#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct alignas(16) Matrix
{
    __m128 rows[4];
};
struct MatrixState
{
    byte pad[0x574];
    u32 dirty;
    u32 depth[4];
    Matrix stack[4][16];
};
static_assert(offsetof(MatrixState, stack) == 0x590, "Matrix stack offset");
extern "C" MatrixState g_MatrixState_141989BE0;
}

// @decomp va=0x140409fc0 symbol=RenderImpl_140409FC0 status=cleaned name=PushMatrix4x4 subsys=rendering
extern "C" DECOMP_NOINLINE void RenderImpl_140409FC0(int slot, const Matrix* source)
{
    auto& state = g_MatrixState_141989BE0;
    state.dirty |= 1 << slot;
    state.stack[slot][++state.depth[slot]] = *source;
    if (slot == 0)
    {
        state.dirty |= 8;
        state.stack[3][++state.depth[3]] = *source;
    }
}

extern "C" const Matrix g_Identity_141312B00;

// @decomp va=0x140409e50 symbol=PushIdentity_140409E50 status=cleaned name=PushIdentity subsys=rendering
extern "C" DECOMP_NOINLINE void PushIdentity_140409E50(int slot)
{
    auto& state = g_MatrixState_141989BE0;
    const Matrix identity = g_Identity_141312B00;
    const size_t idx = slot;
    state.dirty |= 1 << slot;
    state.stack[idx][++state.depth[idx]] = identity;
    if (slot == 0)
    {
        state.dirty |= 8;
        state.stack[3][++state.depth[3]] = identity;
    }
}
