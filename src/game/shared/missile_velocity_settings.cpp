#include <intrin.h>
#include "tier0/platform.h"

extern "C" const float g_UnitScale_1415BB7F4;

namespace
{
struct MissileSettings
{
    int values[4];
    float firstScale, secondScale;
    u32 flags;
};

inline void CopySettings(MissileSettings& out, const MissileSettings& in)
{
    const int initial = in.values[0];
    _ReadWriteBarrier();
    const float secondScale = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(in.secondScale), _mm_set_ss(1.0f)));
    const float firstScale = in.firstScale > g_UnitScale_1415BB7F4 ? in.firstScale : g_UnitScale_1415BB7F4;
    out.values[0] = initial;
    out.values[1] = in.values[1];
    out.values[2] = in.values[2];
    out.values[3] = in.values[3];
    out.flags = in.flags;
    _ReadWriteBarrier();
    out.firstScale = firstScale;
    out.secondScale = secondScale;
}
}

extern "C" void ScheduleMissileVelocity_140A068F0(unsigned char*, const unsigned*, const unsigned*);

// @decomp va=0x140a069f0 size=128 symbol=ClientMissile_InitSettings status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientMissile_InitSettings(unsigned char* self, const unsigned* first, const unsigned* second)
{
    ScheduleMissileVelocity_140A068F0(self, first, second);
    CopySettings(*reinterpret_cast<MissileSettings*>(self + 0x2894),
                 *reinterpret_cast<const MissileSettings*>(self + 0x1fe0));
}

extern "C" void ScheduleMissileVelocity_140FCA7D0(unsigned char*, const float*, const float*);

// @decomp va=0x140fca910 size=128 symbol=ServerMissile_InitSettings status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerMissile_InitSettings(unsigned char* self, const float* first, const float* second)
{
    ScheduleMissileVelocity_140FCA7D0(self, first, second);
    CopySettings(*reinterpret_cast<MissileSettings*>(self + 0x24f8),
                 *reinterpret_cast<const MissileSettings*>(self + 0x1ed8));
}
