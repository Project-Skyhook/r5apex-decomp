// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Vec3 { float x, y, z; };
extern "C" volatile Vec3 g_Zero_167215060;
extern "C" byte* g_Gravity_14231ED78;
extern "C" void Launch_140A460C0(byte*, byte*, Vec3*, Vec3*);
extern "C" Vec3* Velocity_140A52C90(byte*, Vec3*, Vec3*);

static FORCEINLINE void Clear(volatile Vec3& dest)
{
    dest.x = g_Zero_167215060.x;
    dest.y = g_Zero_167215060.y;
    dest.z = g_Zero_167215060.z;
}

// @decomp va=0x1409e9100 symbol=ProjectilePrediction_1409E9100 status=cleaned name=ProjectilePrediction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectilePrediction_1409E9100(byte* self, byte* owner, byte* weapon)
{
    Field<byte*>(self, 0) = weapon;
    Launch_140A460C0(weapon, owner, &Field<Vec3>(self, 8), &Field<Vec3>(self, 0x14));
    Vec3 temp;
    Vec3& speed = Field<Vec3>(self, 0x20);
    Vec3* start = Velocity_140A52C90(weapon, &temp, &Field<Vec3>(self, 0x14));
    float x = start->x;
    speed.x = x;
    speed.y = start->y;
    speed.z = start->z;
    if (weapon[0x1ca4])
    {
        float z = Field<float>(self, 0x28);
        speed.x = x - Field<float>(owner, 0x3d0);
        speed.y = Field<float>(self, 0x24) - Field<float>(owner, 0x3d4);
        speed.z = z - Field<float>(owner, 0x3d8);
    }
    float duration = Field<float>(weapon, 0x1c94);
    if (duration == 0.f)
    {
        Field<float>(self, 0x2c) = 3.f;
    }
    else
        Field<float>(self, 0x2c) = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(duration), _mm_set_ss(2.f)));
    Field<byte*>(self, 0x30) = owner;
    byte*& gravity = g_Gravity_14231ED78;
    Field<float>(self, 0x38) = -(Field<float>(weapon, 0x1cc0) * Field<float>(gravity, 0x68));
    self[0x3c] = weapon[0x25b0];
    Field<int>(self, 0x40) = Field<int>(weapon, 0x25b4);
    Field<volatile int>(self, 0x44) = Field<int>(weapon, 0x1c20);
    Clear(Field<Vec3>(self, 0x48));
    Clear(Field<Vec3>(self, 0x54));
    Field<volatile float>(self, 0x60) = -1.f;
    Clear(Field<Vec3>(self, 0x64));
    Clear(Field<Vec3>(self, 0x70));
}
