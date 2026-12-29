// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine networksystem: EncodeSnapshotVector2 implementation.
#include "tier0/platform.h"

extern "C" void EncodeSnapshotFloat_140338D70(const void*, float, void*);

// @decomp va=0x140338e80 symbol=EncodeSnapshotVector2_140338E80 status=cleaned name=EncodeSnapshotVector2 subsys=network
extern "C" DECOMP_NOINLINE void EncodeSnapshotVector2_140338E80(
    void*, const float* vector, const void* encoding, void* output, void*, int* isZero)
{
    *isZero = vector[0] == 0.0f && vector[1] == 0.0f;
    EncodeSnapshotFloat_140338D70(encoding, vector[0], output);
    EncodeSnapshotFloat_140338D70(encoding, vector[1], output);
}
