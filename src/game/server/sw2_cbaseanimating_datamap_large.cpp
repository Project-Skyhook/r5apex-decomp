// Server CBaseAnimating datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace EntityFields_140CBF820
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
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141727E50;
extern "C" byte g_SaveOps_142393608[];
extern "C" Map g_Map_1417270F0;
extern "C" Map g_Map_141727C60;
extern "C" void Input_140CC8F20();
extern "C" void Input_140CC67A0();
}
using namespace EntityFields_140CBF820;

// @decomp va=0x140cbf820 symbol=GetBaseAnimatingDataMap status=cleaned name=GetBaseAnimatingDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetBaseAnimatingDataMap(char* storage)
{
    static Names names = { "CBaseAnimating", 14, nullptr, 0, 0, 0 };
    g_Map_141727E50.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_markedForServerInterpolation", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animRemoveFromServerInterpolationNextFrame", 0xb11, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flGroundSpeed", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastEventCheck", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nForceBone", 0xb1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecForce", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSkin", 0xb2c, 1, 6, "skin", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_skinMod", 0xb30, 1, 6, "skinMod", nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nBody", 0xb34, 1, 6, "body", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_camoIndex", 0xb38, 1, 6, "camo", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_decalIndex", 0xb3c, 1, 6, "decal", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nHitboxSet", 0xb40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flModelScale", 0xb44, 1, 6, "ModelScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nRagdollImpactFXTableId", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSkyScaleStartTime", 0xb4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSkyScaleEndTime", 0xb50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSkyScaleStartValue", 0xb54, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSkyScaleEndValue", 0xb58, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_SequenceTransitioner", 0xb60, 1, 0, nullptr, nullptr, nullptr, nullptr, 368, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flIKGroundContactTime", 0xcd0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flIKGroundMinHeight", 0xcd4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flIKGroundMaxHeight", 0xcd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flEstIkFloor", 0xcdc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flEstIkOffset", 0xce0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pIk", 0xce8, 1, 2, nullptr, g_SaveOps_142393608, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ikPrevSequence", 0xcf0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSequenceFinished", 0xcf4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSequenceLooped", 0xcf5, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSequenceLoops", 0xcf6, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_continueAnimatingAfterRagdoll", 0xcf7, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lockedAnimDeltaYaw", 0xcf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_threadedBoneSetup", 0xcfc, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_settingUpBones", 0xcfd, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flDissolveStartTime", 0xd00, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_baseAnimatingActivity", 0xd04, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPoseParameter", 0xd08, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_poseParameterOverTimeActive", 0xd38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_poseParameterGoalValue", 0xd3c, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_poseParameterEndTime", 0xd6c, 12, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastTimeSetPoseParametersSameAs", 0xd9c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bClientSideAnimation", 0xda0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bReallyClientSideAnimation", 0xda1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nNewSequenceParity", 0xda4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nResetEventsParity", 0xda8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_boneCacheHandle", 0xdb0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_fBoneCacheFlags", 0xdb8, 1, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animNetworkFlags", 0xdbc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animActive", 0xdc0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animCollisionEnabled", 0xdc1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animPlantingEnabled", 0xdc2, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animInitialCorrection", 0xdc3, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animWaitingForCleanup", 0xdc4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animWaitingForCleanupTime", 0xdc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_recordedAnim", 0xdd0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_recordedAnimIndex", 0xdd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_recordedAnimCachedFrameIndex", 0xddc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_recordedAnimPlaybackRate", 0xde0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_recordedAnimPlaybackTime", 0xde4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 24, "m_recordedAnimTransform", 0xde8, 1, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_recordedAnimPlaybackEnt", 0xe18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_recordedAnimBlendTime", 0xe1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_recordedAnimBlendOffset", 0xe20, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_recordedAnimBlendAngles", 0xe2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_animRelativeData", 0xe38, 1, 2, nullptr, nullptr, nullptr, &g_Map_1417270F0, 136, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_syncingWithEntity", 0xec0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_predictedAnimEventData", 0xec8, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727C60, 96, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animRefEntityAttachmentIndex", 0xf28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fireAttachmentSmartAmmoIndex", 0xf2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fireAttachmentChestFocusIndex", 0xf30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fireAttachmentModelIndex", 0xf34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_keyHitboxes", 0xf38, 1, 0, nullptr, nullptr, nullptr, nullptr, 160, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pStudioHdr", 0xfd8, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animSequence", 0xfe0, 1, 6, "sequence", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_animCycle", 0xfe4, 1, 6, "cycle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animModelIndex", 0xfe8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_animStartTime", 0xfec, 1, 6, "startTime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_animStartCycle", 0xff0, 1, 6, "startCycle", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_animPlaybackRate", 0xff4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animFrozen", 0xff8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "AnimThink"), 0, 1, 32, nullptr, nullptr, Input_140CC8F20 },
        { 0, names.Get(storage, "PoseParameterOverTimeThink"), 0, 1, 32, nullptr, nullptr, Input_140CC67A0 },
        { 31, "m_createdProp", 0x1000, 8, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numCreatedProps", 0x1040, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_currentFramePropEvents", 0x1048, 16, 2, nullptr, nullptr, nullptr, nullptr, 128, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numCurrentFramePropEvents", 0x10c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_activeScriptAnimWindows", 0x10d0, 8, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numActiveScriptAnimWindows", 0x1110, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_currentFrameWindowEvents", 0x1118, 16, 2, nullptr, nullptr, nullptr, nullptr, 128, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numCurrentFrameWindowEvents", 0x1198, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_AnimSyncScriptProps", 0x11a0, 8, 2, nullptr, nullptr, nullptr, nullptr, 64, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numAnimSyncScriptProps", 0x11e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727E50.count = 91;
    g_Map_141727E50.fields = fields + 1;
    return &g_Map_141727E50;
}
