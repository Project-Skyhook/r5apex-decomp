// Server send init dt local player exclusive.
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace LocalPlayerSend
{
struct Table;
using Proxy = void (*)();
struct Property;
extern "C" void InitProperty_140350540(Property*);
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE Property(int kind, const char* label, int at, int options, byte codec)
    {
        InitProperty_140350540(this);
        type = kind;
        if (kind == 8)
            size = 4;
        name = label;
        offset = at;
        bits = 32;
        if (kind != 8)
            size = 4;
        flags = options;
        if (kind == 8)
            proxy = nullptr;
        encoding = codec;
    }
};
static_assert(sizeof(Property) == 136, "Property layout");

static FORCEINLINE int Bits(unsigned high)
{
    int n = 0;
    do
    {
        ++n;
    } while (high >>= 1);
    return n;
}
extern "C" void ConstructTable_140350580(Table*, Property*, int, const char*);
extern "C" Property SendAngle_14034FEC0(const char*, int, int, int, int, Proxy, byte);
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Property SendFloat_14034F860(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Property SendHandle_1403500F0(const char*, int, int, int, Proxy, byte);
extern "C" Property SendInt_14034FFF0(const char*, int, int, int, int, Proxy, byte);
extern "C" Property SendTable_140350490(const char*, int, Table*, Proxy, byte);
extern "C" Property SendVectorXY_14034FB50(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table g_Table_142388A00;
extern "C" Table g_Table_14279FFA0;
extern "C" Table g_Table_1427A09C0;
extern "C" Table g_Table_1427A9630;
extern "C" Table g_Table_1427B21A0;
extern "C" Table g_Table_1427B6FC0;
extern "C" Table g_Table_1427BB1B0;
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140CE0750();
extern "C" void Proxy_140CE07F0();
extern "C" void Proxy_140DCA450();
extern "C" void Proxy_140DCC2F0();
extern "C" void Proxy_140DCC300();
extern "C" void Proxy_140E05E90();
extern "C" Table g_Table_1427AA530;
}
using namespace LocalPlayerSend;

// @decomp va=0x140dcc360 symbol=SendInit_DT_LocalPlayerExclusive status=cleaned name=SendInit_DT_LocalPlayerExclusive subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_LocalPlayerExclusive()
{
    static Property props[] = {
        SendInt_14034FFF0("should_never_see_this", 0x0, 4, -1, 0, nullptr, 128),
        SendTable_140350490("m_Local", 0x5a90, &g_Table_1427BB1B0, Proxy_14034F7D0, 128),
        SendVector_14034FA00("m_vecAbsVelocity", 0x3003dc, 12, -1, 4, 0.0f, -121121.125f, nullptr, 62),
        Property(8, "m_lastUCmdSimulationTicks", 0x6be4, 0x10000, 60),
        SendFloat_14034F860("m_lastUCmdSimulationRemainderTime", 0x6be8, 4, 10, 0x10000, 0.0f, 0.05000000074505806f, nullptr, 60),
        SendVectorXY_14034FB50("m_localOrigin", 0x500554, 12, -1, 0x10004, 0.0f, -121121.125f, Proxy_140CE0750, 61),
        SendFloat_14034F860("m_localOrigin.z", 0x50055c, 4, -1, 0x10004, 0.0f, -121121.125f, Proxy_140CE07F0, 61),
        SendFloat_14034F860("m_flFriction", 0x430, 4, 8, 8, 0.0f, 4.0f, nullptr, 128),
        SendFloat_14034F860("m_vecVelocity.x", 0x300468, 4, 32, 4, 0.0f, -121121.125f, nullptr, 62),
        SendFloat_14034F860("m_vecVelocity.y", 0x30046c, 4, 32, 4, 0.0f, -121121.125f, nullptr, 62),
        SendFloat_14034F860("m_vecVelocity.z", 0x300470, 4, 32, 4, 0.0f, -121121.125f, nullptr, 63),
        SendVector_14034FA00("m_vecBaseVelocity", 0x1003cc, 12, 20, 8, -1024.0f, 1024.0f, nullptr, 128),
        SendVector_14034FA00("m_upDirPredicted", 0x106638, 12, -1, 0x10020, 0.0f, -121121.125f, nullptr, 128),
        Property(9, "m_wallRunStartTime", 0x6650, 0x90000, 128),
        Property(9, "m_wallRunClearTime", 0x6654, 0x90000, 128),
        SendVector_14034FA00("m_lastWallRunStartPos", 0x106644, 12, 32, 0x10004, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_bIsStickySprinting", 0x6d14, 1, 1, 0x10001, nullptr, 128),
        SendFloat_14034F860("m_fStickySprintMinTime", 0x6d18, 4, 32, 0x10000, 0.0f, -121121.125f, nullptr, 128),
        Property(9, "m_sprintStartedTime", 0x6d28, 0x90000, 128),
        SendFloat_14034F860("m_sprintStartedFrac", 0x6d2c, 4, 10, 0x10000, 0.0f, 1.0f, nullptr, 128),
        Property(9, "m_sprintEndedTime", 0x6d30, 0x90000, 128),
        SendFloat_14034F860("m_sprintEndedFrac", 0x6d34, 4, 10, 0x10000, 0.0f, 1.0f, nullptr, 128),
        Property(9, "m_stickySprintStartTime", 0x6d38, 0x90000, 128),
        SendInt_14034FFF0("m_dodging", 0x6945, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_dodgingInAir", 0x6944, 1, 1, 1, nullptr, 128),
        SendVector_14034FA00("m_traversalBegin", 0x66ac, 12, 32, 0x10004, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_traversalMid", 0x66b8, 12, 32, 0x10004, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_traversalEnd", 0x66c4, 12, 32, 0x10004, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_traversalMidFrac", 0x66d0, 4, 32, 0x10004, 0.0f, -121121.125f, nullptr, 128),
        Property(9, "m_traversalStartTime", 0x66f0, 0x90000, 128),
        Property(9, "m_traversalHandAppearTime", 0x66f4, 0x10000, 128),
        SendFloat_14034F860("m_traversalProgress", 0x66ec, 4, 32, 0x10004, 0.0f, -121121.125f, nullptr, 128),
        Property(9, "m_traversalReleaseTime", 0x66f8, 0x90000, 128),
        Property(9, "m_traversalBlendOutStartTime", 0x66fc, 0x90000, 128),
        SendVector_14034FA00("m_traversalBlendOutStartOffset", 0x6700, 12, 32, 0x10004, 0.0f, -121121.125f, nullptr, 128),
        Property(9, "m_wallDangleJumpOffTime", 0x6714, 0x90000, 128),
        SendInt_14034FFF0("m_wallDangleMayHangHere", 0x6718, 1, 1, 0x10001, nullptr, 128),
        SendInt_14034FFF0("m_wallDangleForceFallOff", 0x6719, 1, 1, 0x10001, nullptr, 128),
        SendInt_14034FFF0("m_wallDangleLastPushedForward", 0x671a, 1, 1, 0x10001, nullptr, 128),
        SendInt_14034FFF0("m_wallDangleDisableWeapon", 0x671c, 4, Bits(8), 0x10001, nullptr, 128),
        SendFloat_14034F860("m_sprintTiltVel", 0x6728, 4, 10, 8, -5.0f, 5.0f, nullptr, 128),
        SendInt_14034FFF0("m_sprintTiltPoseParameter", 0x672c, 4, 11, 0, nullptr, 128),
        SendInt_14034FFF0("m_sprintFracPoseParameter", 0x6730, 4, 11, 0, nullptr, 128),
        SendFloat_14034F860("m_prevMoveYaw", 0x6724, 4, 16, 0, 0.0f, 360.0f, nullptr, 128),
        SendArray_140350190("m_tethers", 0x1720, 40, 2, SendTable_140350490(nullptr, 0x0, &g_Table_1427A9630, Proxy_14034F7D0, 128), Proxy_14034F7D0, 128),
        SendInt_14034FFF0("m_slowMoEnabled", 0x67c4, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_sliding", 0x67c5, 1, 1, 0x10001, nullptr, 128),
        SendInt_14034FFF0("m_slideLongJumpAllowed", 0x67c6, 1, 1, 0x10001, nullptr, 128),
        SendInt_14034FFF0("m_ziplineAllowed", 0x67d0, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_lastZipline", 0x67d8, 4, 24, 1, Proxy_140E05E90, 96),
        Property(9, "m_lastZiplineDetachTime", 0x67dc, 0x80000, 128),
        SendTable_140350490("m_zipline", 0x67e8, &g_Table_1427B21A0, Proxy_140DCC300, 128),
        SendVector_14034FA00("m_ziplineViewOffsetPosition", 0x6848, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_ziplineViewOffsetVelocity", 0x6854, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_ziplineGrenadeEntity", 0x6860, 4, 24, 1, Proxy_140E05E90, 96),
        SendInt_14034FFF0("m_highSpeedViewmodelAnims", 0x6910, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_playAnimationType", 0x6914, 4, -1, 0, nullptr, 128),
        SendInt_14034FFF0("m_detachGrappleOnPlayAnimationEnd", 0x6918, 1, 1, 1, nullptr, 128),
        SendArray_140350190("m_playAnimationNext", 0x691c, 4, 2, SendInt_14034FFF0("m_playAnimationNext", 0x691c, 4, -1, 0, nullptr, 128), Proxy_14034F7D0, 128),
        SendInt_14034FFF0("m_playAnimationEntityBlocker", 0x6924, 4, 24, 1, Proxy_140E05E90, 96),
        SendInt_14034FFF0("m_playAnimationEntityBlockerDucking", 0x6929, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_hConstraintEntity", 0x6bfc, 4, 24, 1, Proxy_140E05E90, 96),
        SendVector_14034FA00("m_vecConstraintCenter", 0x106c00, 12, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_flConstraintRadius", 0x6c0c, 4, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_flConstraintWidth", 0x6c10, 4, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_flConstraintSpeedFactor", 0x6c14, 4, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_bConstraintPastRadius", 0x6c18, 1, 1, 1, nullptr, 128),
        SendFloat_14034F860("m_flLaggedMovementValue", 0x6c30, 4, 0, 4, 0.0f, -121121.125f, nullptr, 128),
        Property(9, "m_lastMoveInputTime", 0x6c34, 0x80000, 128),
        SendInt_14034FFF0("m_ignoreEntityForMovementUntilNotTouching", 0x6c38, 4, 24, 1, Proxy_140E05E90, 96),
        SendInt_14034FFF0("m_viewConeActive", 0x6d44, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_viewConeParented", 0x6d45, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_viewConeParity", 0x6d48, 4, 4, 1, nullptr, 128),
        SendFloat_14034F860("m_viewConeLerpTime", 0x6d50, 4, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_firstPersonProxy", 0x6338, 4, 24, 1, Proxy_140E05E90, 96),
        SendInt_14034FFF0("m_predictedFirstPersonProxy", 0x633c, 4, 24, 1, Proxy_140E05E90, 96),
        SendInt_14034FFF0("m_petTitanMode", 0x6348, 4, 32, 0, nullptr, 128),
        SendInt_14034FFF0("m_hardpointEntity", 0x6364, 4, 24, 1, Proxy_140E05E90, 96),
        SendTable_140350490("m_currentFrameLocalPlayer", 0x6b48, &g_Table_1427B6FC0, Proxy_14034F7D0, 128),
        SendInt_14034FFF0("m_hThirdPersonEnt", 0x6584, 4, 24, 1, Proxy_140E05E90, 96),
        SendInt_14034FFF0("m_thirdPersonShoulderView", 0x6588, 1, 1, 1, nullptr, 128),
        SendTable_140350490("m_thirdPerson", 0x6590, &g_Table_14279FFA0, Proxy_140DCA450, 128),
        SendFloat_14034F860("m_airSpeed", 0x694c, 4, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_airAcceleration", 0x6950, 4, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_observerModeStaticPosition", 0x628c, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendAngle_14034FEC0("m_observerModeStaticAngles", 0x6298, 12, 32, 0, Proxy_14034F6E0, 128),
        SendFloat_14034F860("m_observerModeStaticFOVOverride", 0x62a4, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_lungeTargetEntity", 0x6ef8, 4, 24, 1, Proxy_140E05E90, 96),
        SendInt_14034FFF0("m_isLungingToPosition", 0x6efc, 1, 1, 1, nullptr, 128),
        SendVector_14034FA00("m_lungeTargetPosition", 0x6f00, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_lungeStartPositionOffset", 0x6f0c, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_lungeEndPositionOffset", 0x6f24, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendHandle_1403500F0("m_lungeStartTime", 0x6f30, 4, 0x80000, nullptr, 128),
        SendHandle_1403500F0("m_lungeEndTime", 0x6f34, 4, 0x80000, nullptr, 128),
        SendInt_14034FFF0("m_lungeCanFly", 0x6f38, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_lungeLockPitch", 0x6f39, 1, 1, 1, nullptr, 128),
        SendFloat_14034F860("m_lungeStartPitch", 0x6f3c, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_lungeSmoothTime", 0x6f40, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_lungeMaxTime", 0x6f44, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_lungeMaxEndSpeed", 0x6f48, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_boosting", 0x6955, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_activateBoost", 0x6956, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_repeatedBoost", 0x6957, 1, 1, 1, nullptr, 128),
        SendFloat_14034F860("m_boostMeter", 0x6958, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_jetpack", 0x695c, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_activateJetpack", 0x695d, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_jetpackAfterburner", 0x695e, 1, 1, 1, nullptr, 128),
        SendInt_14034FFF0("m_gliding", 0x695f, 1, 1, 1, nullptr, 128),
        SendFloat_14034F860("m_glideMeter", 0x6960, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_glideRechargeDelayAccumulator", 0x6964, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_hovering", 0x6968, 1, 1, 1, nullptr, 128),
        SendFloat_14034F860("m_lastJumpHeight", 0x696c, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_slipAirRestrictDirection", 0x69b8, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendHandle_1403500F0("m_slipAirRestrictTime", 0x69c4, 4, 0x80000, nullptr, 128),
        SendTable_140350490("NearbyPushers", 0x0, &g_Table_1427A09C0, Proxy_140DCC2F0, 128),
        SendInt_14034FFF0("m_nearbyPusherCount", 0x7698, 4, Bits(12), 1, nullptr, 128),
        SendFloat_14034F860("m_wallrunFrictionScale", 0x6674, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_groundFrictionScale", 0x6678, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_playerScriptNetDataExclusive", 0x7a84, 4, 24, 1, Proxy_140E05E90, 96),
        SendVector_14034FA00("m_pushAwayFromTopAcceleration", 0x77ec, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_minimapTargetZoomScale", 0x78ec, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendHandle_1403500F0("m_minimapTargetLerpTime", 0x78f0, 4, 0, nullptr, 128),
        SendArray_140350190("m_modInventory", 0x5f2c, 4, 32, SendInt_14034FFF0("m_modInventory", 0x5f2c, 4, 32, 1, nullptr, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_consumableInventory", 0x5fac, 2, 32, SendInt_14034FFF0("m_consumableInventory", 0x5fac, 2, 16, 1, nullptr, 128), Proxy_14034F7D0, 128),
        SendHandle_1403500F0("m_lastKillTime", 0x6274, 4, 0, nullptr, 128),
        SendFloat_14034F860("m_skydiveForwardPoseValueVelocity", 0x7b44, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydiveSidePoseValueVelocity", 0x7b50, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydiveForwardPoseValueCurrent", 0x7b4c, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydiveSidePoseValueCurrent", 0x7b58, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendFloat_14034F860("m_skydiveYawVelocity", 0x7b5c, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendHandle_1403500F0("m_freefallStartTime", 0x7b64, 4, 0x80000, nullptr, 128),
        SendHandle_1403500F0("m_freefallEndTime", 0x7b68, 4, 0x80000, nullptr, 128),
        SendHandle_1403500F0("m_freefallAnticipateStartTime", 0x7b6c, 4, 0x80000, nullptr, 128),
        SendHandle_1403500F0("m_freefallAnticipateEndTime", 0x7b70, 4, 0x80000, nullptr, 128),
        SendFloat_14034F860("m_freefallDistanceToLand", 0x7b74, 4, 32, 0, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_skydiveFreelookEnabled", 0x7b88, 1, 1, 1, nullptr, 128),
        SendVector_14034FA00("m_skydiveFreelookLockedAngle", 0x7b8c, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_skydiveFollowing", 0x7ba0, 1, 1, 1, nullptr, 128),
        SendVector_14034FA00("m_skydiveUnfollowVelocity", 0x7ba4, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_skydiveIsNearLeviathan", 0x7bb0, 1, 1, 1, nullptr, 128),
        SendVector_14034FA00("m_skydiveLeviathanHitPosition", 0x7bb4, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_skydiveLeviathanHitNormal", 0x7bc0, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_skydiveSlipVelocity", 0x7bcc, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendInt_14034FFF0("m_twitchRewardBits", 0x6c20, 8, 64, 1, nullptr, 128),
        SendArray_140350190("m_playerKnockBacks", 0x7be0, 32, 4, SendTable_140350490(nullptr, 0x0, &g_Table_142388A00, Proxy_14034F7D0, 128), Proxy_14034F7D0, 128),
        SendInt_14034FFF0("m_armsModelIndex", 0x7ee8, 4, -1, 0, nullptr, 128),
        SendArray_140350190("m_replayImportantSounds_networkTableSoundID", 0x6ae8, 4, 4, SendInt_14034FFF0("m_replayImportantSounds_networkTableSoundID", 0x6ae8, 4, 10, 0x10001, nullptr, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_replayImportantSounds_beginTime", 0x6af8, 4, 4, SendHandle_1403500F0("m_replayImportantSounds_beginTime", 0x6af8, 4, 0x10000, nullptr, 128), Proxy_14034F7D0, 128)
    };
    ConstructTable_140350580(&g_Table_1427AA530, props + 1, 147, "DT_LocalPlayerExclusive");
    return 1;
}
