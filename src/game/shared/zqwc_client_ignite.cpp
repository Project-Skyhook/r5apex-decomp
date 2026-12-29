// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>
#include <float.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Vec3 { float x, y, z; };
struct Collision { byte pad[0x28]; int flags; };
struct Parameters { void (*callback)(byte*); void* target; int index; };
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" void NotifyFlags_1407F12F0(Collision*);
extern "C" void Forward_14042C150(Vec3*, Vec3*);
extern "C" void Velocity_14061EF30(byte*, Vec3*);
extern "C" void Apply_1407D7180(Parameters*, byte*, Parameters, float, void*);
extern "C" void Schedule_1407D7290(byte*, float, void*);
extern "C" void ProjectileEffect_140A050C0(byte*);
extern "C" int Find_140A58480(const char*, const char*);
extern "C" void Fly_140A05F10(byte*);

static FORCEINLINE void SetSpeed(byte* self, float speed)
{
    Field<float>(self, 0x2570) = speed;
    Vec3 forward, velocity;
    Forward_14042C150(&Field<Vec3>(self, 0x164), &forward);
    velocity.x = forward.x * speed;
    velocity.y = forward.y * speed;
    velocity.z = forward.z * speed;
    Velocity_14061EF30(self, &velocity);
}

static FORCEINLINE void Install(byte* self, void (*callback)(byte*))
{
    Parameters params;
    params.callback = callback;
    params.target = nullptr;
    params.index = 0;
    Apply_1407D7180(&params, self, params, 0.f, nullptr);
}

// @decomp va=0x140a05310 symbol=MissileIgnite_140A05310 status=cleaned name=MissileIgnite subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileIgnite_140A05310(byte* self)
{
    self[0x452] = 4;
    self[0x453] = Field<int>(self, 0x200c) ? 3 : 0;
    Collision& collision = Field<Collision>(self, 0x458);
    int after = collision.flags & ~4;
    if (after != collision.flags)
    {
        int changed = collision.flags ^ after;
        collision.flags = after;
        if (changed & 0x80)
            NotifyFlags_1407F12F0(&collision);
    }
    float speed = Field<float>(self, 0x2258);
    speed = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(speed), _mm_set_ss(FLT_MIN)));
    Field<float>(self, 0x28ec) = Field<float>(g_ClientGlobals_14171F448, 0x10);
    float ignite;
    if (self[0x2490] && (ignite = Field<float>(self, 0x2254) / speed + Field<float>(self, 0x1324))
        > Field<float>(g_ClientGlobals_14171F448, 0x10))
    {
        SetSpeed(self, speed);
        float now = Field<float>(g_ClientGlobals_14171F448, 0x10);
        Install(self, MissileIgnite_140A05310);
        Schedule_1407D7290(self, ignite - now + Field<float>(g_ClientGlobals_14171F448, 0x10), nullptr);
        const char* name = Field<const char*>(self, 0x22f8);
        if (*name)
            Field<int>(self, 0x131c) = Find_140A58480("C_Missile::IgniteThink", name);
    }
    else
    {
        SetSpeed(self, Field<float>(self, 0x2884));
        Install(self, Fly_140A05F10);
        Schedule_1407D7290(self, Field<float>(g_ClientGlobals_14171F448, 0x10), nullptr);
        ProjectileEffect_140A050C0(self);
        if (self[0x2490] && *Field<const char*>(self, 0x22f8))
            Field<int>(self, 0x131c) = Find_140A58480("C_Missile::IgniteThink", Field<const char*>(self, 0x22e0));
    }
}
