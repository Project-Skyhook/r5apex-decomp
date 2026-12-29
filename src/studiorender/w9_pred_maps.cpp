// @decomp-flags /GA
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace PredMaps_W9Anim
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

extern "C" DataMap g_DataMap_141722770;
extern "C" DataMap g_DataMap_1417227F0;
extern "C" DataMap g_DataMap_141722870;
extern "C" DataMap g_DataMap_141722940;
extern "C" DataMap g_DataMap_1417229C0;
} // namespace PredMaps_W9Anim

using namespace PredMaps_W9Anim;

// @decomp va=0x1407e68d0 symbol=PredMapInit_1407E68D0 status=cleaned name=CBaseViewModel_InitPredMap subsys=animation
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1407E68D0()
{
    static TypeDesc fields[] = {
        {},
        { 7, "m_currentFrame.modelIndex", 0xa8, 1, 0x2800, nullptr, 2, 2 },
        { 6, "m_bSequenceFinished", 0xf00, 1, 0x500, nullptr, 1, 1 },
        { 5, "m_nBody", 0xe50, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_currentFrameBaseAnimating.animSequence", 0xf2c, 1, 0x2400, nullptr, 4, 4 },
        { 5, "m_currentFrameBaseAnimating.animSequenceParity", 0xf30, 1, 0x2400, nullptr, 4, 4 },
        { 5, "m_currentFrameBaseAnimating.animModelIndex", 0xf28, 1, 0x2000, nullptr, 4, 4 },
        { 1, "m_currentFrame.animCycle", 0xc4, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_currentFrameBaseAnimating.animStartTime", 0xf18, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_currentFrameBaseAnimating.animStartCycle", 0xf1c, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_currentFrameBaseAnimating.animPlaybackRate", 0xf20, 1, 0x2400, nullptr, 4, 4 },
        { 1, "m_currentFrameBaseAnimating.m_flPoseParameters", 0xf34, 1, 0x400, nullptr, 96, 4 },
        { 6, "m_isAdsTransition", 0x1ac1, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_fEffects", 0x3ec, 1, 0x80, nullptr, 4, 4 },
        { 13, "m_hWeapon", 0x1ac4, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_tracerAttachments", 0x1ac8, 2, 0x680, nullptr, 8, 4 },
        { 5, "m_tracerAttachmentsScoped", 0x1ad0, 2, 0x680, nullptr, 8, 4 },
        { 13, "m_viewModelOwner", 0x16d8, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_vecAbsOrigin", 0x14c, 1, 0x680, nullptr, 12, 4 },
        { 3, "m_angAbsRotation", 0x134, 1, 0x680, nullptr, 12, 4 },
        { 3, "m_localOrigin", 0x158, 1, 0x680, nullptr, 12, 4 },
        { 3, "m_localAngles", 0x164, 1, 0x680, nullptr, 12, 4 },
        { 3, "m_angNetworkAngles", 0x428, 1, 0x680, nullptr, 12, 4 },
        { 6, "m_currentFrameAnimatingOverlay.animOverlayIsActive", 0x1424, 9, 0x2400, nullptr, 9, 1 },
        { 5, "m_currentFrameAnimatingOverlay.animOverlayModelIndex", 0x149c, 9, 0x2400, nullptr, 36, 4 },
        { 5, "m_currentFrameAnimatingOverlay.animOverlaySequence", 0x14c0, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayStartTime", 0x1430, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayStartCycle", 0x1454, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayCycle", 0x1598, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayPlaybackRate", 0x1478, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayWeight", 0x14e4, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayAnimTime", 0x152c, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayFadeInDuration", 0x1550, 9, 0x2400, nullptr, 36, 4 },
        { 1, "m_currentFrameAnimatingOverlay.animOverlayFadeOutDuration", 0x1574, 9, 0x2400, nullptr, 36, 4 },
        { 5, "m_nResetEventsParity", 0xe5c, 1, 0x180, nullptr, 4, 4 },
        { 5, "m_tracerAttachments", 0x1ac8, 2, 0x100, nullptr, 8, 4 },
        { 5, "m_tracerAttachmentsScoped", 0x1ad0, 2, 0x100, nullptr, 8, 4 },
        { 6, "m_projectileIsVisible", 0x16dc, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_bBlockEventLayer", 0x1ac0, 1, 0x500, nullptr, 1, 1 },
    };
    g_DataMap_141722870.dataNumFields = 38;
    g_DataMap_141722870.dataDesc = fields + 1;
    return &g_DataMap_141722870;
}

// @decomp va=0x1407ea3a0 symbol=PredMapInit_1407EA3A0 status=cleaned name=CBeam_InitPredMap subsys=animation
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1407EA3A0()
{
    static TypeDesc fields[] = {
        {},
        { 5, "m_nBeamType", 0xa20, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_nNumBeamEnts", 0xa14, 1, 0x100, nullptr, 4, 4 },
        { 13, "m_hAttachEntity", 0xa28, 10, 0x100, nullptr, 40, 4 },
        { 5, "m_nAttachIndex", 0xa50, 10, 0x100, nullptr, 40, 4 },
        { 5, "m_nHaloIndex", 0xa1c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_fHaloScale", 0xa84, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_fWidth", 0xa78, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_fEndWidth", 0xa7c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_fFadeLength", 0xa80, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_fAmplitude", 0xa88, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_fStartFrame", 0xa8c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_fSpeed", 0xa90, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_nRenderFX", 0x441, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_nRenderMode", 0x451, 1, 0x100, nullptr, 1, 1 },
        { 1, "m_flFrameRate", 0xa00, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flFrame", 0xa94, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_clrRender", 0x50, 1, 0x100, nullptr, 4, 1 },
        { 3, "m_vecEndPos", 0xa9c, 1, 0x100, nullptr, 12, 4, 0.125f },
        { 5, "m_currentFrame.modelIndex", 0xa8, 1, 0x800, nullptr, 2, 2 },
        { 3, "m_localOrigin", 0x158, 1, 0x100, nullptr, 12, 4, 0.125f },
    };
    g_DataMap_141722940.dataNumFields = 20;
    g_DataMap_141722940.dataDesc = fields + 1;
    return &g_DataMap_141722940;
}

// @decomp va=0x1407f2d80 symbol=PredMapInit_1407F2D80 status=cleaned name=CPropDoor_InitPredMap subsys=animation
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1407F2D80()
{
    static TypeDesc fields[] = {
        {},
        { 3, "m_localOrigin", 0x158, 1, 0x0, nullptr, 12, 4 },
        { 3, "m_localAngles", 0x164, 1, 0x0, nullptr, 12, 4 },
        { 1, "m_angle", 0x1374, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_startAngle", 0x1378, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_startAngleVel", 0x137c, 1, 0x100, nullptr, 4, 4 },
        { 16, "m_startMoveTime", 0x1380, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_nextHitSoundTime", 0x138c, 1, 0x0, nullptr, 4, 4 },
        { 1, "m_lastThinkTime", 0x1390, 1, 0x0, nullptr, 4, 4 },
        { 5, "m_nNextThinkTick", 0x50c, 1, 0x0, nullptr, 4, 4 },
        { 13, "m_interactingPlayer", 0x13d8, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_interactingPlayerWantsOpen", 0x13dc, 1, 0x100, nullptr, 1, 1 },
        { 16, "m_useDebounceEndTime", 0x13e0, 1, 0x0, nullptr, 4, 4 },
        { 1, "m_prevAngle", 0x13e8, 1, 0x0, nullptr, 4, 4 },
    };
    g_DataMap_141722770.dataNumFields = 13;
    g_DataMap_141722770.dataDesc = fields + 1;
    return &g_DataMap_141722770;
}

// @decomp va=0x1407dd9a0 symbol=PredMapInit_1407DD9A0 status=cleaned name=CBaseGrenade_InitPredMap subsys=animation
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1407DD9A0()
{
    static TypeDesc fields[] = {
        {},
        { 13, "m_hThrower", 0x28ac, 1, 0x100, nullptr, 4, 4 },
        { 6, "m_doesExplode", 0x2801, 1, 0x100, nullptr, 1, 1 },
        { 6, "m_DmgRadius", 0x2804, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flDamage", 0x28a8, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_vecVelocity", 0x41c, 1, 0x100, nullptr, 12, 4, 0.5f },
        { 1, "m_grenadeCreationTime", 0x2814, 1, 0x100, nullptr, 4, 4 },
        { 3, "m_grenadeCreationOrigin", 0x2818, 1, 0x100, nullptr, 12, 4 },
    };
    g_DataMap_1417227F0.dataNumFields = 7;
    g_DataMap_1417227F0.dataDesc = fields + 1;
    return &g_DataMap_1417227F0;
}

// @decomp va=0x1407eede0 symbol=PredMapInit_1407EEDE0 status=cleaned name=CCollisionProperty_InitPredMap subsys=animation
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1407EEDE0()
{
    static TypeDesc fields[] = {
        {},
        { 3, "m_vecMins", 0x10, 1, 0x100, nullptr, 12, 4 },
        { 3, "m_vecMaxs", 0x1c, 1, 0x100, nullptr, 12, 4 },
        { 8, "m_nSolidType", 0x2c, 1, 0x100, nullptr, 1, 1 },
        { 5, "m_usSolidFlags", 0x28, 1, 0x100, nullptr, 4, 4 },
        { 8, "m_triggerBloat", 0x2d, 1, 0x100, nullptr, 1, 1 },
        { 8, "m_collisionDetailLevel", 0x2e, 1, 0x100, nullptr, 1, 1 },
    };
    g_DataMap_1417229C0.dataNumFields = 6;
    g_DataMap_1417229C0.dataDesc = fields + 1;
    return &g_DataMap_1417229C0;
}
