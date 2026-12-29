// Weapons and combat: applies randomized view/weapon kick impulse to the owning player.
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
extern "C" byte* GetPlayer_1410193E0(byte*);
extern "C" Random g_Random_14241D000;
extern "C" int g_Seed_141725118;
extern "C" int MakeSeed_140C40FC0(int, int, int);
extern "C" float Zoom_140BEE700(byte*);
extern "C" void Punch_140BE7F90(byte*, const Vector&, const Vector&);

static FORCEINLINE float Kick(Random& random, const Axis& axis, int flipKey, int amountKey)
{
    int seed = MakeSeed_140C40FC0(g_Seed_141725118, flipKey, 0);
    random.Seed(seed);
    int flip = random.Integer(0, 1);
    seed = MakeSeed_140C40FC0(g_Seed_141725118, amountKey, 0);
    random.Seed(seed);
    using Fn = float(*)(Random*, float, float);
    Fn* table = *reinterpret_cast<Fn**>(&random);
    float fraction = table[2](&random, 0.f, 1.f);
    float min = axis.low * 0.5f;
    float max = axis.high * 0.5f;
    float offset = (max - min) * fraction + min;
    if (flip)
        offset *= -1.f;
    return offset + axis.base;
}

// @decomp va=0x141019b90 symbol=ApplyWeaponKick_141019B90 status=cleaned name=ApplyWeaponKick subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ApplyWeaponKick_141019B90(byte* weapon, float amount)
{
    byte* player = GetPlayer_1410193E0(weapon);
    if (player)
    {
        const Settings& data = *reinterpret_cast<Settings*>(weapon + 0x1ecc);
        float pitch = Kick(g_Random_14241D000, data.pitch, 0x434b5846, 0x77434b58);
        float yaw = Kick(g_Random_14241D000, data.yaw, 0x434b5946, 0x77434b59);
        float zoom = Zoom_140BEE700(player);
        float strength = ((data.zoomScale - 1.f) * zoom + 1.f) * amount;
        float a = strength * data.angleScale;
        float v = strength * data.velocityScale;
        Vector angles = {a * pitch, a * yaw, 0.f};
        Vector velocity = {v * pitch, v * yaw, 0.f};
        Punch_140BE7F90(player, angles, velocity);
    }
}


