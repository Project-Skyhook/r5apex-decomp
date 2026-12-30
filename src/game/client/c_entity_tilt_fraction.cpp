// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <math.h>
#include <intrin.h>

namespace
{
struct Config
{
    byte pad[0x14a0];
    float pitch, roll;
    byte tail[0x1ac8 - 0x14a8];
};
struct Entity
{
    struct Methods
    {
        void* reserved[9];
        const Vector& (*GetAngles)(Entity*);
    }* methods;
    byte pad[0x38c - 8];
    bool overridden;
    float value;
    byte gap[0x1a34 - 0x394];
    int index;
};
extern "C" Config* g_Config_16570C5C0;
}

// @decomp va=0x1405dd680 symbol=GetTiltFraction_1405DD680 status=cleaned name=GetTiltFraction subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetTiltFraction_1405DD680(Entity* self, float& out)
{
    out = self->value;
    if (self->overridden)
        return true;
    const auto& c = g_Config_16570C5C0[self->index];
    if (!(c.pitch > 0.0f || c.roll > 0.0f))
    {
        out = 0.0f;
        return false;
    }
    const auto& angles = self->methods->GetAngles(self);
    float roll = float(fabs(double(angles.z))) / c.roll;
    float pitch = float(fabs(double(angles.x))) / c.pitch;
    float fraction = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(pitch), _mm_set_ss(roll)));
    out = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fraction), _mm_set_ss(1.0f)));
    return true;
}
