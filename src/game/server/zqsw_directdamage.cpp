// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// @decomp-ltcg
// Apply radial damage from a server damage definition.
#include "tier0/platform.h"
namespace DirectDamage
{
struct Vector { float x, y, z; };
struct Damage
{
    float force, scale;
    float extra, other;
    Vector origin;
    byte gap[0x48 - 0x1c];
    float fraction;
    byte gap2[0x5c - 0x4c];
    int flags, definition;
    byte gap3[4];
    float value;
    byte tail[0x80 - 0x6c];
};
extern "C" int flags_14D4E6F6C;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void InitDamage_140C37940(Damage*, void*, void*, float, int);
extern "C" void Radius_140CDCCB0(Damage*, const Vector&, float, float, void*, void*, int, int, s64);
// The callee does not read argument eight. Retain the slot for the realm mask.
static DECOMP_NOINLINE void Apply(Damage* info, const Vector& origin, float radius, float falloff, void* ignore, void* exclude, int mask, int, s64 realms)
{
    Radius_140CDCCB0(info, origin, radius, falloff, ignore, exclude, mask, 0, realms);
}
}
using namespace DirectDamage;


extern "C" char nearWarning_141511A10[];
extern "C" char farWarning_141511A40[];
extern "C" char rangeWarning_141511A68[];
// @decomp va=0x140d49f00 symbol=DirectDamage_140D49F00 status=cleaned name=RadiusDamage_Direct subsys=server_and_world
extern "C" DECOMP_NOINLINE void DirectDamage_140D49F00(const Vector& origin, void* attacker, void* inflictor, float amount, float minimum, float falloff, float radius, int flags, float value, float force, int damageFlags, int id)
{
    if (0.f > falloff)
    {
        Warning_1408DDB70(nearWarning_141511A10);
        return;
    }
    if (0.f >= radius)
    {
        Warning_1408DDB70(farWarning_141511A40);
        return;
    }
    if (falloff > radius)
    {
        Warning_1408DDB70(rangeWarning_141511A68);
        return;
    }
    if (0.f >= amount)
        return;
    int type = 0x20;
    if (flags & 16)
        type |= 0x40;
    if (flags & 32)
        type |= 0x80;
    Damage info;
    InitDamage_140C37940(&info, inflictor, attacker, amount, type);

    info.definition = id;
    info.value = value;
    if (minimum >= 0.f && amount > 0.f)
        info.fraction = minimum / amount;
    info.flags = damageFlags | flags_14D4E6F6C;
    info.origin.x = origin.x;
    info.origin.y = origin.y;
    info.origin.z = origin.z;
    info.force = force;
    info.scale = 1.0f;
    info.extra = info.other = 0.f;
    int mask = !(flags & 2) ? 0x6404013 : 0x420b;
    Apply(&info, origin, radius, falloff, nullptr, (flags & 1) ? attacker : nullptr, mask, 0, -1);
}
extern "C" __declspec(dllexport) void ApplyDirectRadius(Damage* info, const Vector& origin, float radius, float falloff, void* ignore, void* exclude, int mask, s64 realms)
{
    Apply(info, origin, radius, falloff, ignore, exclude, mask, 0, realms);
}
