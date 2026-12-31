// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/quaternion_multiply.h"

// @decomp va=0x14042e2f0 size=277 symbol=QuaternionMultiply_14042E2F0 status=cleaned name=QuaternionMultiply subsys=rendering
extern "C" DECOMP_NOINLINE void QuaternionMultiply_14042E2F0(const Quaternion& p, const Quaternion& q, Quaternion& qt)
{
    if (&p == &qt)
    {
        Quaternion tmp = p;
        QuaternionMultiply_14042E2F0(tmp, q, qt);
        return;
    }
    QuaternionMath::MultiplyDistinct(p, q, qt);
}
