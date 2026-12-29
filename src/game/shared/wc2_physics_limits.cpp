// Source Engine game/shared: C_PhysicsObject::SetPhysicsObjectNonnegativePair implementation.
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct PhysicsObjectPair
{
    u8 pad_00[0x90];
    f32 first;
    f32 second;
};
}

// @decomp va=0x140a892b0 symbol=SetPhysicsObjectNonnegativePair_140A892B0 status=cleaned name=C_PhysicsObject::SetPhysicsObjectNonnegativePair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetPhysicsObjectNonnegativePair_140A892B0(
    PhysicsObjectPair* object, const f32* first, const f32* second)
{
    if (first)
        object->first = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(*first)));
    if (second)
        object->second = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(0.0f), _mm_set_ss(*second)));
}
