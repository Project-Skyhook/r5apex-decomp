// @decomp-ltcg
// Applies randomized pitch and yaw impulses to the client player.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>


namespace
{
struct Vector { float x, y, z; };
struct Random
{
    virtual void Seed(int);
    virtual void Reserved();
    virtual float Uniform(float, float);
    virtual int Integer(int, int);
};
struct Axis { float base, high, low; };
struct Settings { Axis pitch, yaw; float angleScale, velocityScale, zoomScale; };
}
extern "C" byte* GetPlayer_140A56400(byte*);
extern "C" Random* g_Random_14D415020;
extern "C" int g_Seed_14171FB20;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" float Zoom_140865D90(byte*);

static FORCEINLINE float Kick(const Axis& axis, int flipKey, int amountKey)
{
    Random* random = g_Random_14D415020;
    random->Seed(MakeSeed_140C40FC0(g_Seed_14171FB20, flipKey, 0));
    int flip = random->Integer(0, 1);
    random = g_Random_14D415020;
    random->Seed(MakeSeed_140C40FC0(g_Seed_14171FB20, amountKey, 0));
    float fraction = random->Uniform(0.f, 1.f);
    float min = axis.low * 0.5f;
    float max = axis.high * 0.5f;
    float offset = (max - min) * fraction + min;
    if (flip)
        offset *= -1.f;
    return offset + axis.base;
}

// @decomp va=0x140a56da0 symbol=ApplyWeaponKick_140A56DA0 status=cleaned name=ApplyWeaponKick subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ApplyWeaponKick_140A56DA0(byte* weapon, float amount)
{
    byte* player = GetPlayer_140A56400(weapon);
    if (player)
    {
        const Settings& data = *reinterpret_cast<Settings*>(weapon + 0x1f5c);
        float pitch = Kick(data.pitch, 0x434b5846, 0x77434b58);
        float yaw = Kick(data.yaw, 0x434b5946, 0x77434b59);
        float zoom = Zoom_140865D90(player);
        float strength = ((data.zoomScale - 1.f) * zoom + 1.f) * amount;
        float a = strength * data.angleScale;
        float v = strength * data.velocityScale;
        Vector angles = {a * pitch, a * yaw, 0.f};
        Vector velocity = {v * pitch, v * yaw, 0.f};
        auto& punch = *reinterpret_cast<Vector*>(player + 0x20bc);
        auto& rotation = *reinterpret_cast<Vector*>(player + 0x20c8);
        rotation.x += angles.x * 20.f;
        rotation.y += angles.y * 20.f;
        rotation.z += angles.z * 20.f;
        punch.x += velocity.x;
        punch.y += velocity.y;
        punch.z += velocity.z;
    }
}
