// @decomp-flags /GA
// Prediction typedescription map for weapon entity state (61 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_140A2C600
{
struct FieldBinding
{
    u64 first, second;
    int index;
};

static FORCEINLINE FieldBinding MakeBinding(bool initial = false)
{
    if (initial) _ReadWriteBarrier();
    FieldBinding value;
    value.first = 0;
    value.second = 0;
    value.index = -1;
    return value;
}

struct __declspec(align(16)) TypeDesc
{
    s32         fieldType;
    const char* fieldName;
    s32         fieldOffset;
    u16         fieldSize;
    s32         flags;
    const char* externalName;
    void*       pSaveOps;
    FieldBinding binding;
    void*       embedded;
    s32         fieldSizeInBytes;
    u8          packed;
    s32         alignment;
    u64         operations;
    int         reserved1;
    float       tolerance;
    int         reserved2, reserved3;
    u16         tag;
    TypeDesc()
        : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0), alignment(-1), operations(0), reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map)
    {
        memset(&fieldSizeInBytes, 0, sizeof(TypeDesc) - offsetof(TypeDesc, fieldSizeInBytes));
    }

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int alignment, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(alignment), operations(0), reserved1(0), tolerance(error), reserved2(0), reserved3(0), tag(0) {}

};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
};

extern "C" DataMap g_DataMap_141723E50;
extern "C" DataMap g_DataMap_141722E60;
extern "C" DataMap g_DataMap_141723B90;
extern "C" DataMap g_DataMap_141723E10;
}
using namespace Prediction_140A2C600;

// @decomp va=0x140a2c600 symbol=GetPredictionMap_140A2C600 status=cleaned name=WeaponX_GetPredictionMap_140A2C600 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_140A2C600()
{
    static TypeDesc fields[] = {
        {},
        { 5, "m_nNextThinkTick", 0x50c, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_weaponOwner", 0x1300, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_ActiveState", 0x1330, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_worldModelIndexOverride", 0x1314, 1, 0x900, nullptr, 4, 4 },
        { 5, "m_iWorldModelIndex", 0x1318, 1, 0x900, nullptr, 4, 4 },
        { 5, "m_holsterModelIndex", 0x131c, 1, 0x900, nullptr, 4, 4 },
        { 5, "m_droppedModelIndex", 0x1320, 1, 0x900, nullptr, 4, 4 },
        { 16, "m_lastPrimaryAttack", 0x1304, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_nextReadyTime", 0x1308, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_nextPrimaryAttackTime", 0x130c, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_attackTimeThisFrame", 0x1310, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_flTimeWeaponIdle", 0x1340, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 5, "m_ammoInClip", 0x1334, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_ammoInStockpile", 0x1338, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_lifetimeShots", 0x133c, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_bInReload", 0x134a, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_weaponActivity", 0x132c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flNextEmptySoundTime", 0x29d0, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_bRemoveable", 0x29f6, 1, 0x2, nullptr, 1, 1 },
        { 5, "m_nIdealSequence", 0x1324, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_IdealActivity", 0x1328, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_localOrigin", 0x158, 1, 0x2480, nullptr, 12, 4 },
        { 5, "m_weapState", 0x1344, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_discarded", 0x1349, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_tossRelease", 0x1350, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_customActivity", 0x1354, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_customActivitySequence", 0x1358, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_customActivityOwner", 0x135c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_customActivityEndTime", 0x1360, 1, 0x100, nullptr, 4, 4 },
        { 8, "m_customActivityFlags", 0x1364, 1, 0x100, nullptr, 1, 1 },
        { 10, "m_playerData", 0x1368, 1, 0x6, &g_DataMap_141723E10 },
        { 6, "m_smartAmmoEnable", 0x1448, 1, 0x100, nullptr, 1, 1 },
        { 10, "m_smartAmmo", 0x1450, 1, 0x6, &g_DataMap_141723B90 },
        { 6, "m_needsReloadCheck", 0x1640, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_needsEmptyCycleCheck", 0x1641, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_skinOverride", 0x1644, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_skinOverrideIsValid", 0x1648, 1, 0x100, nullptr, 1, 1 },
        { 16, "m_chargeStartTime", 0x164c, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_chargeEndTime", 0x1650, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 1, "m_lastChargeFrac", 0x1654, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_lastRegenTime", 0x1658, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_cooldownEndTime", 0x165c, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 6, "m_stockPileWasDraining", 0x1660, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_weaponIsCharging", 0x1661, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_weaponChargeLevelIncreasedAnimPlaying", 0x1662, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_lastChargeLevel", 0x1664, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_chargeEnergyDepleteStepCounter", 0x1668, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_burstFireCount", 0x166c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_burstFireIndex", 0x1670, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_shotCount", 0x1674, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_sustainedDischargeEndTime", 0x1678, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 1, "m_sustainedLaserCurrentSpread", 0x167c, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_sustainedDischargeIsInPrimaryAttack", 0x1680, 1, 0x100, nullptr, 1, 1 },
        { 8, "m_sustainedLaserNextRandomSeed", 0x1681, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_modBitfieldFromPlayer", 0x1684, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_modBitfieldInternal", 0x1688, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_modBitfieldCurrent", 0x168c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_curSharedEnergyCost", 0x1690, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_grappleWeaponNeedsDryfire", 0x1694, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_scriptActivated", 0x1695, 1, 0x100, nullptr, 1, 1 },
        { 10, "m_SequenceTransitioner", 0xbc0, 1, 0x684, &g_DataMap_141722E60 },
    };
    g_DataMap_141723E50.dataNumFields = 61;
    g_DataMap_141723E50.dataDesc = fields + 1;
    return &g_DataMap_141723E50;
}
