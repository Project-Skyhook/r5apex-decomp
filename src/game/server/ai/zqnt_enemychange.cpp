#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        memcpy(&position, &rhs.position, sizeof(position));
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct NPC;
struct Weapon
{
    byte pad[0x276c];
    int type;
};
struct Entry
{
    Weapon* weapon;
    unsigned serial;
    byte pad[36];
};
struct AimTarget
{
    struct Methods
    {
        void* slots[280];
        bool (*IsValid)(AimTarget*, NPC*, Weapon*, int);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[49];
        AimTarget* (*GetTarget)(Entity*);
    }* methods;
    unsigned handle;
};
struct NPC
{
    byte pad[0x5cd8];
    unsigned memory;
    byte pad2[0x5d14 - 0x5cdc];
    float nextMelee, nextAlt;
    int meleeCombo;
    byte pad3[0x5e20 - 0x5d20];
    byte moveAndShoot[0x5ef8 - 0x5e20];
    float twitchAllowed, lockTime;
    byte pad4[4];
    unsigned smartWeapon;
    byte pad5[0x5f4c - 0x5f08];
    float timers[2];
    byte pad6[0x6008 - 0x5f54];
    Output foundEnemy;
    byte pad7[0x60f8 - 0x6030];
    Output lostEnemy;
    byte pad8[0x6170 - 0x6120];
    Output lostPlayer;
    byte pad9[0x63f5 - 0x6198];
    bool validSmartTarget;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Random
{
    struct Methods
    {
        void* slots[2];
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
struct ConVar
{
    byte pad[0x68];
    float value;
};
extern "C" Random g_Random_14241D000;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" ConVar* g_TwitchDelay_1427C3C98;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, NPC*, float);
extern "C" void SetOutput_140F35AD0(Output*, unsigned*, NPC*, NPC*);
extern "C" void ResetLock_141018470(Weapon*, bool, bool);
extern "C" void ClearTarget_141045910(Weapon*, Entity*);
extern "C" void EndMoveAndShoot_140F0C730(void*);

FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[u16(handle)];
    if (entry.serial != (handle >> 16))
        return nullptr;
    return entry.weapon;
}

FORCEINLINE void FireEmpty(Output* output, Entity* activator, NPC* caller)
{
    Variant value;
    Fire_140D0D140(output, value, activator, caller, 0.0f);
}
}

// @decomp va=0x140ea4490 symbol=OnEnemyChanged_140EA4490 status=cleaned name=OnEnemyChanged subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnEnemyChanged_140EA4490(NPC* npc, Entity* oldEnemy, Entity* enemy)
{
    unsigned player;
    _addcarry_u32(0, 0, npc->memory & 0x10000, &player);
    if (npc->memory & 0x18000)
    {
        if (player)
            FireEmpty(&npc->lostPlayer, oldEnemy, npc);
        FireEmpty(&npc->lostEnemy, oldEnemy, npc);
        npc->memory &= ~0x18000u;
    }
    npc->validSmartTarget = false;
    if (enemy)
    {
        float delay = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, 0, g_TwitchDelay_1427C3C98->value);
        npc->twitchAllowed = delay + gpGlobals_14D4EC368->curtime;
        unsigned handle = enemy->handle;
        SetOutput_140F35AD0(&npc->foundEnemy, &handle, npc, npc);
        npc->meleeCombo = 0;
        npc->nextAlt = 0;
        npc->nextMelee = 0;
        _ReadWriteBarrier();
        if (Weapon* weapon = Resolve(npc->smartWeapon))
        {
            npc->memory &= ~0x100u;
            npc->lockTime = 0;
            ResetLock_141018470(weapon, true, true);
            ClearTarget_141045910(weapon, oldEnemy);
            if (AimTarget* target = enemy->methods->GetTarget(enemy))
                npc->validSmartTarget = target->methods->IsValid(target, npc, weapon, weapon->type);
        }
    }
    npc->timers[0] = npc->timers[1] = 0;
    EndMoveAndShoot_140F0C730(npc->moveAndShoot);
}

