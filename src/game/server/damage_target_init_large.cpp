// Server damage target initialization helper.
#include "tier0/platform.h"

namespace ServerDamage
{
struct Vector { float x, y, z; };
struct Entity { void* methods; u32 handle; };
struct DamageInfo
{
    u8 data[0x80];
    bool hasPosition;
    Vector position;
    u32 target;
};

extern Vector g_origin; // 0x167215060
extern "C" void InitDamage_140C37730(DamageInfo*, Entity*, Entity*, Entity*, u16,
    const Vector*, const Vector*, const Vector*, float, int);
}

using namespace ServerDamage;

// @decomp va=0x140c37ae0 symbol=InitTargetDamage_140C37AE0 status=cleaned name=InitTargetDamage subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitTargetDamage_140C37AE0(DamageInfo* info, Entity* target,
    Entity* inflictor, Entity* attacker, Entity* weapon, u16 source, const Vector*, const Vector*,
    const Vector*, float damage, int type)
{
    info->hasPosition = false;
    info->position.x = g_origin.x;
    info->position.y = g_origin.y;
    info->position.z = g_origin.z;
    info->target = target ? target->handle : 0xffffffff;
    InitDamage_140C37730(info, inflictor, attacker, weapon, source,
                        &g_origin, &g_origin, &g_origin, damage, type);
}
