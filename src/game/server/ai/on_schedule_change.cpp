// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/vector.h"
#include "tier0/index_bits.h"
#include "game/server/entity_handle_slot.h"
#include "game/server/entity_slot_handle.h"
#include "game/shared/weapon_grace_window.h"
#include <intrin.h>

namespace
{
struct Weapon
{
    byte pad[0x1234];
    int state;
    byte pad2[0x1551 - 0x1238];
    bool charging;
    byte pad3[0x221f - 0x1552];
    bool interrupt;
};
struct NavigationNode
{
    Vector position;
    byte pad[4];
    int owner;
    byte tail[0x4c - 0x14];
};
static_assert(sizeof(NavigationNode) == 0x4c, "Navigation node stride");

struct Inventory { byte pad[0x44]; unsigned active; };
struct Navigator { byte pad[0x158]; unsigned flags; };
struct Tactics { byte pad[16]; int index; };
struct Slot { byte pad[48]; int id; bool active; };
struct NPC
{
    struct Methods
    {
        void* slots[331];
        Inventory* (*GetInventory)(NPC*);
        void* more[361 - 332];
        float (*HullWidth)(NPC*);
    }* methods;
    byte pad[0x499 - 8];
    byte lifeState;
    byte pad2[0xdc0 - 0x49a];
    bool animating;
    byte pad3[0x17fc - 0xdc1];
    int animState;
    byte pad4[0x5980 - 0x1800];
    int* schedule;
    byte pad5[0x5a84 - 0x5988];
    int idealState;
    byte pad6[0x5b64 - 0x5a88];
    int sound;
    byte pad7[0x5bfc - 0x5b68];
    int flags;
    byte pad8[4];
    float moveWaitFinished;
    byte pad9[0x5c28 - 0x5c08];
    Navigator* navigator;
    byte pad10[0x5cd8 - 0x5c30];
    unsigned memory;
    byte pad11[0x5de0 - 0x5cdc];
    int squadSlot;
    byte pad12[0x5dff - 0x5de4];
    bool clearNodeOnFail, runningFromEnemy, retry;
    byte pad13[6];
    Tactics* tactics;
    byte pad14[16];
    byte regulator[32];
    bool forceShootOverlay;
    byte pad15[0x5e70 - 0x5e41];
    Vector originalSpace;
    byte pad16[0x5e88 - 0x5e7c];
    void* hintNode;
    byte pad17[0x5f08 - 0x5e90];
    unsigned meleeWeapon;
    byte pad18[0x5f30 - 0x5f0c];
    void* cover;
    byte pad19[0x5fac - 0x5f38];
    int coverCount;
    byte pad20[0x5fd8 - 0x5fb0];
    int battleLocation;
    byte pad21[0x63ff - 0x5fdc];
    bool allowPushDuringAnim;
};
extern "C" Vector g_Invalid_167215060;
extern "C" Slot g_Slots_165C4EC30[];
extern "C" void ResetRegulator_140F0C730(void*);
extern "C" void ResetNavigation_140F11180(Navigator*);
extern "C" void VacateSlot_140EDD280(NPC*);
extern "C" void OnListened_140E88A20(NPC*);
extern "C" void Unlock_140EFD7E0(void*, float);
extern "C" Weapon* GetWeapon_140B54990(NPC*);
extern "C" void SwitchWeapon_140B539D0(NPC*, int);
extern "C" void StopAnimation_140B468C0(NPC*);
extern "C" void StopCharge_141007750(Weapon*, int);
extern "C" void ClearCover_140EC0830(NPC*);
extern "C" NavigationNode* GetNavigationTargetNode(NPC*);
extern "C" Vector* GetPosition_140E900E0(NPC*, Vector*);

struct Globals { byte pad[0x28]; float m_flCurTime; };
extern "C" Globals* gpGlobals_14D4EC368;

static DECOMP_NOINLINE bool Weapon_IsInGraceWindow_Sv_140feab90(u8* self)
{
    return WeaponGraceWindow<0x153c, 0x1540, 0x1ccc, 0x1ca4>(self, gpGlobals_14D4EC368);
}

__forceinline Weapon* Resolve(unsigned value)
{
    return reinterpret_cast<Weapon*>(ServerHandles::SlotHandle{value}.Resolve<false>());
}
}

// @decomp va=0x140ea50c0 symbol=OnScheduleChange_140EA50C0 status=cleaned name=OnScheduleChange subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnScheduleChange_140EA50C0(NPC* npc)
{
    ResetRegulator_140F0C730(npc->regulator);
    ResetNavigation_140F11180(npc->navigator);
    npc->moveWaitFinished = 0;
    _ReadWriteBarrier();
    npc->originalSpace.x = g_Invalid_167215060.x;
    _ReadWriteBarrier();
    npc->originalSpace.y = g_Invalid_167215060.y;
    _ReadWriteBarrier();
    npc->originalSpace.z = g_Invalid_167215060.z;
    npc->clearNodeOnFail = false;
    if (npc->retry && !npc->runningFromEnemy)
        npc->retry = false;
    npc->runningFromEnemy = false;
    npc->allowPushDuringAnim = false;
    npc->navigator->flags &= ~64;
    if (npc->squadSlot != 7)
        VacateSlot_140EDD280(npc);
    Tactics* tactics = npc->tactics;
    if (tactics->index != -1)
    {
        g_Slots_165C4EC30[tactics->index].active = false;
        g_Slots_165C4EC30[tactics->index].id = -1;
        tactics->index = -1;
    }
    if (npc->sound)
    {
        npc->sound = 0;
        OnListened_140E88A20(npc);
    }
    if ((npc->memory & 0x400) && npc->hintNode)
    {
        Unlock_140EFD7E0(npc->hintNode, 0);
        npc->hintNode = nullptr;
    }
    const auto* inventory = npc->methods->GetInventory(npc);
    Weapon* active = Resolve(inventory->active);
    const u32 meleeHandle = IndexOps::ThroughCarry(npc->meleeWeapon);
    Weapon* melee = ServerHandles::ResolveSlot<Weapon>(meleeHandle, static_cast<u16>(meleeHandle));
    if (active == melee && GetWeapon_140B54990(npc))
        SwitchWeapon_140B539D0(npc, 0);
    if (npc->animating && npc->idealState != 6 && !npc->animState)
        StopAnimation_140B468C0(npc);
    active = Resolve(npc->methods->GetInventory(npc)->active);
    if (!npc->forceShootOverlay && !npc->lifeState && active &&
        (active->state == 5 || active->state == 6 ||
         Weapon_IsInGraceWindow_Sv_140feab90(reinterpret_cast<u8*>(active)) || active->charging) &&
        active->interrupt)
        StopCharge_141007750(active, 0);

    if (npc->flags & 0x2000000)
    {
        int* schedule = npc->schedule;
        if (schedule && (*schedule == 103 || *schedule == 104))
            ++npc->coverCount;
        else
            npc->coverCount = 0;
        if (npc->cover)
        {
            if (schedule)
            {
                switch (*schedule)
                {
                case 50:
                case 52:
                case 106:
                case 110:
                    goto checkBattleLocation;
                }
            }
            if (npc->schedule && *npc->schedule == 109)
                goto checkBattleLocation;
        }
        ClearCover_140EC0830(npc);
    }

checkBattleLocation:
    if (NavigationNode* battle = GetNavigationTargetNode(npc))
    {
        const float x = battle->position.x, y = battle->position.y;
        Vector temp;
        Vector* pos = GetPosition_140E900E0(npc, &temp);
        float dx = pos->x - x, dy = pos->y - y;
        float range = npc->methods->HullWidth(npc) * 4.0f;
        if (dy * dy + dx * dx > range * range)
        {
            if (NavigationNode* location = GetNavigationTargetNode(npc))
            {
                const uintptr_t owner = reinterpret_cast<uintptr_t>(&location->owner);
                *reinterpret_cast<int*>((owner + 1) & ~uintptr_t(3)) = -1;
            }
            npc->battleLocation = 0;
        }
    }
}
