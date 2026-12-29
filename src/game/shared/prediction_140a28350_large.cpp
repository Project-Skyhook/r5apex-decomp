// @decomp-flags /GA
// Prediction typedescription map for weapon spread, kick, and attachment state (57 fields).
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace Prediction_140A28350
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

extern "C" DataMap g_DataMap_141723E10;
}
using namespace Prediction_140A28350;

// @decomp va=0x140a28350 symbol=GetPredictionMap_140A28350 status=cleaned name=WeaponSpread_GetPredictionMap_140A28350 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE DataMap* GetPredictionMap_140A28350()
{
    static TypeDesc fields[] = {
        {},
        { 1, "m_moveSpread", 0x8, 1, 0x100, nullptr, 4, 4, 0.1f },
        { 16, "m_spreadStartTime", 0xc, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_spreadStartFracHip", 0x10, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 1, "m_spreadStartFracADS", 0x14, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 1, "m_kickSpreadHipfire", 0x18, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_kickSpreadADS", 0x1c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_kickTime", 0x20, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_kickScaleBasePitch", 0x24, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_kickScaleBaseYaw", 0x28, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_kickPatternScaleBase", 0x2c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_kickSpringHeatBaseTime", 0x30, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_kickSpringHeatBaseValue", 0x34, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_semiAutoTriggerHoldTime", 0x38, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 6, "m_semiAutoTriggerDown", 0x3c, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_pendingTriggerPull", 0x3d, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_semiAutoNeedsRechamber", 0x3e, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_pendingReloadAttempt", 0x3f, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_offhandHybridNormalMode", 0x40, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_pendingoffhandHybridToss", 0x41, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_fastHolster", 0x42, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_didFirstDeploy", 0x43, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_shouldCatch", 0x44, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_clipModelIsHidden", 0x45, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_segmentedReloadEndSeqRequired", 0x46, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_reloadStartedEmpty", 0x47, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_segmentedAnimStartedOneHanded", 0x48, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_segmentedReloadCanRestartLoop", 0x49, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_segmentedReloadLoopFireLocked", 0x4a, 1, 0x100, nullptr, 1, 1 },
        { 8, "m_realtimeModCmds", 0x4b, 8, 0x100, nullptr, 8, 1 },
        { 8, "m_realtimeModCmdHead", 0x53, 1, 0x100, nullptr, 1, 1 },
        { 8, "m_realtimeModCmdCount", 0x54, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_customActivityAttachedModelIndex", 0x58, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_customActivityAttachedModelAttachmentIndex", 0x5c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_fireRateLerp_startTime", 0x60, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 1, "m_fireRateLerp_startFraction", 0x64, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_fireRateLerp_stopTime", 0x68, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 1, "m_fireRateLerp_stopFraction", 0x6c, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_chargeAnimIndex", 0x70, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_chargeAnimIndexOld", 0x74, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_reloadMilestone", 0x94, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_rechamberMilestone", 0x98, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_cooldownMilestone", 0x9c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_fullReloadStartTime", 0xa0, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_scriptTime0", 0xa4, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 5, "m_scriptFlags0", 0xa8, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_scriptInt0", 0xac, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_curZoomFOV", 0xb0, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_targetZoomFOV", 0xb4, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_zoomFOVLerpTime", 0xb8, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_zoomFOVLerpEndTime", 0xbc, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_latestDryfireTime", 0xc0, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 16, "m_requestedAttackEndTime", 0xc4, 1, 0x100, nullptr, 4, 4, 0.001f },
        { 5, "m_currentAltFireAnimIndex", 0xc8, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_legendaryModelIndex", 0xcc, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_charmScriptIndex", 0xd8, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_charmModelIndex", 0xd0, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_charmAttachment", 0xd4, 1, 0x100, nullptr, 4, 4 },
    };
    g_DataMap_141723E10.dataNumFields = 57;
    g_DataMap_141723E10.dataDesc = fields + 1;
    return &g_DataMap_141723E10;
}
