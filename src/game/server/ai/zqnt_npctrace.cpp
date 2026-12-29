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


struct Entity
{
    byte pad[8];
    unsigned handle;
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[0x30 - 12];
};
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[handle & 65535];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}

struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0x4a4 - 0x5a];
    bool takeDamage;
    byte pad3[3];
    unsigned invulnerable;
    byte pad4[0xb1c - 0x4ac];
    int hitBox;
    byte pad5[0x1648 - 0xb20];
    int hitGroup;
};
struct Trace
{
    byte pad[0x32];
    short hitGroup, hitBox;
};
struct ChangeList
{
    byte pad[0x40];
    short flags[1];
};
struct Globals
{
    byte pad[0x78];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void AddMultiDamage_140C380A0(DamageInfo*, NPC*);
}

// @decomp va=0x140e87580 symbol=NPCTraceAttack_140E87580 status=cleaned name=NPCTraceAttack subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPCTraceAttack_140E87580(NPC* npc, const DamageInfo& info, const Vector&, Trace* trace)
{
    if (npc->invulnerable > 0 || !npc->takeDamage)
        return;

    DamageInfo copy;
    copy.magnitude = info.magnitude;
    copy.force = info.force;
    copy.position = info.position;
    copy.reportedPosition = info.reportedPosition;
    copy.attacker = info.attacker;
    copy.weapon = info.weapon;
    copy.source = info.source;
    copy.flags = info.flags;
    copy.details = info.details;
    _mm_store_ss(&copy.fraction, _mm_load_ss(&info.fraction));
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

    npc->hitGroup = trace->hitGroup;
    int box = trace->hitBox;
    if (npc->hitBox != box)
    {
        if (npc->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[npc->index], 0x200);
        npc->hitBox = box;
    }
    Entity* source;
    if (Resolve(info.inflictor))
    {
        Entry& entry = g_Entities_14241F1A8[info.inflictor & 65535];
        source = entry.serial == info.inflictor >> 16 ? entry.entity : nullptr;
    }
    else
    {
        unsigned handle = info.attacker;
        if (handle != ~0u)
        {
            Entry& entry = g_Entities_14241F1A8[u16(handle)];
            source = entry.serial == handle >> 16 ? entry.entity : nullptr;
        }
        else
            source = nullptr;
    }
    copy.inflictor = source ? source->handle : ~0u;
    AddMultiDamage_140C380A0(&copy, npc);
}
