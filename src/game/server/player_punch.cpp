// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "game/server/server_random.h"
#include "mathlib/fast_sincos.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace PlayerImpulse
{
using ServerRandom::g_Random_14241D000;

struct Player
{
    char pad[0x230];
    unsigned flags;
    char gap[0x338 - 0x234];
    Vector mins, maxs;
    char gap2[0x450 - 0x350];
    Vector origin;
};

extern "C" void EyeAngles_140BE0A20(Player*, Vector*);
extern "C" float g_Epsilon_163FEA524;
extern "C" void CalcAbsolutePosition_140D00790(Player*);
extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);
}

using namespace PlayerImpulse;

// @decomp va=0x140db97e0 size=936 symbol=CalculatePlayerPunch status=cleaned name=CalculatePlayerPunch subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* CalculatePlayerPunch(Player* self, Vector* out, Vector direction, float amount, float scale)
{
    Vector center = self->mins.Add(self->maxs).Scale(0.5f);
    if (byte(self->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(self);
    Vector delta = direction.Sub(center.Add(self->origin));
    Vector up;
    EyeAngles_140BE0A20(self, &up);
    Vector angles = up.Add({ 10, 0, 0 });
    Vector forward, right;
    AngleVectors_14042C3A0(angles, &forward, &right, &up);
    delta = delta.Sub(up.Scale(delta.Dot(up)));
    float squared = delta.Dot(delta);
    if (squared > 0.1f)
    {
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
        float inverse = _mm_cvtss_f32(_mm_set_ss(1.0f)) /
            _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_Epsilon_163FEA524)));
        delta = delta.Scale(inverse);
    }
    float angle = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, 0, 360);
    float magnitude = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, 0, scale);
    __m128 wave = MathLib::FastSinCos<true>(angle);
    float cosine = _mm_cvtss_f32(wave);
    float sine = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(wave), 0x55)));
    out->x = cosine * magnitude - delta.Dot(forward) * amount;
    out->y = delta.Dot(right) * amount + sine * magnitude;
    out->z = 0;
    out = reinterpret_cast<Vector*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(out))));
    return out;
}
