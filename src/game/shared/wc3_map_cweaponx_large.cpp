// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: GetWeaponXDataMap implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140FEB500
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_14172C8F0;
extern "C" Map g_Map_14172CD70;
extern "C" Map g_Map_14172C470;
extern "C" byte g_SaveOps_1423A4D88[];
extern "C" byte g_SaveOps_1423A54C8[];
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140FFC660();
extern "C" void Input_140FFE0F0();
extern "C" void Input_140FFE630();
extern "C" void Input_140FFC650();
extern "C" void Input_140FFFCB0();
extern "C" void Input_14101F1D0();
}
using namespace EntityFields_140FEB500;

// @decomp va=0x140feb500 symbol=GetWeaponXDataMap status=cleaned name=GetWeaponXDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetWeaponXDataMap(char* storage)
{
    static Names names = { "CWeaponX", 8, nullptr, 0, 0, 0 };
    g_Map_14172C8F0.parent = &g_Map_141727E50;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_weaponOwner", 0x11f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastPrimaryAttack", 0x11f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextReadyTime", 0x11f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextPrimaryAttackTime", 0x11fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_attackTimeThisFrame", 0x1200, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_worldModelIndexOverride", 0x1204, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iWorldModelIndex", 0x1208, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_holsterModelIndex", 0x120c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_droppedModelIndex", 0x1210, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nIdealSequence", 0x1214, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_IdealActivity", 0x1218, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponActivity", 0x121c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ActiveState", 0x1220, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ammoInClip", 0x1224, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ammoInStockpile", 0x1228, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lifetimeShots", 0x122c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flTimeWeaponIdle", 0x1230, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weapState", 0x1234, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_allowedToUse", 0x1238, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_discarded", 0x1239, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bInReload", 0x123a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_forcedADS", 0x123c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_tossRelease", 0x1240, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_customActivity", 0x1244, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_customActivitySequence", 0x1248, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_customActivityOwner", 0x124c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_customActivityEndTime", 0x1250, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_customActivityFlags", 0x1254, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_playerData", 0x1258, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172CD70, 224, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_smartAmmoEnable", 0x1338, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_smartAmmo", 0x1340, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172C470, 496, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_needsReloadCheck", 0x1530, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_needsEmptyCycleCheck", 0x1531, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_skinOverride", 0x1534, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_skinOverrideIsValid", 0x1538, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_chargeStartTime", 0x153c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_chargeEndTime", 0x1540, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastChargeFrac", 0x1544, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastRegenTime", 0x1548, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_cooldownEndTime", 0x154c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_stockPileWasDraining", 0x1550, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponIsCharging", 0x1551, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponChargeLevelIncreasedAnimPlaying", 0x1552, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lastChargeLevel", 0x1554, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_chargeEnergyDepleteStepCounter", 0x1558, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_burstFireCount", 0x155c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_burstFireIndex", 0x1560, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_shotCount", 0x1564, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_sustainedDischargeEndTime", 0x1568, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedLaserCurrentSpread", 0x156c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_sustainedDischargeIsInPrimaryAttack", 0x1570, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_sustainedLaserNextRandomSeed", 0x1571, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_modBitfieldFromPlayer", 0x1574, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_modBitfieldInternal", 0x1578, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_modBitfieldCurrent", 0x157c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_curSharedEnergyCost", 0x1580, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_grappleWeaponNeedsDryfire", 0x1584, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_scriptActivated", 0x1585, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isLoadoutPickup", 0x1586, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_utilityEnt", 0x1588, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_projectileModelIndex", 0x158c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponNameIndex", 0x1590, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animModelIndexPredictingClientOnly", 0x1594, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animSequencePredictingClientOnly", 0x1598, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_shouldPlayIdleAnims", 0x159c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_oaActiveOverride", 0x15a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_weaponData", 0x15a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_weaponName", 0x15b0, 1, 0, nullptr, nullptr, nullptr, nullptr, 65, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_oaScriptOverrideIndices", 0x15f4, 32, 2, nullptr, nullptr, nullptr, nullptr, 128, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_weaponScriptCB_", 0x1678, 1, 2, nullptr, SaveOps(g_SaveOps_1423A4D88), nullptr, nullptr, 360, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_modVars", 0x17e0, 1, 0, nullptr, nullptr, nullptr, nullptr, 4432, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_latestActiveInventorySlot", 0x2930, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_tracerAttachment", 0x2934, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageSourceIdentifier", 0x293c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextEmptySoundTime", 0x2940, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ownerMuzzleAttachment", 0x2944, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_weaponInfoFileHandle", 0x2948, 1, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_activityModifierSymbolForName", 0x294a, 1, 2, nullptr, g_SaveOps_1423A54C8, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_activityModifierSymbolForNameIsSet", 0x294c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_adsIn", 0x294d, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_adsOut", 0x2950, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_idle", 0x2953, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_attack", 0x2956, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_oneHandedAdsIn", 0x2959, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_oneHandedAdsOut", 0x295c, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_oneHandedIdle", 0x295f, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_oneHandedAttack", 0x2962, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_cookWarningSoundActive", 0x2965, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bRemoveable", 0x2966, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_loopSoundActive_1p", 0x2967, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_loopSoundActive_3p", 0x2968, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_loopSoundActive_3pAsNPC", 0x2969, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_loopSoundLastAttackClockTime", 0x296c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_loopSoundLastAttackClockTimeWithFireDelay", 0x2970, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_loopSoundCurrentParity", 0x2974, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_loopSoundActiveParity_1p", 0x2978, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_tossPrepStartTime", 0x297c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevViewModelWpnStr", 0x2980, 1, 0, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevWorldModelWpnStr", 0x2982, 1, 0, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevHolsterModelWpnStr", 0x2984, 1, 0, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineWeaponHasAdjust", 0x2986, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineWeaponAdjustInitialPosition", 0x2988, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineWeaponAdjustInitialVelocity", 0x2994, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineWeaponAdjustHitTime", 0x29a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineWeaponAdjustHitPosition", 0x29a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineWeaponAdjustHitNormal", 0x29b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_shotCountAtFrameStart", 0x29bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isHolstering", 0x29c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedDischargeStartTime", 0x29c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedDischargeNextPulseTime", 0x29c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedLaserNextSpreadPatternX", 0x29cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedLaserNextSpreadPatternY", 0x29d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_sustainedLaserNextSpreadPatternIndex", 0x29d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_weaponOwnerPrevious", 0x29d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponOwnerPreviousWasNPC", 0x29dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_physicsAttacker", 0x29e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_forceReleaseFromServer", 0x29e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_smartAmmoNextWeapon", 0x29e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_smartAmmoPrevWeapon", 0x29f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_npcUseCheckTime", 0x29f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_npcUseCheckDist", 0x29fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlayerPickup", 0x2a00, 1, 22, "OnPlayerPickup", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnNPCPickup", 0x2a28, 1, 22, "OnNPCPickup", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnCacheInteraction", 0x2a50, 1, 22, "OnCacheInteraction", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "DefaultTouch"), 0, 1, 32, nullptr, nullptr, Input_140FFC660 },
        { 0, names.Get(storage, "FallThink"), 0, 1, 32, nullptr, nullptr, Input_140FFE0F0 },
        { 0, names.Get(storage, "Materialize"), 0, 1, 32, nullptr, nullptr, Input_140FFE630 },
        { 0, names.Get(storage, "SetPickupTouch"), 0, 1, 32, nullptr, nullptr, Input_140FFC650 },
        { 0, "InputHideWeapon", 0, 1, 8, "HideWeapon", nullptr, Input_140FFFCB0 },
        { 0, names.Get(storage, "ThrowWeaponThink"), 0, 1, 32, nullptr, nullptr, Input_14101F1D0 },
    };
    g_Map_14172C8F0.count = 130;
    g_Map_14172C8F0.fields = fields + 1;
    return &g_Map_14172C8F0;
}
