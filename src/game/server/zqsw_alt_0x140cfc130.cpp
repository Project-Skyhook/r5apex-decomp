// Server: blends a local transform toward global origin and angles.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals { byte pad[16]; float time; byte gap[0x78 - 20]; short* flags; };
extern Globals* g_Globals_14D4EC368;

struct Vector { float x, y, z; };
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x2d8 - 0x5a];
    float start, end;
    Vector position, angles;
    template<class T>
    FORCEINLINE void Set(T& __restrict target, const T& value)
    {
        if (target != value)
        {
            if (index != -1)
                _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
            target = value;
        }
    }
};

extern "C" Vector g_Origin_167215060;
extern "C" Vector g_Angles_167215070;
extern "C" void SetLocalTransform_140D02400(Entity*, const Vector*, const Vector*);
}

// @decomp va=0x140cfc130 symbol=BlendLocalTransform_140CFC130 status=cleaned name=BlendLocalTransform subsys=server_and_world
extern "C" DECOMP_NOINLINE void BlendLocalTransform_140CFC130(Entity* self)
{
    if (self->end > self->start)
    {
        if (self->end > g_Globals_14D4EC368->time)
        {
            float t = (g_Globals_14D4EC368->time - self->start) / (self->end - self->start);
            t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_setzero_ps()));
            float scale = 1.0f - (3.0f - (t + t)) * (t * t);
            Vector origin = {scale * self->position.x, scale * self->position.y, scale * self->position.z};
            Vector angles = {scale * self->angles.x, scale * self->angles.y, scale * self->angles.z};
            SetLocalTransform_140D02400(self, &origin, &angles);
        }
        else
            SetLocalTransform_140D02400(self, &g_Origin_167215060, &g_Angles_167215070);
        self->Set(self->start, g_Globals_14D4EC368->time);
        float lower = self->start * 0.5f;
        float next = self->start - 0.5f;
        self->Set(self->end, _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(next), _mm_set_ss(lower))));
    }
}
