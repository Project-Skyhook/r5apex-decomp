// Server CNPC_Gunship damage handling override.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct DamageInfo
{
    float magnitude;
    Vector force;
    Vector position;
    Vector reportedPosition;
    u32 inflictor;
    u32 attacker;
    u32 weapon;
    u16 source;
    u8 flags;
    struct Details { int payload[4]; } details;
    float damage;
    int type;
    float baseDamage;
    int hitGroup;
    int hitBox;
    u64 extra;
    int tag;
    float scale;
    float fraction;
    bool critical;
    int data74;
    int data78;
    int data7c;
};
#pragma pack(pop)

extern "C" float g_epsilon_163FEA524;
extern "C" void ApplyImpulse_140B5E6A0(void*, const Vector&);
extern "C" int BaseTakeDamage_140E86C30(void*, const DamageInfo&);
}

// @decomp va=0x140d70760 symbol=Gunship_TakeDamage_140D70760 status=cleaned name=CNPC_Gunship::Gunship_TakeDamage subsys=server_and_world
extern "C" DECOMP_NOINLINE int Gunship_TakeDamage_140D70760(void* self, const DamageInfo& info)
{
    DamageInfo copy;
    copy.magnitude = info.magnitude;
    copy.force = info.force;
    copy.position = info.position;
    copy.reportedPosition = info.reportedPosition;
    copy.inflictor = info.inflictor;
    copy.attacker = info.attacker;
    copy.weapon = info.weapon;
    copy.source = info.source;
    copy.flags = info.flags;
    copy.details = info.details;
    copy.fraction = info.fraction;
    copy.damage = info.damage;
    copy.type = info.type;
    copy.baseDamage = info.baseDamage;
    copy.hitGroup = info.hitGroup;
    copy.hitBox = info.hitBox;
    copy.extra = info.extra;
    copy.tag = info.tag;
    copy.scale = info.scale;
    copy.critical = info.critical;
    copy.data74 = info.data74;
    copy.data78 = info.data78;
    copy.data7c = info.data7c;

    Vector impulse = {info.magnitude * copy.force.x, info.magnitude * copy.force.y, info.magnitude * copy.force.z};
    float squared = impulse.x * impulse.x + impulse.y * impulse.y + impulse.z * impulse.z;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_epsilon_163FEA524)));
    impulse.x *= scale;
    impulse.y *= scale;
    impulse.z *= scale;
    impulse.x *= 30.0f;
    impulse.y *= 30.0f;
    impulse.z *= 30.0f;
    ApplyImpulse_140B5E6A0(self, impulse);
    return BaseTakeDamage_140E86C30(self, copy);
}
