// @decomp-flags /GA
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace PredMaps_W9ClientA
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
        : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0),
          alignment(-1), operations(0), reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map)
    {
        memset(&fieldSizeInBytes, 0, sizeof(TypeDesc) - offsetof(TypeDesc, fieldSizeInBytes));
    }

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int align, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0),
          reserved1(0), tolerance(error), reserved2(0), reserved3(0), tag(0) {}
};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
};

extern "C" DataMap g_DataMap_14171F6F0;
extern "C" DataMap g_DataMap_14171FC30;
extern "C" DataMap g_DataMap_14171F740;
extern "C" DataMap g_DataMap_14171FC70;
extern "C" DataMap g_DataMap_14171FA60;
extern "C" DataMap g_DataMap_1417229C0;
} // namespace PredMaps_W9ClientA

using namespace PredMaps_W9ClientA;

// @decomp va=0x1405ffdd0 symbol=PredMapInit_BaseAnimatingOverlay status=matched name=PredMapInit<C_BaseAnimatingOverlay> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_BaseAnimatingOverlay()
{
    static TypeDesc fields[] = {
        {},
        { 10, "m_AnimOverlay", 0x1308, 9, 0x6, &g_DataMap_14171FC30 },
        { 5, "m_AnimOverlayCount", 0x13e0, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_currentFrameAnimatingOverlay.animOverlayIsActive", 0x1424, 9, 0x2400, nullptr, 9, 1 },
        { 5, "m_currentFrameAnimatingOverlay.animOverlayModelIndex", 0x149c, 9, 0x2400, nullptr, 36, 4 },
        { 5, "m_currentFrameAnimatingOverlay.animOverlaySequence", 0x14c0, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayCycle", 0x1598, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayStartTime", 0x1430, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayStartCycle", 0x1454, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayPlaybackRate", 0x1478, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayWeight", 0x14e4, 9, 0x2400, nullptr, 36, 4 },
        { 5, "m_currentFrameAnimatingOverlay.animOverlayOrder", 0x1508, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayAnimTime", 0x152c, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayFadeInDuration", 0x1550, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayFadeOutDuration", 0x1574, 9, 0x2400, nullptr, 36, 4 },
    };
    g_DataMap_14171F6F0.dataNumFields = 14;
    g_DataMap_14171F6F0.dataDesc = fields + 1;
    return &g_DataMap_14171F6F0;
}

// @decomp va=0x140604870 symbol=PredMapInit_BaseCombatCharacter status=matched name=PredMapInit<C_BaseCombatCharacter> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_BaseCombatCharacter()
{
    static TypeDesc fields[] = {
        {},
        { 10, "m_inventory", 0x16b0, 1, 0x6, &g_DataMap_14171FC70 },
        { 16, "m_phaseShiftTimeStart", 0x1790, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_phaseShiftTimeEnd", 0x1794, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_flNextAttack", 0x1680, 1, 0x100, nullptr, 4, 4 },
        { 8, "m_selectedWeapons", 0x1700, 2, 0x100, nullptr, 2, 1 },
        { 13, "m_latestPrimaryWeapons", 0x1704, 2, 0x100, nullptr, 8, 4 },
        { 13, "m_latestPrimaryWeaponsIndexZeroOrOne", 0x170c, 2, 0x100, nullptr, 8, 4 },
        { 8, "m_latestNonOffhandWeapons", 0x1714, 2, 0x100, nullptr, 2, 1 },
        { 8, "m_selectedOffhands", 0x1716, 3, 0x100, nullptr, 3, 1 },
        { 8, "m_selectedOffhandsPendingHybridAction", 0x1719, 3, 0x100, nullptr, 3, 1 },
        { 8, "m_lastCycleSlot", 0x171c, 1, 0x100, nullptr, 1, 1 },
        { 13, "m_latestMeleeWeapon", 0x1720, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_weaponPermission", 0x1724, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_weaponDelayEnableTime", 0x1728, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_weaponDisabledInScript", 0x172c, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_contextAction", 0x1764, 1, 0x100, nullptr, 4, 4 },
        { 8, "m_weaponDisabledFlags", 0x1751, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_hudInfo_visibilityTestAlwaysPasses", 0x1752, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_deathVelocity", 0x410, 1, 0x180, nullptr, 12, 4 },
        { 16, "m_lastFiredTime", 0x1684, 1, 0x500, nullptr, 4, 4 },
        { 13, "m_lastFiredWeapon", 0x1688, 1, 0x500, nullptr, 4, 4 },
        { 5, "m_sharedEnergyCount", 0x1690, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_sharedEnergyTotal", 0x1694, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_sharedEnergyLockoutThreshold", 0x1698, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_lastSharedEnergyRegenTime", 0x169c, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_sharedEnergyRegenRate", 0x16a0, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 1, "m_sharedEnergyRegenDelay", 0x16a4, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_lastSharedEnergyTakeTime", 0x16a8, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 13, "m_currentFrame.weaponGettingSwitchedOut", 0xc8, 2, 0x2000, nullptr, 8, 4 },
        { 6, "m_currentFrame.showActiveWeapon3p", 0xd0, 2, 0x2000, nullptr, 2, 1 },
        { 16, "m_raiseFromMeleeEndTime", 0x168c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_phaseShiftFlags", 0x750, 1, 0x100, nullptr, 4, 4 },
    };
    g_DataMap_14171F740.dataNumFields = 32;
    g_DataMap_14171F740.dataDesc = fields + 1;
    return &g_DataMap_14171F740;
}

// @decomp va=0x140614c70 symbol=PredMapInit_BaseEntity status=matched name=PredMapInit<C_BaseEntity> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_BaseEntity()
{
    static TypeDesc fields[] = {
        {},
        { 10, "m_Collision", 0x458, 1, 0x6, &g_DataMap_1417229C0 },
        { 8, "m_MoveType", 0x452, 1, 0x100, nullptr, 1, 1 },
        { 8, "m_MoveCollide", 0x453, 1, 0x100, nullptr, 1, 1 },
        { 3, "m_vecAbsVelocity", 0x140, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_vecVelocity", 0x41c, 1, 0x0, nullptr, 12, 4, 0.5f },
        { 5, "m_fEffects", 0x3ec, 1, 0x2, nullptr, 4, 4 },
        { 8, "m_nRenderMode", 0x451, 1, 0x100, nullptr, 1, 1 },
        { 8, "m_nRenderFX", 0x441, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_fFlags", 0x98, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_currentFrame.viewOffset", 0xb8, 1, 0x2000, nullptr, 12, 4, 0.25f },
        { 7, "m_currentFrame.modelIndex", 0xa8, 1, 0x2800, nullptr, 2, 2 },
        { 1, "m_flFriction", 0x434, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iTeamNum", 0x3f0, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_passThroughFlags", 0x404, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_passThroughThickness", 0x408, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_passThroughDirection", 0x40c, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_deathVelocity", 0x410, 1, 0x2, nullptr, 12, 4 },
        { 13, "m_hOwnerEntity", 0x43c, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_angNetworkAngles", 0x428, 1, 0x500, nullptr, 12, 4 },
        { 3, "m_vecAbsOrigin", 0x14c, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_angAbsRotation", 0x134, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_localOrigin", 0x158, 1, 0xa000, nullptr, 12, 4 },
        { 3, "m_localAngles", 0x164, 1, 0x2, nullptr, 12, 4 },
        { 13, "m_hGroundEntity", 0x3dc, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_vecAngVelocity", 0x128, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_vecBaseVelocity", 0x3d0, 1, 0x2, nullptr, 12, 4 },
        { 5, "m_iEFlags", 0x58, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flGravity", 0x3c8, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flProxyRandomValue", 0x3cc, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMaxspeed", 0x3e4, 1, 0x0, nullptr, 4, 4, 0.5f },
        { 5, "m_visibilityFlags", 0x3e8, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_bRenderWithViewModels", 0x440, 1, 0x100, nullptr, 1, 1 },
    };
    g_DataMap_14171FA60.dataNumFields = 32;
    g_DataMap_14171FA60.dataDesc = fields + 1;
    return &g_DataMap_14171FA60;
}
