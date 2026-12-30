// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" u32 g_MaxDistanceOffset_142387588;
extern "C" u32 g_DistanceOverrideOffset_142387200;
extern "C" bool Player_CheckMoveCone_140866610(void* player);
extern "C" float GetMovementScale_14081D8D0(void* obj);
extern "C" float GetMovementPenalty_14081D800(void* obj);

// @decomp va=0x140806be0 symbol=MoveHelper_CalcScale_140806BE0 status=cleaned name=MoveHelper_CalcScale subsys=client_entities
extern "C" DECOMP_NOINLINE float MoveHelper_CalcScale_140806BE0(u8* self, float dist)
{
    float maxDist = *reinterpret_cast<float*>(*reinterpret_cast<u8**>(self + 0x18) + g_MaxDistanceOffset_142387588);
    if (maxDist < 0.0f)
        return 0.0f;
    u8* player = *reinterpret_cast<u8**>(self + 0x08);
    if (Player_CheckMoveCone_140866610(player))
    {
        u8* directionOwner = *reinterpret_cast<u8**>(self + 0x08);
        u8* moveInput = *reinterpret_cast<u8**>(self + 0x10);
        const u64 inputAddress = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(moveInput)));
        u8* movement = reinterpret_cast<u8*>(inputAddress);
        float dot = *reinterpret_cast<float*>(directionOwner + 0x2670) * *reinterpret_cast<float*>(movement + 0x7c)
                  + *reinterpret_cast<float*>(directionOwner + 0x266c) * *reinterpret_cast<float*>(movement + 0x78)
                  + *reinterpret_cast<float*>(directionOwner + 0x2674) * *reinterpret_cast<float*>(movement + 0x80);
        if (dot < -0.1f)
            return 0.0f;
    }
    if ((*reinterpret_cast<u8**>(self + 0x18))[g_DistanceOverrideOffset_142387200])
        maxDist = 100.0f;
    const __m128 zero = _mm_set_ss(0.0f);

    const float clampedDistance = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(dist), zero));
    if (clampedDistance >= maxDist)
        return GetMovementScale_14081D8D0(self);
    const float penalty = GetMovementPenalty_14081D800(self);
    const float scaleFactor = 1.0f - penalty * (1.0f - clampedDistance / maxDist);
    return GetMovementScale_14081D8D0(self) * scaleFactor;
}
