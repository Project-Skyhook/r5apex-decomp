// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/shared/keyframe_rotation.h"

using Entity = KeyframeEntity<0xB20>;
extern "C" Entity* Zipline_WalkChainB_Sv_140fea100(Entity*);

// @decomp va=0x140c2e6f0 size=162 symbol=GetRelativeQuat_140C2E6F0 status=cleaned name=GetRelativeQuat subsys=server_and_world
extern "C" DECOMP_NOINLINE Quaternion* GetRelativeQuat_140C2E6F0(Entity* self, Quaternion* out)
{
    return RelativeQuat(self, out);
}

// @decomp va=0x140c2e9c0 size=357 symbol=Keyframe_EvalQuat_140C2E9C0 status=cleaned name=Keyframe_EvalQuat subsys=server_and_world
extern "C" DECOMP_NOINLINE Quaternion* Keyframe_EvalQuat_140C2E9C0(Entity* self, Quaternion* out, float time)
{
    return EvalQuat(self, out, time, Zipline_WalkChainB_Sv_140fea100, Keyframe_EvalQuat_140C2E9C0);
}

// @decomp va=0x140c2e920 size=157 symbol=Keyframe_EvalVector_140C2E920 status=cleaned name=Keyframe_EvalVector subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* Keyframe_EvalVector_140C2E920(Entity* self, Vector* out, float time)
{
    return EvalVector(self, out, time, Zipline_WalkChainB_Sv_140fea100, Keyframe_EvalVector_140C2E920);
}
