// @decomp-flags /GA
// Client entity prediction datamap registration helpers.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// ===========================================================================
namespace ClientPredMaps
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
} // namespace ClientPredMaps

namespace ClientPredMaps
{

// @decomp va=0x1405ffdd0 symbol=PredMapInit_BaseAnimatingOverlay status=cleaned name=PredMapInit<C_BaseAnimatingOverlay> subsys=client_entities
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

// @decomp va=0x140604870 symbol=PredMapInit_BaseCombatCharacter status=cleaned name=PredMapInit<C_BaseCombatCharacter> subsys=client_entities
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

// @decomp va=0x140614c70 symbol=PredMapInit_BaseEntity status=cleaned name=PredMapInit<C_BaseEntity> subsys=client_entities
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
} // namespace ClientPredMaps

// ===========================================================================
namespace ClientPredMapsExt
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

extern "C" DataMap g_DataMap_14171F4D0;
extern "C" DataMap g_DataMap_14171F510;
extern "C" DataMap g_DataMap_14171F550;
extern "C" DataMap g_DataMap_14171F670;
extern "C" DataMap g_DataMap_14171F780;
extern "C" DataMap g_DataMap_14171F960;
extern "C" DataMap g_DataMap_14171F9A0;
extern "C" DataMap g_DataMap_14171FAA0;
extern "C" DataMap g_DataMap_14171FB30;
extern "C" DataMap g_DataMap_14171FBF0;
extern "C" DataMap g_DataMap_14171FD00;
extern "C" DataMap g_DataMap_14171FDB0;
extern "C" DataMap g_DataMap_141722E60;
extern "C" DataMap g_DataMap_141723560;
extern "C" DataMap g_DataMap_141723D90;
extern "C" DataMap g_DataMap_141723DD0;
} // namespace ClientPredMapsExt

namespace ClientPredMapsExt
{

// @decomp va=0x140657730 symbol=PredMapInit_140657730 status=cleaned name=PredMapInit<C_Player> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140657730()
{
    static TypeDesc fields[] = {
        {},
        { 13, "m_pMoveParent", 0x118, 1, 0x2000, nullptr, 4, 4 },
        { 10, "m_Local", 0x1a30, 1, 0x6, &g_DataMap_14171FBF0 },
        { 10, "pl", 0x2118, 1, 0x6, &g_DataMap_14171F780 },
        { 5, "m_ammoPoolCapacity", 0x219c, 1, 0x100, nullptr, 4, 4 },
        { 10, "m_melee", 0x2c70, 1, 0x6, &g_DataMap_141723DD0 },
        { 10, "m_grapple", 0x2770, 1, 0x6, &g_DataMap_141723D90 },
        { 6, "m_grappleActive", 0x2800, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_fFlags", 0x98, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_nNextThinkTick", 0x50c, 1, 0x0, nullptr, 4, 4 },
        { 3, "m_vecBaseVelocity", 0x3d0, 1, 0x100, nullptr, 12, 4, 0.0500000007f },
        { 5, "m_nButtons", 0x25e4, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_nImpulse", 0x25e8, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flStepSoundTime", 0x25f0, 1, 0x0, nullptr, 4, 4 },
        { 5, "m_flPhysics", 0x25ec, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_afButtonLast", 0x25d8, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_afButtonPressed", 0x25dc, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_afButtonReleased", 0x25e0, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flFriction", 0x434, 1, 0x180, nullptr, 4, 4 },
        { 6, "m_dodging", 0x3094, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_dodgingInAir", 0x30ee, 1, 0x100, nullptr, 1, 1 },
        { 16, "m_lastDodgeTime", 0x3098, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_wallClimbSetUp", 0x276c, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_wallHanging", 0x276d, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_wallHangTime", 0x26e4, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_duckState", 0x262c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_leanState", 0x2630, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_doingHalfDuck", 0x2634, 1, 0x0, nullptr, 1, 1 },
        { 6, "m_canStand", 0x2635, 1, 0x100, nullptr, 1, 1 },
        { 3, "m_StandHullMin", 0x2638, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_StandHullMax", 0x2644, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_DuckHullMin", 0x2650, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_DuckHullMax", 0x265c, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_upDir", 0x266c, 1, 0x100, nullptr, 12, 4, 0.00999999978f },
        { 3, "m_upDirPredicted", 0x2678, 1, 0x100, nullptr, 12, 4, 0.00999999978f },
        { 3, "m_lastWallRunStartPos", 0x2684, 1, 0x100, nullptr, 12, 4 },
        { 6, "m_fIsSprinting", 0x2604, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_fIsWalking", 0x2605, 1, 0x2, nullptr, 1, 1 },
        { 16, "m_damageImpulseNoDecelEndTime", 0x261c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_sprintStartedTime", 0x2608, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_sprintStartedFrac", 0x260c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_sprintEndedTime", 0x2610, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_sprintEndedFrac", 0x2614, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_stickySprintStartTime", 0x2618, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_bIsStickySprinting", 0x2824, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_fStickySprintMinTime", 0x25f8, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_bPlayedSprintStartEffects", 0x25fc, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_flTimeAllSuitDevicesOff", 0x25f4, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_wallRunCount", 0x2690, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_wallRunWeak", 0x2694, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_shouldBeOneHanded", 0x2695, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_oneHandFraction", 0x2698, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_animAimPitch", 0x269c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_animAimYaw", 0x26a0, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_wallRunPushAwayTime", 0x26a4, 1, 0x2, nullptr, 4, 4 },
        { 16, "m_wallrunRetryTime", 0x26b0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_wallrunRetryPos", 0x26b4, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_wallrunRetryNormal", 0x26c0, 1, 0x2, nullptr, 12, 4 },
        { 16, "m_wallRunStartTime", 0x307c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_wallRunClearTime", 0x3080, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_traversalType", 0x26ec, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_traversalState", 0x26e8, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_traversalBegin", 0x26f0, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_traversalMid", 0x26fc, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_traversalEnd", 0x2708, 1, 0x100, nullptr, 12, 4 },
        { 1, "m_traversalMidFrac", 0x2714, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_traversalForwardDir", 0x2718, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_traversalRefPos", 0x2724, 1, 0x100, nullptr, 12, 4 },
        { 1, "m_traversalProgress", 0x2730, 1, 0x100, nullptr, 4, 4, 0.00999999978f },
        { 10, "m_currentFramePlayer.statusEffectsTimedPlayerCUR", 0x1d20, 10, 0x6, &g_DataMap_14171FB30 },
        { 10, "m_currentFramePlayer.statusEffectsEndlessPlayerCUR", 0x1e10, 10, 0x6, &g_DataMap_14171F510 },
        { 1, "m_currentFramePlayer.m_traversalAnimProgress", 0x1eb4, 1, 0x2000, nullptr, 4, 4, 0.00999999978f },
        { 5, "m_currentFramePlayer.m_ammoPoolCount", 0x1ec8, 8, 0x2000, nullptr, 32, 4 },
        { 3, "m_currentFrameLocalPlayer.m_vecPunchBase_Angle", 0x20a4, 1, 0x2000, nullptr, 12, 4 },
        { 3, "m_currentFrameLocalPlayer.m_vecPunchBase_AngleVel", 0x20b0, 1, 0x2000, nullptr, 12, 4 },
        { 3, "m_currentFrameLocalPlayer.m_vecPunchWeapon_Angle", 0x20bc, 1, 0x2000, nullptr, 12, 4 },
        { 1, "m_currentFrameLocalPlayer.m_vecPunchWeapon_AngleVel.x", 0x20c8, 1, 0x2000, nullptr, 4, 4 },
        { 1, "m_currentFrameLocalPlayer.m_vecPunchWeapon_AngleVel.y", 0x20cc, 1, 0x2000, nullptr, 4, 4 },
        { 1, "m_currentFrameLocalPlayer.m_vecPunchWeapon_AngleVel.z", 0x20d0, 1, 0x2000, nullptr, 4, 4 },
        { 4, "m_currentFrameLocalPlayer.m_localGravityRotation", 0x2104, 1, 0x2000, nullptr, 16, 4 },
        { 16, "m_traversalStartTime", 0x2734, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_traversalHandAppearTime", 0x2738, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_traversalYawDelta", 0x2750, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_traversalReleaseTime", 0x273c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_traversalBlendOutStartTime", 0x2740, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_traversalBlendOutStartOffset", 0x2744, 1, 0x100, nullptr, 12, 4 },
        { 16, "m_wallDangleJumpOffTime", 0x275c, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_wallDangleMayHangHere", 0x2760, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_wallDangleForceFallOff", 0x2761, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_wallDangleLastPushedForward", 0x2762, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_wallDangleClimbProgressFloor", 0x2768, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_wallDangleDisableWeapon", 0x2764, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_prevMoveYaw", 0x2828, 1, 0x500, nullptr, 4, 4 },
        { 1, "m_currentFramePlayer.m_sprintTiltFrac", 0x1eb8, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_sprintTiltVel", 0x282c, 1, 0x500, nullptr, 4, 4 },
        { 10, "m_grapple", 0x2770, 1, 0x6, &g_DataMap_141723D90 },
        { 6, "m_grappleActive", 0x2800, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_grappleNeedWindowCheck", 0x2801, 1, 0x2, nullptr, 1, 1 },
        { 13, "m_grappleNextWindowHint", 0x2804, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_slowMoEnabled", 0x2814, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_sliding", 0x2815, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_slideLongJumpAllowed", 0x2816, 1, 0x100, nullptr, 1, 1 },
        { 16, "m_lastSlideTime", 0x2818, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_lastSlideBoost", 0x281c, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_gravityGrenadeStatusEffect", 0x2820, 1, 0x2, nullptr, 4, 4 },
        { 10, "m_viewOffsetEntity", 0x2858, 1, 0x6, &g_DataMap_14171F4D0 },
        { 13, "m_activeZipline", 0x2998, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_lastZipline", 0x299c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_lastZiplineDetachTime", 0x29a0, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_ziplineValid3pWeaponLayerAnim", 0x29a4, 1, 0x500, nullptr, 1, 1 },
        { 5, "m_ziplineState", 0x29a8, 1, 0x100, nullptr, 4, 4 },
        { 10, "m_zipline", 0x29b0, 1, 0x6, &g_DataMap_14171F960 },
        { 3, "m_ziplineViewOffsetPosition", 0x2a20, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_ziplineViewOffsetVelocity", 0x2a2c, 1, 0x100, nullptr, 12, 4 },
        { 13, "m_ziplineGrenadeEntity", 0x2a38, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_ziplineGrenadeBeginStationEntity", 0x2a3c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_ziplineGrenadeBeginStationAttachmentIndex", 0x2a40, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_playAnimationType", 0x2a4c, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_detachGrappleOnPlayAnimationEnd", 0x2a50, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_playAnimationNext", 0x2a54, 2, 0x100, nullptr, 8, 4 },
        { 1, "m_onSlopeTime", 0x3084, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_lastWallNormal", 0x3088, 1, 0x2, nullptr, 12, 4 },
        { 5, "m_lastUCmdSimulationTicks", 0x1910, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_lastUCmdSimulationRemainderTime", 0x1914, 1, 0x100, nullptr, 4, 4, 9.99999975e-05f },
        { 1, "m_currentFramePlayer.timeBase", 0x1d18, 1, 0x2000, nullptr, 4, 4, 9.99999975e-05f },
        { 3, "m_vecVelocity", 0x41c, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_vecAbsVelocity", 0x140, 1, 0x180, nullptr, 12, 4 },
        { 13, "m_hGroundEntity", 0x3dc, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_hViewModels", 0x2848, 3, 0x100, nullptr, 12, 4 },
        { 1, "m_gameMovementUtil.m_surfaceFriction", 0x3a60, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_vecPreviouslyPredictedOrigin", 0x309c, 1, 0x2, nullptr, 12, 4 },
        { 1, "m_flTimeLastTouchedWall", 0x30b4, 1, 0x2, nullptr, 4, 4 },
        { 16, "m_timeJetpackHeightActivateCheckPassed", 0x30b8, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flTimeLastTouchedGround", 0x30bc, 1, 0x0, nullptr, 4, 4 },
        { 1, "m_flTimeLastJumped", 0x30c0, 1, 0x0, nullptr, 4, 4 },
        { 1, "m_flTimeLastLanded", 0x30c4, 1, 0x0, nullptr, 4, 4 },
        { 1, "m_flLastLandFromHeight", 0x30c8, 1, 0x0, nullptr, 4, 4 },
        { 6, "m_bHasJumpedSinceTouchedGround", 0x30ec, 1, 0x0, nullptr, 1, 1 },
        { 3, "m_lastFakeFloorPos", 0x30e0, 1, 0x0, nullptr, 12, 4 },
        { 6, "m_bDoMultiJumpPenalty", 0x30ed, 1, 0x0, nullptr, 1, 1 },
        { 1, "m_usePressedTime", 0x30cc, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_lastUseTime", 0x30d0, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_currentFramePlayer.m_flHullHeight", 0x1eb0, 1, 0x2000, nullptr, 4, 4 },
        { 3, "m_currentFrameLocalPlayer.m_stepSmoothingOffset", 0x2098, 1, 0x2000, nullptr, 12, 4 },
        { 6, "m_activeViewmodelModifiers", 0x32b0, 35, 0x0, nullptr, 35, 1 },
        { 6, "m_useCredit", 0x2ca8, 1, 0x100, nullptr, 1, 1 },
        { 3, "m_vPrevGroundNormal", 0x3e60, 1, 0x0, nullptr, 12, 4 },
        { 16, "m_lastMoveInputTime", 0x3590, 1, 0x500, nullptr, 4, 4 },
        { 13, "m_ignoreEntityForMovementUntilNotTouching", 0x3594, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_lungeTargetEntity", 0x3adc, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_isLungingToPosition", 0x3ae0, 1, 0x100, nullptr, 1, 1 },
        { 3, "m_lungeTargetPosition", 0x3ae4, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_lungeStartPositionOffset", 0x3af0, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_lungeEndPositionOffset", 0x3afc, 1, 0x100, nullptr, 12, 4 },
        { 16, "m_lungeStartTime", 0x3b08, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_lungeEndTime", 0x3b0c, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_lungeCanFly", 0x3b10, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_lungeLockPitch", 0x3b11, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_lungeStartPitch", 0x3b14, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_lungeSmoothTime", 0x3b18, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_lungeMaxTime", 0x3b1c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_lungeMaxEndSpeed", 0x3b20, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_boosting", 0x2a68, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_activateBoost", 0x2a69, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_repeatedBoost", 0x2a6a, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_boostMeter", 0x2a6c, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_jetpack", 0x2a70, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_activateJetpack", 0x2a71, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_jetpackAfterburner", 0x2a72, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_gliding", 0x2a73, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_glideMeter", 0x2a74, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_glideRechargeDelayAccumulator", 0x2a78, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_hovering", 0x2a7c, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_isPerformingBoostAction", 0x2a7d, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_lastJumpHeight", 0x2a80, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_slipAirRestrictDirection", 0x2ad0, 1, 0x100, nullptr, 12, 4 },
        { 16, "m_slipAirRestrictTime", 0x2adc, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_flMaxspeed", 0x3e4, 1, 0x180, nullptr, 4, 4 },
        { 1, "m_skydiveForwardPoseValueVelocity", 0x4064, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydiveForwardPoseValueTarget", 0x4068, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydiveForwardPoseValueCurrent", 0x406c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydiveSidePoseValueVelocity", 0x4070, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydiveSidePoseValueTarget", 0x4074, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydiveSidePoseValueCurrent", 0x4078, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydiveYawVelocity", 0x407c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_freefallState", 0x4098, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_freefallStartTime", 0x409c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_freefallEndTime", 0x40a0, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_freefallAnticipateStartTime", 0x40a4, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_freefallAnticipateEndTime", 0x40a8, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_freefallDistanceToLand", 0x40ac, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydiveDiveAngle", 0x40b0, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_skydiveIsDiving", 0x40b4, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_skydiveSpeed", 0x40b8, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydiveStrafeAngle", 0x40bc, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_skydiveFreelookEnabled", 0x40c0, 1, 0x100, nullptr, 1, 1 },
        { 3, "m_skydiveFreelookLockedAngle", 0x40c4, 1, 0x100, nullptr, 12, 4 },
        { 1, "m_skydivePlayerPitch", 0x40d0, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_skydivePlayerYaw", 0x40d4, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_skydiveFollowing", 0x40d8, 1, 0x100, nullptr, 1, 1 },
        { 3, "m_skydiveUnfollowVelocity", 0x40dc, 1, 0x100, nullptr, 12, 4 },
        { 6, "m_skydiveIsNearLeviathan", 0x40e9, 1, 0x100, nullptr, 1, 1 },
        { 3, "m_skydiveLeviathanHitPosition", 0x40ec, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_skydiveLeviathanHitNormal", 0x40f8, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_skydiveSlipVelocity", 0x4104, 1, 0x100, nullptr, 12, 4 },
        { 6, "m_controllerModeActive", 0x404c, 1, 0x100, nullptr, 1, 1 },
        { 10, "m_SequenceTransitioner", 0xbc0, 1, 0x684, &g_DataMap_141722E60 },
        { 5, "m_gestureSequences", 0x24fc, 8, 0x500, nullptr, 32, 4 },
        { 16, "m_gestureStartTimes", 0x251c, 8, 0x500, nullptr, 32, 4 },
        { 1, "m_gestureBlendInDuration", 0x253c, 8, 0x500, nullptr, 32, 4 },
        { 1, "m_gestureBlendOutDuration", 0x255c, 8, 0x500, nullptr, 32, 4 },
        { 16, "m_gestureFadeOutStartTime", 0x257c, 8, 0x500, nullptr, 32, 4 },
        { 1, "m_gestureFadeOutDuration", 0x259c, 8, 0x500, nullptr, 32, 4 },
        { 5, "m_gestureAutoKillBitfield", 0x25bc, 1, 0x500, nullptr, 4, 4 },
        { 6, "m_bZooming", 0x1881, 1, 0x100, nullptr, 1, 1 },
        { 16, "m_zoomToggleOnStartTime", 0x1884, 1, 0x100, nullptr, 4, 4, 0.00100000005f },
        { 1, "m_zoomBaseFrac", 0x1888, 1, 0x100, nullptr, 4, 4, 0.00999999978f },
        { 16, "m_zoomBaseTime", 0x188c, 1, 0x100, nullptr, 4, 4, 0.00100000005f },
        { 16, "m_zoomFullStartTime", 0x1890, 1, 0x100, nullptr, 4, 4, 0.00100000005f },
        { 3, "m_pushAwayFromTopAcceleration", 0x4024, 1, 0x100, nullptr, 12, 4 },
        { 10, "m_playerKnockBacks", 0x4120, 4, 0x6, &g_DataMap_141723560 },
    };
    g_DataMap_14171F9A0.dataNumFields = 220;
    g_DataMap_14171F9A0.dataDesc = fields + 1;
    return &g_DataMap_14171F9A0;
}

// @decomp va=0x140689670 symbol=PredMapInit_140689670 status=cleaned name=PredMapInit<CPlayerLocalData> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140689670()
{
    static TypeDesc fields[] = {
        {},
        { 5, "m_nStepside", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iHideHUD", 0x10, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_bDrawViewmodel", 0x51, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_bAllowAutoMovement", 0x52, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_airSlowMoFrac", 0x40, 1, 0x100, nullptr, 4, 4, 0.001953125f },
        { 5, "predictableFlags", 0x44, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_bitsActiveDevices", 0x48, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_forceStance", 0x4c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_nDuckTransitionTimeMsecs", 0x14, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_duckToggleOn", 0x50, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_superJumpsUsed", 0x18, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_jumpedOffRodeo", 0x1c, 1, 0x100, nullptr, 1, 1 },
        { 16, "m_jumpPressTime", 0x20, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_jumpHoldTime", 0x24, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_jetpackActivateTime", 0x28, 1, 0x100, nullptr, 4, 4, 0.00100000005f },
        { 1, "m_flSuitPower", 0x2c, 1, 0x100, nullptr, 4, 4, 0.0500000007f },
        { 1, "m_flSuitJumpPower", 0x30, 1, 0x100, nullptr, 4, 4, 0.0500000007f },
        { 1, "m_flSuitGrapplePower", 0x34, 1, 0x100, nullptr, 4, 4, 0.0500000007f },
        { 1, "m_flFallVelocity", 0x38, 1, 0x100, nullptr, 4, 4, 0.5f },
        { 5, "m_nOldButtons", 0xc, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flStepSize", 0x3c, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_airMoveBlockPlanes", 0x184, 2, 0x100, nullptr, 24, 4, 0.00999999978f },
        { 16, "m_airMoveBlockPlaneTime", 0x19c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_airMoveBlockPlaneCount", 0x1a0, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_queuedMeleePressTime", 0x1a4, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_queuedGrappleMeleeTime", 0x1a8, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_disableMeleeUntilRelease", 0x1ad, 1, 0x100, nullptr, 1, 1 },
        { 16, "m_meleePressTime", 0x1b0, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_meleeDisabledCounter", 0x1b4, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_meleeInputIndex", 0x1b8, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_oneHandedWeaponUsage", 0x1c0, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_prevOneHandedWeaponUsage", 0x1c1, 1, 0x0, nullptr, 1, 1 },
        { 6, "m_titanEmbarkEnabled", 0x1f4, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_titanDisembarkEnabled", 0x1f5, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_playerAnimStationaryGoalFeetYaw", 0x1fc, 1, 0x500, nullptr, 4, 4 },
        { 6, "m_playerAnimJumping", 0x200, 1, 0x500, nullptr, 1, 1 },
        { 16, "m_playerAnimJumpStartTime", 0x204, 1, 0x500, nullptr, 4, 4 },
        { 6, "m_playerAnimFirstJumpFrame", 0x208, 1, 0x500, nullptr, 1, 1 },
        { 6, "m_playerAnimDodging", 0x209, 1, 0x500, nullptr, 1, 1 },
        { 5, "m_playerAnimJumpActivity", 0x20c, 1, 0x500, nullptr, 4, 4 },
        { 6, "m_playerAnimLanding", 0x210, 1, 0x500, nullptr, 1, 1 },
        { 6, "m_playerAnimShouldLand", 0x211, 1, 0x500, nullptr, 1, 1 },
        { 16, "m_playerAnimLandStartTime", 0x214, 1, 0x500, nullptr, 4, 4 },
        { 6, "m_playerAnimInAirWalk", 0x218, 1, 0x500, nullptr, 1, 1 },
        { 1, "m_playerAnimPrevFrameSequenceMotionYaw", 0x21c, 1, 0x500, nullptr, 4, 4 },
        { 5, "m_playerAnimMeleeParity", 0x220, 1, 0x500, nullptr, 4, 4 },
        { 16, "m_playerAnimMeleeStartTime", 0x224, 1, 0x500, nullptr, 4, 4 },
        { 4, "m_playerLocalGravityToWorldTransform", 0x228, 1, 0x2000, nullptr, 48, 4 },
        { 4, "m_playerLocalGravityBlendStartRotation", 0x258, 1, 0x100, nullptr, 16, 4 },
        { 4, "m_playerLocalGravityBlendEndRotation", 0x268, 1, 0x100, nullptr, 16, 4 },
        { 3, "m_playerLocalGravityBlendEndDirection", 0x278, 1, 0x100, nullptr, 12, 4 },
        { 16, "m_playerLocalGravityBlendStartTime", 0x284, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_playerLocalGravityBlendEndTime", 0x288, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_playerLocalGravityBlendStrength", 0x28c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_playerLocalGravityStrength", 0x290, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_playerLocalGravityType", 0x294, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_playerLocalGravityPoint", 0x298, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_playerLocalGravityLineStart", 0x2a4, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_playerLocalGravityLineEnd", 0x2b0, 1, 0x100, nullptr, 12, 4 },
        { 13, "m_playerLocalGravityEntity", 0x2bc, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_playerLocalGravityLineStartEntity", 0x2c0, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_playerLocalGravityLineEndEntity", 0x2c4, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_playerFloatLookStartTime", 0x2c8, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_playerFloatLookEndTime", 0x2cc, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_wallrunLatestFloorHeight", 0x2d0, 1, 0x100, nullptr, 4, 4, 0.100000001f },
        { 3, "m_groundNormal", 0x2d4, 1, 0x100, nullptr, 12, 4, 0.100000001f },
        { 6, "m_continuousUseBlocked", 0x2e0, 1, 0x100, nullptr, 1, 1 },
        { 13, "m_useEnt", 0x2e4, 1, 0x100, nullptr, 4, 4 },
    };
    g_DataMap_14171FBF0.dataNumFields = 68;
    g_DataMap_14171FBF0.dataDesc = fields + 1;
    return &g_DataMap_14171FBF0;
}

// @decomp va=0x1405e6680 symbol=PredMapInit_1405E6680 status=cleaned name=PredMapInit<C_BaseAnimating> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1405E6680()
{
    static TypeDesc fields[] = {
        {},
        { 5, "m_nSkin", 0xe48, 1, 0x100, nullptr, 4, 4 },
        { 7, "m_skinMod", 0xe4c, 1, 0x100, nullptr, 2, 2 },
        { 5, "m_nBody", 0xe50, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flModelScale", 0xf0c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_currentFrameBaseAnimating.animSequence", 0xf2c, 1, 0x2400, nullptr, 4, 4 },
        { 5, "m_currentFrameBaseAnimating.animSequenceParity", 0xf30, 1, 0x2400, nullptr, 4, 4 },
        { 5, "m_currentFrameBaseAnimating.animModelIndex", 0xf28, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_currentFrameBaseAnimating.animPlaybackRate", 0xf20, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_currentFrame.animCycle", 0xc4, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_currentFrameBaseAnimating.animStartTime", 0xf18, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_currentFrameBaseAnimating.animStartCycle", 0xf1c, 1, 0x2400, nullptr, 4, 4 },
        { 6, "m_bSequenceFinished", 0xf00, 1, 0x500, nullptr, 1, 1 },
        { 1, "m_currentFrameBaseAnimating.m_flPoseParameters", 0xf34, 24, 0x2400, nullptr, 96, 4 },
        { 6, "m_bSequenceLooped", 0xf08, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_bSequenceLoops", 0xf09, 1, 0x2, nullptr, 1, 1 },
        { 5, "m_nResetEventsParity", 0xe5c, 1, 0x500, nullptr, 4, 4 },
        { 6, "m_networkAnimActive", 0xa2c, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_animActive", 0xa2e, 1, 0x2000, nullptr, 1, 1 },
        { 6, "m_animCollisionEnabled", 0xa2f, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_animPlantingEnabled", 0xa30, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_animNetworkFlags", 0xa28, 1, 0x100, nullptr, 4, 4 },
        { 10, "m_SequenceTransitioner", 0xbc0, 1, 0x6, &g_DataMap_141722E60 },
        { 10, "m_predictedAnimEventData", 0xb28, 1, 0x6, &g_DataMap_14171FAA0 },
    };
    g_DataMap_14171F550.dataNumFields = 23;
    g_DataMap_14171F550.dataDesc = fields + 1;
    return &g_DataMap_14171F550;
}

// @decomp va=0x140656840 symbol=PredMapInit_140656840 status=cleaned name=PredMapInit<C_PlayerZipline> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140656840()
{
    static TypeDesc fields[] = {
        {},
        { 6, "m_ziplineReenableWeapons", 0x8, 1, 0x500, nullptr, 1, 1 },
        { 1, "m_mountingZiplineDuration", 0xc, 1, 0x500, nullptr, 4, 4 },
        { 1, "m_mountingZiplineAlpha", 0x10, 1, 0x500, nullptr, 4, 4 },
        { 16, "m_ziplineStartTime", 0x14, 1, 0x500, nullptr, 4, 4 },
        { 16, "m_ziplineEndTime", 0x18, 1, 0x500, nullptr, 4, 4 },
        { 3, "m_mountingZiplineSourcePosition", 0x1c, 1, 0x500, nullptr, 12, 4 },
        { 3, "m_mountingZiplineSourceVelocity", 0x28, 1, 0x500, nullptr, 12, 4 },
        { 3, "m_mountingZiplineTargetPosition", 0x34, 1, 0x500, nullptr, 12, 4 },
        { 3, "m_ziplineUsePosition", 0x4c, 1, 0x500, nullptr, 12, 4 },
        { 1, "m_slidingZiplineAlpha", 0x58, 1, 0x500, nullptr, 4, 4 },
        { 3, "m_lastMoveDir2D", 0x5c, 1, 0x500, nullptr, 12, 4 },
        { 6, "m_ziplineReverse", 0x68, 1, 0x500, nullptr, 1, 1 },
    };
    g_DataMap_14171F960.dataNumFields = 12;
    g_DataMap_14171F960.dataDesc = fields + 1;
    return &g_DataMap_14171F960;
}

// @decomp va=0x1405e4c80 symbol=PredMapInit_1405E4C80 status=cleaned name=PredMapInit<PredictedAnimEventData> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1405E4C80()
{
    static TypeDesc fields[] = {
        {},
        { 16, "m_predictedAnimEventTimes", 0x8, 8, 0x100, nullptr, 32, 4 },
        { 5, "m_predictedAnimEventIndices", 0x28, 8, 0x100, nullptr, 32, 4 },
        { 5, "m_predictedAnimEventCount", 0x48, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_predictedAnimEventTarget", 0x4c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_predictedAnimEventSequence", 0x50, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_predictedAnimEventModel", 0x54, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_predictedAnimEventsReadyToFireTime", 0x58, 1, 0x100, nullptr, 4, 4, 0.00100000005f },
    };
    g_DataMap_14171FAA0.dataNumFields = 7;
    g_DataMap_14171FAA0.dataDesc = fields + 1;
    return &g_DataMap_14171FAA0;
}

// @decomp va=0x1406cd870 symbol=PredMapInit_1406CD870 status=cleaned name=PredMapInit<C_Team> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1406CD870()
{
    static TypeDesc fields[] = {
        {},
        { 8, "m_szTeamname", 0xa38, 256, 0x200, nullptr, 256, 1 },
        { 5, "m_score", 0xa00, 1, 0x200, nullptr, 4, 4 },
        { 5, "m_score2", 0xa04, 1, 0x200, nullptr, 4, 4 },
        { 5, "m_kills", 0xa08, 1, 0x200, nullptr, 4, 4 },
        { 5, "m_deaths", 0xa0c, 1, 0x200, nullptr, 4, 4 },
        { 5, "m_iRoundsWon", 0xa10, 1, 0x200, nullptr, 4, 4 },
        { 5, "m_iTeamTeamNum", 0xa14, 1, 0x200, nullptr, 4, 4 },
    };
    g_DataMap_14171FD00.dataNumFields = 7;
    g_DataMap_14171FD00.dataDesc = fields + 1;
    return &g_DataMap_14171FD00;
}

// @decomp va=0x14068ccf0 symbol=PredMapInit_14068CCF0 status=cleaned name=PredMapInit<C_PlayerResource> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_14068CCF0()
{
    static TypeDesc fields[] = {
        {},
        { 2, "m_szName", 0xa00, 129, 0x200, nullptr, 1032, 8 },
        { 5, "m_iPing", 0x2c40, 129, 0x100, nullptr, 516, 4 },
        { 6, "m_bConnected", 0x2e44, 129, 0x100, nullptr, 516, 4 },
        { 5, "m_boolStats", 0x1410, 129, 0x100, nullptr, 516, 4 },
        { 5, "m_killStats", 0x1614, 774, 0x100, nullptr, 3096, 4 },
        { 5, "m_scoreStats", 0x222c, 645, 0x100, nullptr, 2580, 4 },
    };
    g_DataMap_14171F670.dataNumFields = 6;
    g_DataMap_14171F670.dataDesc = fields + 1;
    return &g_DataMap_14171F670;
}

// @decomp va=0x1406e0620 symbol=PredMapInit_1406E0620 status=cleaned name=PredMapInit<C_PlayerVehicle> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1406E0620()
{
    static TypeDesc fields[] = {
        {},
        { 3, "m_localOrigin", 0x158, 1, 0x2000, nullptr, 12, 4 },
        { 13, "m_vehicleDriver", 0x1304, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_vehicleActivated", 0x1320, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_blockDuckInput", 0x1321, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_vehicleLaunchTime", 0x1330, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_vehicleVelocity", 0x1338, 1, 0x100, nullptr, 12, 4 },
    };
    g_DataMap_14171FDB0.dataNumFields = 6;
    g_DataMap_14171FDB0.dataDesc = fields + 1;
    return &g_DataMap_14171FDB0;
}

// @decomp va=0x1406570c0 symbol=PredMapInit_1406570C0 status=cleaned name=PredMapInit<ViewOffsetEntityData> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1406570C0()
{
    static TypeDesc fields[] = {
        {},
        { 13, "viewOffsetEntityHandle", 0x8, 1, 0x100, nullptr, 4, 4 },
        { 1, "lerpInDuration", 0xc, 1, 0x100, nullptr, 4, 4, 0.100000001f },
        { 1, "lerpOutDuration", 0x10, 1, 0x100, nullptr, 4, 4, 0.100000001f },
        { 6, "stabilizePlayerEyeAngles", 0x14, 1, 0x500, nullptr, 1, 1 },
    };
    g_DataMap_14171F4D0.dataNumFields = 4;
    g_DataMap_14171F4D0.dataDesc = fields + 1;
    return &g_DataMap_14171F4D0;
}

// @decomp va=0x140657450 symbol=PredMapInit_140657450 status=cleaned name=PredMapInit<StatusEffectData> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140657450()
{
    static TypeDesc fields[] = {
        {},
        { 5, "seComboVars", 0x8, 1, 0x2000, nullptr, 4, 4 },
        { 1, "seTimeEnd", 0xc, 1, 0x2000, nullptr, 4, 4 },
        { 1, "seEaseOut", 0x10, 1, 0x2000, nullptr, 4, 4 },
    };
    g_DataMap_14171FB30.dataNumFields = 3;
    g_DataMap_14171FB30.dataDesc = fields + 1;
    return &g_DataMap_14171FB30;
}
} // namespace ClientPredMapsExt
