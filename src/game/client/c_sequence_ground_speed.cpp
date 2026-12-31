// @decomp-remove-flag /fp:fast

#include "mathlib/vector.h"
#include <xmmintrin.h>
#include <string.h>

namespace
{
struct ClientAnimating
{
    struct Methods
    {
        void* reserved[190];
        bool (*SkipSpeed)(ClientAnimating*);
    }* methods;
    byte reserved[0xf34 - 8];
    float pose[24];
};

extern "C" float GetBoneFloat_1405F9CF0(u8*, u8*, s32);
extern "C" void SequenceMovement_140B415D0(void*, int, const float*, Vector*);
}

// @decomp va=0x1405f99d0 symbol=SequenceGroundSpeed_1405F99D0 status=cleaned name=SequenceGroundSpeed subsys=client_entities
extern "C" DECOMP_NOINLINE float SequenceGroundSpeed_1405F99D0(ClientAnimating* entity, void* studioHeader, int sequence)
{
    if (!studioHeader)
        return 0.0f;

    if (entity->methods->SkipSpeed(entity))
        return 0.0f;

    const float duration = GetBoneFloat_1405F9CF0(reinterpret_cast<u8*>(entity), static_cast<u8*>(studioHeader), sequence);
    float speed = 0.0f;
    if (duration > 0.0f)
    {
        Vector movement;
        SequenceMovement_140B415D0(studioHeader, sequence, entity->pose, &movement);
        const float x = _mm_cvtss_f32(_mm_set_ss(movement.x));
        const float y = _mm_cvtss_f32(_mm_set_ss(movement.y));
        const float z = movement.z;
        float squared = x * x;
        squared += y * y;
        squared += z * z;
        const __m128 magnitude = _mm_sqrt_ss(_mm_set_ss(squared));
        float distance = _mm_cvtss_f32(magnitude);
        unsigned bits;
        memcpy(&bits, &distance, sizeof(bits));
        if ((bits & 0x7f800000u) != 0x7f800000u)
            speed = distance;
        speed /= duration;
    }
    return speed;
}
