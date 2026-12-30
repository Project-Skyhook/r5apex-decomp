// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/shared/keyframe_rotation.h"

using Entity = KeyframeEntity<0xA20>;
extern "C" Entity* ClientFollow_140A23650(Entity*);

// @decomp va=0x140897980 size=162 symbol=GetRelativeQuat_140897980 status=cleaned name=GetRelativeQuat subsys=client_entities
extern "C" DECOMP_NOINLINE Quaternion* GetRelativeQuat_140897980(Entity* self, Quaternion* out)
{
    return RelativeQuat(self, out);
}

// @decomp va=0x140897c30 size=357 symbol=Keyframe_EvalQuat_140897C30 status=cleaned name=Keyframe_EvalQuat subsys=client_entities
extern "C" DECOMP_NOINLINE Quaternion* Keyframe_EvalQuat_140897C30(Entity* self, Quaternion* out, float time)
{
    return EvalQuat(self, out, time, ClientFollow_140A23650, Keyframe_EvalQuat_140897C30);
}

// @decomp va=0x140897b90 size=157 symbol=Keyframe_EvalVector_140897B90 status=cleaned name=Keyframe_EvalVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* Keyframe_EvalVector_140897B90(Entity* self, Vector* out, float time)
{
    return EvalVector(self, out, time, ClientFollow_140A23650, Keyframe_EvalVector_140897B90);
}
