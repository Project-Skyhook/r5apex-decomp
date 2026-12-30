#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
template<int PositionOffset>
struct PoseState
{
    byte reserved[PositionOffset];
    Vector position;
    Vector angles;
};

using ClientPose = PoseState<0xdc>;
using ServerPose = PoseState<0xe8>;

extern "C" ClientPose g_PoseState_14233113C;
extern "C" ServerPose g_PoseState_1427C4DDC;
extern "C" void TransformViewPose_140824A90(void*, Vector*, Vector*, ClientPose*, bool, bool, float);
extern "C" void TransformViewPose_140BABE80(void*, Vector*, Vector*, ServerPose*, bool, bool, float);

template<class T, class Transform>
static FORCEINLINE void UpdatePose(void* context, bool reset, float time, T& state, Transform transform)
{
    Vector angles;
    angles.x = state.angles.x;
    float y = _mm_cvtss_f32(_mm_load_ss(&state.angles.y));
    angles.z = state.angles.z;
    angles.y = y;
    Vector position = state.position;
    transform(context, &position, &angles, &state, true, reset, time);
    state.angles.x = angles.x;
    state.angles.y = angles.y;
    state.angles.z = angles.z;
}
}

// @decomp va=0x1409d25e0 size=155 symbol=UpdateViewPose_1409D25E0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateViewPose_1409D25E0(void* context, void*, bool reset, float time)
{
    UpdatePose(context, reset, time, g_PoseState_14233113C, TransformViewPose_140824A90);
}

// @decomp va=0x140f99520 size=155 symbol=UpdateViewPose_140F99520 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateViewPose_140F99520(void* context, void*, bool reset, float time)
{
    UpdatePose(context, reset, time, g_PoseState_1427C4DDC, TransformViewPose_140BABE80);
}
