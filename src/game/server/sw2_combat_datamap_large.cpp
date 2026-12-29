// Server BaseCombatCharacter datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140CCF530
{
struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" byte g_AnimEventOpsVtable_14150BC30[];

struct AnimEventOps
{
    void* vtable;
    AnimEventOps()
    {
        _ReadWriteBarrier();
        vtable = g_AnimEventOpsVtable_14150BC30;
    }
};

static FORCEINLINE void* SaveOps()
{
    static AnimEventOps ops;
    _ReadWriteBarrier();
    return &ops;
}
extern "C" Map g_Map_141727E10;
extern "C" Map g_Map_141727920;
extern "C" Map g_Map_141727640;
extern "C" Map g_Map_141727770;
extern "C" Map g_Map_1417278E0;
extern "C" void CleanupMap_1412831F0();

struct Registration
{
    Registration() { atexit(CleanupMap_1412831F0); }
};
}
using namespace EntityFields_140CCF530;

// @decomp va=0x140ccf530 symbol=GetBaseCombatCharacterDataMap status=cleaned name=GetBaseCombatCharacterDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetBaseCombatCharacterDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727920.parent = &g_Map_141727E10;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPreventWeaponPickup", 0x15b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_phaseShiftTimeStart", 0x15b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_phaseShiftTimeEnd", 0x15b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextAttack", 0x15bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastFiredTime", 0x15c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_lastFiredWeapon", 0x15c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_raiseFromMeleeEndTime", 0x15c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_nextFlamethrowerStatusEffectUpdateTime", 0x15cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_lastFlamethrowerStatusEffectInflictor", 0x15d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_lastFlamethrowerStatusEffectAttacker", 0x15d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_sharedEnergyCount", 0x15d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_sharedEnergyTotal", 0x15dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_sharedEnergyLockoutThreshold", 0x15e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastSharedEnergyRegenTime", 0x15e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sharedEnergyRegenRate", 0x15e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sharedEnergyRegenDelay", 0x15ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastSharedEnergyTakeTime", 0x15f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_eHull", 0x15f4, 1, 6, "HullType", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fieldOfViewCos", 0x15f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_HackedGunPos", 0x15fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_impactEnergyScale", 0x1608, 1, 14, "physdamagescale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_weaponDropInfo", 0x160c, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727640, 32, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_physicsMass", 0x162c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamageAccumulator", 0x1630, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevHealth", 0x1634, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_healthChangeRate", 0x1638, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_healthChangeAmount", 0x163c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_healthChangeStartTime", 0x1640, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastHealthChangeTime", 0x1644, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lastHitGroup", 0x1648, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lastDamageDir", 0x164c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lastDamageForce", 0x1658, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_deathPackage", 0x1664, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_deathDirection2DInverse", 0x1668, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_CurrentWeaponProficiency", 0x1674, 1, 6, "WeaponProficiency", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flEnemyAccurcyMultiplier", 0x1678, 1, 6, "EnemyAccuracyMultiplier", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_npcPriorityOverride", 0x167c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_healthPerSegment", 0x1680, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_inventory", 0x1688, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727770, 80, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_selectedWeapons", 0x16d8, 2, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_latestPrimaryWeapons", 0x16dc, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_latestPrimaryWeaponsIndexZeroOrOne", 0x16e4, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_latestNonOffhandWeapons", 0x16ec, 2, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_selectedOffhands", 0x16ee, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_selectedOffhandsPendingHybridAction", 0x16f1, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_lastCycleSlot", 0x16f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_weaponGettingSwitchedOut", 0x16f8, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_showActiveWeapon3p", 0x1700, 2, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponPermission", 0x1704, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_weaponDelayEnableTime", 0x1708, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_weaponDisabledFlags", 0x170c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hudInfo_visibilityTestAlwaysPasses", 0x170d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponDisabledInScript", 0x170e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_removeWeaponOnSelectSwitch", 0x1710, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_latestMeleeWeapon", 0x1714, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_doOffhandAnim", 0x1718, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_wantInventoryChangedScriptCall", 0x1719, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_doInventoryChangedScriptCall", 0x171a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_cloakReactEndTime", 0x171c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_tethers", 0x1720, 2, 2, nullptr, nullptr, nullptr, &g_Map_1417278E0, 40, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_titanSoul", 0x1770, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lastFootstepDamagePos", 0x1774, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_lastFootstepDamageOnGround", 0x1780, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_muzzleAttachment", 0x1784, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponHandAttachment", 0x178c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponAltHandAttachment", 0x1790, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevNearestNode", 0x1794, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nearestNode", 0x1798, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nearestNodeCheckTime", 0x179c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_nearestNodeCheckPos", 0x17a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nearestPolyRef", 0x17ac, 5, 2, nullptr, nullptr, nullptr, nullptr, 20, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_nearestPolyCheckPos", 0x17c0, 5, 2, nullptr, nullptr, nullptr, nullptr, 60, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_contextAction", 0x17fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_weaponAnimEvents", 0x1800, 1, 2, nullptr, SaveOps(), nullptr, nullptr, 16648, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_targetInfoIconName", 0x5908, 64, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_titanStepDamage", 0x5948, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_latest3pWeaponGettingEquipped", 0x594c, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727920.count = 77;
    g_Map_141727920.fields = fields + 1;
    return &g_Map_141727920;
}
