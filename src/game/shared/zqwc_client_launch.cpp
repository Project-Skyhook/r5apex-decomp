// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace ClientWeaponLaunch
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};


struct Vec { float x, y, z; };
struct Motion
{
    byte header[8];
    Vec point;
    byte pad[12];
    Vec velocity;
    byte other[52];
    float fraction[4];
    byte tail[16];
};
struct Details
{
    Vec origin;
    float pad;
    Vec direction;
    byte other[52];
};
extern "C" Weapon* GetOwner_1407DBCC0(Weapon*);
extern "C" bool Build_140A4F8C0(Weapon*, Motion*, Details*);
extern "C" void VectorAngles_14042C5D0(Vec*, Vec*);
extern "C" void Angles_14061ECA0(Weapon*, Vec*);
extern "C" void Launch_140A1A480(Weapon*, Weapon*);

extern "C" float g_MinLength_163FEA524;

static FORCEINLINE float Abs(float x)
{
    return float(fabs((double)x));
}

static FORCEINLINE float Max(float x, float y)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(y)));
}

static FORCEINLINE void Copy(Vec& dest, const Vec& source)
{
    dest.x = source.x;
    dest.y = source.y;
    dest.z = source.z;
}

// @decomp va=0x140a52ed0 symbol=ClientLaunch_140A52ED0 status=matched name=ClientLaunch subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientLaunch_140A52ED0(Weapon* self, Weapon* weapon)
{
    Weapon* owner = GetOwner_1407DBCC0(weapon);
    if (!owner)
        return;
    owner->Field<volatile unsigned>(0x2a38) = self ? self->Field<unsigned>(8) : ~0u;
    owner->Field<unsigned>(0x2a3c) = ~0u;
    owner->Field<volatile int>(0x2a40) = 0;
    Motion motion;
    Details details;
    if (Build_140A4F8C0(weapon, &motion, &details) && motion.fraction[0] >= 0.f)
    {
        self->Field<int>(0x285c) = weapon->Field<int>(0x2a18);
        self->Field<int>(0x2860) = weapon->Field<int>(0x2a1c);
        self->Field<int>(0x2864) = weapon->Field<int>(0x2a20);
        self->Field<int>(0x2868) = weapon->Field<int>(0x2a24);
        self->Field<int>(0x286c) = weapon->Field<int>(0x2a28);
        self->Field<volatile int>(0x2870) = weapon->Field<int>(0x2a2c);
        self->Field<volatile float>(0x2874) = motion.fraction[0];
        self->Field<float>(0x2878) = motion.fraction[1];
        self->Field<float>(0x287c) = motion.fraction[2];
        self->Field<float>(0x2880) = motion.fraction[3];
        self->Field<int>(0x2884) = weapon->Field<int>(0x2a40);
        self->Field<int>(0x2888) = weapon->Field<int>(0x2a44);
        self->Field<int>(0x288c) = weapon->Field<int>(0x2a48);
        self->Field<int>(0x2854) = 1;
    }
    self->Field<unsigned>(0x394) |= 0x40000;
    Copy(self->Field<Vec>(0x283c), motion.point);
    Copy(self->Field<Vec>(0x2848), details.origin);
    Copy(self->Field<Vec>(0x2890), details.direction);
    self->Field<byte>(0x452) = 11;
    self->Field<byte>(0x453) = 0;
    float y = motion.velocity.y;
    float x = motion.velocity.x;
    float xy = Max(Abs(x), Abs(y));
    if (!(Max(xy, Abs(motion.velocity.z)) <= .01f) &&
        !(Max(xy, Abs(0.f)) <= .01f))
    {
        __m128 length = _mm_sqrt_ss(_mm_set_ss(x*x + y*y + 0.f));
        float scale = _mm_cvtss_f32(_mm_set_ss(1.f)) / _mm_cvtss_f32(_mm_max_ss(_mm_move_ss(_mm_setzero_ps(), length), _mm_load_ss(&g_MinLength_163FEA524)));
        Vec direction = {scale * x, scale * y, scale * 0.f};
        Vec angles;
        VectorAngles_14042C5D0(&direction, &angles);
        Angles_14061ECA0((Weapon*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)self)), &angles);
    }
    Launch_140A1A480(owner, self);
}
}


