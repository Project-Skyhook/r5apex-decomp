// @decomp-flags /GA
// @decomp-remove-flags /GT
// Client entity prediction datamaps and ragdoll prediction tables.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

// ===========================================================================
namespace ClientEnvPredMaps
{
struct FieldBinding { u64 first, second; int index; };
static FORCEINLINE FieldBinding MakeBinding(bool initial = false)
{
    if (initial) _ReadWriteBarrier();
    FieldBinding value; value.first = 0; value.second = 0; value.index = -1; return value;
}
struct __declspec(align(16)) TypeDesc
{
    s32 fieldType; const char* fieldName; s32 fieldOffset; u16 fieldSize; s32 flags;
    const char* externalName; void* pSaveOps; FieldBinding binding; void* embedded;
    s32 fieldSizeInBytes; u8 packed; s32 alignment; u64 operations; int reserved1;
    float tolerance; int reserved2, reserved3; u16 tag;
    TypeDesc() : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0),
        alignment(-1), operations(0), reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}
    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map)
    { memset(&fieldSizeInBytes, 0, sizeof(TypeDesc) - offsetof(TypeDesc, fieldSizeInBytes)); }
    TypeDesc(int type, const char* name, int offset, u16 count, int options, const char* ext, int bytes, int align, float error)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(ext), pSaveOps(nullptr), binding(MakeBinding()), embedded(nullptr),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0), reserved1(0),
          tolerance(error), reserved2(0), reserved3(0), tag(0) {}
    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int align, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0), reserved1(0),
          tolerance(error), reserved2(0), reserved3(0), tag(0) {}
};
struct DataMap { TypeDesc* dataDesc; s32 dataNumFields; u8 pad[0x1c]; DataMap* baseMap; };
template <void (*Dtor)()>
struct StaticDtor { DataMap* p; StaticDtor() : p(nullptr) {} ~StaticDtor() { Dtor(); } };
extern "C" void Dtor_14121DF90();
extern "C" void Dtor_14121EA20();
extern "C" void Dtor_14121F820();
extern "C" void Dtor_14121F830();
extern "C" void Dtor_14121F840();
extern "C" void Dtor_14121F850();
extern "C" void Dtor_14121FAC0();
extern "C" void Dtor_141227D40();
extern "C" void Dtor_141227D50();
extern "C" DataMap g_DataMap_14171F450;
extern "C" DataMap g_DataMap_14171F7C0;
extern "C" DataMap g_DataMap_14171F8E0;
extern "C" DataMap g_DataMap_14171F9E0;
extern "C" DataMap g_DataMap_14171FA20;
extern "C" DataMap g_DataMap_14171FAE0;
extern "C" DataMap g_DataMap_14171FBB0;
extern "C" DataMap g_DataMap_141721B10;
extern "C" DataMap g_DataMap_141721B50;
extern "C" DataMap g_DataMap_141721BB0;
} 
namespace ClientEnvPredMaps
{

// @decomp va=0x1406347b0 symbol=PredMapInit_1406347B0 status=cleaned name=PredMapInit<fogparams_t> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1406347B0()
{
    static StaticDtor<Dtor_14121F820> s_guard;
    (void)&s_guard;
    g_DataMap_14171FA20.baseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 6, "enable", 0x0, 1, 0x6, "fogenable", 1, 1, 0.0f },
        { 1, "botAlt", 0x4, 1, 0x6, "fogzbottom", 4, 4, 0.0f },
        { 1, "topAlt", 0x8, 1, 0x6, "fogztop", 4, 4, 0.0f },
        { 1, "halfDistBot", 0xc, 1, 0x6, "foghalfdistbottom", 4, 4, 0.0f },
        { 1, "halfDistTop", 0x10, 1, 0x6, "foghalfdisttop", 4, 4, 0.0f },
        { 1, "distOffset", 0x14, 1, 0x6, "fogdistoffset", 4, 4, 0.0f },
        { 1, "densityScale", 0x18, 1, 0x6, "fogdensity", 4, 4, 0.0f },
        { 1, "halfAngleDeg", 0x1c, 1, 0x6, "fogdirhalfangle", 4, 4, 0.0f },
        { 1, "distColorStr", 0x20, 1, 0x6, "fogcolorstrength", 4, 4, 0.0f },
        { 1, "dirColorStr", 0x24, 1, 0x6, "fogdircolorstrength", 4, 4, 0.0f },
        { 1, "HDRColorScale", 0x28, 1, 0x6, "HDRColorScale", 4, 4, 0.0f },
        { 1, "minFadeTime", 0x2c, 1, 0x6, "minFadeTime", 4, 4, 0.0f },
        { 6, "forceOntoSky", 0x30, 1, 0x6, "forceOntoSky", 1, 1, 0.0f },
        { 9, "distColor", 0x31, 1, 0x6, "fogcolor", 4, 1, 0.0f },
        { 9, "dirColor", 0x35, 1, 0x6, "fogdircolor", 4, 1, 0.0f },
        { 3, "vlParams.color", 0x3c, 1, 0x6, "vl_color", 12, 4, 0.0f },
        { 1, "vlParams.distFalloff", 0x48, 1, 0x6, "vl_distFalloff", 4, 4, 0.0f },
        { 1, "vlParams.intensity", 0x4c, 1, 0x6, "vl_intensity", 4, 4, 0.0f },
        { 1, "vlParams.scatter", 0x50, 1, 0x6, "vl_scatter", 4, 4, 0.0f },
        { 1, "vlParams.inShadowScatter", 0x54, 1, 0x6, "vl_in_shadow_scatter", 4, 4, 0.0f },
        { 3, "direction", 0x58, 1, 0x2, nullptr, 12, 4 },
        { 5, "id", 0x64, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_14171FA20.dataNumFields = 22;
    g_DataMap_14171FA20.dataDesc = fields + 1;
    return &g_DataMap_14171FA20;
}

// @decomp va=0x1405e7610 symbol=PredMapInit_1405E7610 status=cleaned name=PredMapInit<C_ClientRagdoll> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1405E7610()
{
    static StaticDtor<Dtor_14121DF90> s_guard;
    (void)&s_guard;
    g_DataMap_14171FBB0.baseMap = &g_DataMap_14171FAE0;
    static TypeDesc fields[] = {
        {},
        { 6, "m_bFadeOut", 0x1300, 1, 0x2, nullptr, 1, 1 },
        { 6, "m_bImportant", 0x1301, 1, 0x2, nullptr, 1, 1 },
        { 5, "m_iCurrentFriction", 0x1308, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMinFriction", 0x130c, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMaxFriction", 0x1310, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flFrictionModTime", 0x1314, 1, 0x2, nullptr, 4, 4 },
        { 16, "m_flFrictionTime", 0x1318, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iFrictionAnimState", 0x131c, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_bReleaseRagdoll", 0x1320, 1, 0x2, nullptr, 1, 1 },
        { 5, "m_nBody", 0xe50, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_nSkin", 0xe48, 1, 0x2, nullptr, 4, 4 },
        { 7, "m_skinMod", 0xe4c, 1, 0x2, nullptr, 2, 2 },
        { 8, "m_nRenderFX", 0x441, 1, 0x2, nullptr, 1, 1 },
        { 8, "m_nRenderMode", 0x451, 1, 0x2, nullptr, 1, 1 },
        { 9, "m_clrRender", 0x50, 1, 0x2, nullptr, 4, 1 },
        { 16, "m_flEffectTime", 0x1304, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_bFadingOut", 0x1321, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_flScaleEnd", 0x1324, 10, 0x2, nullptr, 40, 4 },
        { 1, "m_flScaleTimeStart", 0x134c, 10, 0x2, nullptr, 40, 4 },
        { 1, "m_flScaleTimeEnd", 0x1374, 10, 0x2, nullptr, 40, 4 },
        { 10, "m_pRagdoll", 0xb88, 1, 0x42, &g_DataMap_141721BB0, 8, 8 },
    };
    g_DataMap_14171FBB0.dataNumFields = 21;
    g_DataMap_14171FBB0.dataDesc = fields + 1;
    return &g_DataMap_14171FBB0;
}

// @decomp va=0x14076e5a0 symbol=PredMapInit_14076E5A0 status=cleaned name=PredMapInit<ScreenShake_t> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_14076E5A0()
{
    static StaticDtor<Dtor_141227D50> s_guard;
    (void)&s_guard;
    g_DataMap_141721B50.baseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 16, "endtime", 0xc, 1, 0x2, nullptr, 4, 4 },
        { 1, "duration", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 1, "amplitude", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 1, "frequency", 0x4, 1, 0x2, nullptr, 4, 4 },
        { 16, "shakeSpikeBegin", 0x10, 1, 0x2, nullptr, 4, 4 },
        { 16, "shakeSpikeEnd", 0x14, 1, 0x2, nullptr, 4, 4 },
        { 3, "offset", 0x18, 1, 0x2, nullptr, 12, 4 },
        { 1, "shakeAngle", 0x24, 1, 0x2, nullptr, 4, 4 },
        { 8, "nShakeType", 0x38, 1, 0x2, nullptr, 1, 1 },
        { 3, "direction", 0x2c, 1, 0x2, nullptr, 12, 4 },
    };
    g_DataMap_141721B50.dataNumFields = 10;
    g_DataMap_141721B50.dataDesc = fields + 1;
    return &g_DataMap_141721B50;
}

// @decomp va=0x14076ded0 symbol=PredMapInit_14076DED0 status=cleaned name=PredMapInit<ScreenFade_t> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_14076DED0()
{
    static StaticDtor<Dtor_141227D40> s_guard;
    (void)&s_guard;
    g_DataMap_141721B10.baseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 16, "startTime", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 1, "fadeOutDuration", 0x4, 1, 0x2, nullptr, 4, 4 },
        { 16, "holdDuration", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 16, "fadeInDuration", 0xc, 1, 0x2, nullptr, 4, 4 },
        { 8, "r", 0x10, 1, 0x2, nullptr, 1, 1 },
        { 8, "g", 0x11, 1, 0x2, nullptr, 1, 1 },
        { 8, "b", 0x12, 1, 0x2, nullptr, 1, 1 },
        { 8, "alpha", 0x13, 1, 0x2, nullptr, 1, 1 },
        { 5, "flags", 0x14, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141721B10.dataNumFields = 9;
    g_DataMap_141721B10.dataDesc = fields + 1;
    return &g_DataMap_141721B10;
}

// @decomp va=0x140642290 symbol=PredMapInit_140642290 status=cleaned name=PredMapInit<C_InfoParticleSystem> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140642290()
{
    static StaticDtor<Dtor_14121FAC0> s_guard;
    (void)&s_guard;
    g_DataMap_14171F8E0.baseMap = &g_DataMap_14171FAE0;
    static TypeDesc fields[] = {
        {},
        { 6, "m_bClientSide", 0xa08, 1, 0x6, "ClientSide", 1, 1, 0.0f },
        { 6, "m_bActive", 0xa09, 1, 0x6, "start_active", 1, 1, 0.0f },
        { 6, "m_bInSkybox", 0xa15, 1, 0x6, "in_skybox", 1, 1, 0.0f },
        { 6, "m_killForReplay", 0xa16, 1, 0x6, "kill_for_replay", 1, 1, 0.0f },
        { 6, "m_killIfOverLimit", 0xa17, 1, 0x6, "kill_if_over_limit", 1, 1, 0.0f },
        { 1, "m_warmUpTime", 0xa10, 1, 0x6, "warmup_time", 4, 4, 0.0f },
        { 6, "m_pauseAfterWarmup", 0xa14, 1, 0x6, "warmup_and_pause", 1, 1, 0.0f },
    };
    g_DataMap_14171F8E0.dataNumFields = 7;
    g_DataMap_14171F8E0.dataDesc = fields + 1;
    return &g_DataMap_14171F8E0;
}

// @decomp va=0x1406231b0 symbol=PredMapInit_1406231B0 status=cleaned name=PredMapInit_1406231B0 subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1406231B0()
{
    static StaticDtor<Dtor_14121EA20> s_guard;
    (void)&s_guard;
    g_DataMap_14171FAE0.baseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 2, "m_ModelName", 0x30, 1, 0x2, nullptr, 8, 8 },
        { 15, "m_vecPrevAbsOrigin", 0x3bc, 1, 0x2, nullptr, 12, 4 },
        { 15, "m_vecAbsOrigin", 0x14c, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_angAbsRotation", 0x134, 1, 0x2, nullptr, 12, 4 },
        { 1, "m_rgflCoordinateFrame", 0x870, 12, 0x2, nullptr, 48, 16 },
        { 5, "m_fFlags", 0x98, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flGravity", 0x3c8, 1, 0x6, "gravity", 4, 4, 0.0f },
    };
    g_DataMap_14171FAE0.dataNumFields = 7;
    g_DataMap_14171FAE0.dataDesc = fields + 1;
    return &g_DataMap_14171FAE0;
}

// @decomp va=0x140635750 symbol=PredMapInit_140635750 status=cleaned name=PredMapInit<fogplayerparams_t> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140635750()
{
    static StaticDtor<Dtor_14121F830> s_guard;
    (void)&s_guard;
    g_DataMap_14171F450.baseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 12, "m_lastController", 0x0, 1, 0x2, nullptr, 8, 8 },
        { 1, "m_flTransitionStartTime", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 10, "m_Old", 0xc, 1, 0x2, &g_DataMap_14171FA20, 104, 4 },
        { 10, "m_New", 0x74, 1, 0x2, &g_DataMap_14171FA20, 104, 4 },
        { 10, "m_OldSky", 0xdc, 1, 0x2, &g_DataMap_14171FA20, 104, 4 },
        { 10, "m_NewSky", 0x144, 1, 0x2, &g_DataMap_14171FA20, 104, 4 },
    };
    g_DataMap_14171F450.dataNumFields = 6;
    g_DataMap_14171F450.dataDesc = fields + 1;
    return &g_DataMap_14171F450;
}

// @decomp va=0x140635fc0 symbol=PredMapInit_140635FC0 status=cleaned name=PredMapInit<C_FogVolume> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140635FC0()
{
    static StaticDtor<Dtor_14121F850> s_guard;
    (void)&s_guard;
    g_DataMap_14171F9E0.baseMap = &g_DataMap_14171FAE0;
    static TypeDesc fields[] = {
        {},
        { 31, "m_volumeTester", 0xa00, 1, 0x0, nullptr, 8, 8 },
        { 12, "m_fogTarget", 0xa08, 1, 0x0, nullptr, 8, 8 },
        { 2, "m_fogTargetName", 0xa10, 1, 0x6, "target", 8, 8, 0.0f },
        { 5, "m_fogPriority", 0xa18, 1, 0x6, "priority", 4, 4, 0.0f },
    };
    g_DataMap_14171F9E0.dataNumFields = 4;
    g_DataMap_14171F9E0.dataDesc = fields + 1;
    return &g_DataMap_14171F9E0;
}

// @decomp va=0x140635c70 symbol=PredMapInit_140635C70 status=cleaned name=PredMapInit<C_FogController> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140635C70()
{
    static StaticDtor<Dtor_14121F840> s_guard;
    (void)&s_guard;
    g_DataMap_14171F7C0.baseMap = &g_DataMap_14171FAE0;
    static TypeDesc fields[] = {
        {},
        { 10, "m_fogParams", 0xa00, 1, 0x2, &g_DataMap_14171FA20, 104, 4 },
        { 3, "m_fogAngles", 0xa68, 1, 0x6, "fogangles", 12, 4, 0.0f },
        { 6, "m_useAbsAngles", 0xa74, 1, 0x6, "use_angles", 1, 1, 0.0f },
    };
    g_DataMap_14171F7C0.dataNumFields = 3;
    g_DataMap_14171F7C0.dataDesc = fields + 1;
    return &g_DataMap_14171F7C0;
}
} // namespace ClientEnvPredMaps

// ===========================================================================
namespace ClientSharedPredMaps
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

    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, u8 isPacked, int align, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(isPacked), alignment(align), operations(0),
          reserved1(0), tolerance(error), reserved2(0), reserved3(0), tag(0) {}
};

struct DataMap
{
    TypeDesc* dataDesc;
    s32 dataNumFields;
    u8 pad0c[0x1c];
    void* pExtra28;
};

struct InitGuard { ~InitGuard(); };
extern "C" void InitGuard_Dtor_14124DDD0(void*);
InitGuard::~InitGuard() { InitGuard_Dtor_14124DDD0(this); }

extern "C" DataMap g_DataMap_1417227B0;
extern "C" DataMap g_DataMap_141722A00;
extern "C" DataMap g_DataMap_141722B60;
extern "C" DataMap g_DataMap_141722C00;
} // namespace ClientSharedPredMaps

namespace ClientSharedPredMaps
{

// @decomp va=0x1408026e0 symbol=PredMapInit_1408026E0 status=cleaned name=PredMapInit<CEnvWindShared> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1408026E0()
{
    static InitGuard guard;
    g_DataMap_1417227B0.pExtra28 = nullptr;
    static TypeDesc fields[] = {
        {},
        { 1, "m_flStartTime", 0x8, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iWindSeed", 0xc, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMinWind", 0x10, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMaxWind", 0x14, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_windRadius", 0x18, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMinGust", 0x1c, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iMaxGust", 0x20, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMinGustDelay", 0x24, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMaxGustDelay", 0x28, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flGustDuration", 0x2c, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iGustDirChange", 0x30, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_location", 0x34, 1, 0x2, nullptr, 12, 4 },
        { 5, "m_iszGustSound", 0x40, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iWindDir", 0x44, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flWindSpeed", 0x48, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_currentWindVector", 0x4c, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_CurrentSwayVector", 0x58, 1, 0x2, nullptr, 12, 4 },
        { 3, "m_PrevSwayVector", 0x64, 1, 0x2, nullptr, 12, 4 },
        { 5, "m_iInitialWindDir", 0x70, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flInitialWindSpeed", 0x74, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flVariationTime", 0x78, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flSimTime", 0x7c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flSwitchTime", 0x80, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flAveWindSpeed", 0x84, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_bGusting", 0x88, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_flWindAngleVariation", 0x8c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flWindSpeedVariation", 0x90, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_iEntIndex", 0x94, 1, 0x2, nullptr, 4, 4 },
        { 0, "m_Stream", 0x98, 1, 0x0, nullptr, 56, u8(1), 8 },
        { 0, "m_WindVariationStream", 0xd0, 1, 0x0, nullptr, 56, u8(1), 8 },
        { 0, "m_WindAveQueue", 0x108, 1, 0x0, nullptr, 56, 8 },
        { 0, "m_WindVariationQueue", 0x140, 1, 0x0, nullptr, 56, 8 },
    };
    g_DataMap_1417227B0.dataNumFields = 32;
    g_DataMap_1417227B0.dataDesc = fields + 1;
    return &g_DataMap_1417227B0;
}

// @decomp va=0x1408a1030 symbol=PredMapInit_1408A1030 status=cleaned name=PredMapInit<CTakeDamageInfo> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1408A1030()
{
    static InitGuard guard;
    g_DataMap_141722B60.pExtra28 = nullptr;
    static TypeDesc fields[] = {
        {},
        { 1, "m_vecDamageForceMagnitude", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_vecDamageForceDirection", 0x4, 1, 0x2, nullptr, 12, 4 },
        { 15, "m_vecDamagePosition", 0x10, 1, 0x2, nullptr, 12, 4 },
        { 15, "m_vecReportedPosition", 0x1c, 1, 0x2, nullptr, 12, 4 },
        { 13, "m_hInflictor", 0x28, 1, 0x2, nullptr, 4, 4 },
        { 13, "m_hAttacker", 0x2c, 1, 0x2, nullptr, 4, 4 },
        { 13, "m_hWeapon", 0x30, 1, 0x2, nullptr, 4, 4 },
        { 7, "m_hWeaponFileInfo", 0x34, 1, 0x2, nullptr, 2, 2 },
        { 6, "m_forceKill", 0x36, 1, 0x2, nullptr, 1, 1 },
        { 1, "m_flDamage", 0x38, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_damageCriticalScale", 0x3c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_damageShieldScale", 0x40, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMaxDamage", 0x44, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flHeavyArmorDamageScale", 0x48, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_bitsDamageType", 0x4c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flRadius", 0x50, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_hitGroup", 0x54, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_hitBox", 0x58, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_deathPackage", 0x64, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_distanceFromAttackOrigin", 0x68, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_distanceFromExplosionCenter", 0x6c, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_doDeathForce", 0x70, 1, 0x2, nullptr, 1, 1 },
        { 5, "m_damageFlags", 0x74, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_projectilePredictableId", 0x78, 1, 0x2, nullptr, 4, 4 },
        { 5, "m_flinchDirection", 0x7c, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141722B60.dataNumFields = 25;
    g_DataMap_141722B60.dataDesc = fields + 1;
    return &g_DataMap_141722B60;
}

// @decomp va=0x140899d90 symbol=PredMapInit_140899D90 status=cleaned name=PredMapInit<C_Sprite> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_140899D90()
{
    static TypeDesc fields[] = {
        {},
        { 13, "m_hAttachedToEntity", 0xa18, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_nAttachment", 0xa1c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flScaleDuration", 0xa3c, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flSpriteScale", 0xa38, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flSpriteFramerate", 0xa20, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flFrame", 0xa24, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flBrightnessDuration", 0xa34, 1, 0x100, nullptr, 4, 4 },
        { 5, "m_nBrightness", 0xa30, 1, 0x100, nullptr, 4, 4 },
        { 1, "m_flLastTime", 0xa4c, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flMaxFrame", 0xa50, 1, 0x2, nullptr, 4, 4 },
        { 1, "m_flDieTime", 0xa28, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141722A00.dataNumFields = 11;
    g_DataMap_141722A00.dataDesc = fields + 1;
    return &g_DataMap_141722A00;
}

// @decomp va=0x1408985d0 symbol=PredMapInit_1408985D0 status=cleaned name=PredMapInit<SequenceTransitionerLayer> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_1408985D0()
{
    static TypeDesc fields[] = {
        {},
        { 6, "m_sequenceTransitionerLayerActive", 0x18, 1, 0x500, nullptr, 1, 1 },
        { 1, "m_sequenceTransitionerLayerStartCycle", 0x1c, 1, 0x500, nullptr, 4, 4 },
        { 5, "m_sequenceTransitionerLayerSequence", 0x20, 1, 0x500, nullptr, 4, 4 },
        { 1, "m_weight", 0x24, 1, 0x0, nullptr, 4, 4 },
        { 1, "m_sequenceTransitionerLayerPlaybackRate", 0x28, 1, 0x500, nullptr, 4, 4 },
        { 16, "m_sequenceTransitionerLayerStartTime", 0x2c, 1, 0x500, nullptr, 4, 4 },
        { 1, "m_sequenceTransitionerLayerFadeOutDuration", 0x30, 1, 0x500, nullptr, 4, 4 },
    };
    g_DataMap_141722C00.dataNumFields = 7;
    g_DataMap_141722C00.dataDesc = fields + 1;
    return &g_DataMap_141722C00;
}
} // namespace ClientSharedPredMaps

// ===========================================================================
namespace CRagdollPredMap
{
struct FieldBinding { u64 first, second; int index; };
static FORCEINLINE FieldBinding MakeBinding(bool initial = false)
{
    if (initial) _ReadWriteBarrier();
    FieldBinding value; value.first = 0; value.second = 0; value.index = -1; return value;
}
struct __declspec(align(16)) TypeDesc
{
    s32 fieldType; const char* fieldName; s32 fieldOffset; u16 fieldSize; s32 flags;
    const char* externalName; void* pSaveOps; FieldBinding binding; void* embedded;
    s32 fieldSizeInBytes; u8 packed; s32 alignment; u64 operations; int reserved1;
    float tolerance; int reserved2, reserved3; u16 tag;
    TypeDesc() : binding(MakeBinding(true)), embedded(nullptr), fieldSizeInBytes(0), packed(0),
        alignment(-1), operations(0), reserved1(0), tolerance(0), reserved2(0), reserved3(0), tag(0) {}
    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map)
    { memset(&fieldSizeInBytes, 0, sizeof(TypeDesc) - offsetof(TypeDesc, fieldSizeInBytes)); }
    TypeDesc(int type, const char* name, int offset, u16 count, int options, const char* ext, int bytes, int align, float error)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(ext), pSaveOps(nullptr), binding(MakeBinding()), embedded(nullptr),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0), reserved1(0),
          tolerance(error), reserved2(0), reserved3(0), tag(0) {}
    TypeDesc(int type, const char* name, int offset, u16 count, int options, void* map, int bytes, int align, float error = 0)
        : fieldType(type), fieldName(name), fieldOffset(offset), fieldSize(count), flags(options),
          externalName(nullptr), pSaveOps(nullptr), binding(MakeBinding()), embedded(map),
          fieldSizeInBytes(bytes), packed(0), alignment(align), operations(0), reserved1(0),
          tolerance(error), reserved2(0), reserved3(0), tag(0) {}
};
struct DataMap { TypeDesc* dataDesc; s32 dataNumFields; u8 pad[0x1c]; DataMap* baseMap; };
extern "C" void* InitRagdollDesc_1405A8190(void* dst, const char* name);
struct RagdollDesc { u8 data[0x30]; RagdollDesc(const char* name) { InitRagdollDesc_1405A8190(this, name); } ~RagdollDesc(); };
extern "C" DataMap g_DataMap_141721BB0;
} 
namespace CRagdollPredMap
{

// @decomp va=0x14073de30 symbol=PredMapInit_14073DE30 status=cleaned name=PredMapInit<CRagdoll> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_14073DE30()
{
    static RagdollDesc s_desc("CRagdoll");
    (void)&s_desc;
    g_DataMap_141721BB0.baseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 5, "m_ragdoll.boneIndex", 0x508, 32, 0x2, nullptr, 128, 4 },
        { 5, "m_ragdoll.listCount", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 6, "m_ragdoll.allowStretch", 0x4, 1, 0x2, nullptr, 1, 1 },
        { 3, "m_ragdoll.list[0 + 0].originParentSpace", 0x8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 0].pObject", 0x18, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 0].pConstraint", 0x20, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 0].parentIndex", 0x28, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 1].originParentSpace", 0x30, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 1].pObject", 0x40, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 1].pConstraint", 0x48, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 1].parentIndex", 0x50, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 2].originParentSpace", 0x58, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 2].pObject", 0x68, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 2].pConstraint", 0x70, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 2].parentIndex", 0x78, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 3].originParentSpace", 0x80, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 3].pObject", 0x90, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 3].pConstraint", 0x98, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 3].parentIndex", 0xa0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 4].originParentSpace", 0xa8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 4].pObject", 0xb8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 4].pConstraint", 0xc0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 4].parentIndex", 0xc8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 5].originParentSpace", 0xd0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 5].pObject", 0xe0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 5].pConstraint", 0xe8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 5].parentIndex", 0xf0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 6].originParentSpace", 0xf8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 6].pObject", 0x108, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 6].pConstraint", 0x110, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 6].parentIndex", 0x118, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[0 + 7].originParentSpace", 0x120, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[0 + 7].pObject", 0x130, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[0 + 7].pConstraint", 0x138, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[0 + 7].parentIndex", 0x140, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 0].originParentSpace", 0x148, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 0].pObject", 0x158, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 0].pConstraint", 0x160, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 0].parentIndex", 0x168, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 1].originParentSpace", 0x170, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 1].pObject", 0x180, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 1].pConstraint", 0x188, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 1].parentIndex", 0x190, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 2].originParentSpace", 0x198, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 2].pObject", 0x1a8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 2].pConstraint", 0x1b0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 2].parentIndex", 0x1b8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 3].originParentSpace", 0x1c0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 3].pObject", 0x1d0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 3].pConstraint", 0x1d8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 3].parentIndex", 0x1e0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 4].originParentSpace", 0x1e8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 4].pObject", 0x1f8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 4].pConstraint", 0x200, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 4].parentIndex", 0x208, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 5].originParentSpace", 0x210, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 5].pObject", 0x220, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 5].pConstraint", 0x228, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 5].parentIndex", 0x230, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 6].originParentSpace", 0x238, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 6].pObject", 0x248, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 6].pConstraint", 0x250, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 6].parentIndex", 0x258, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[8 + 7].originParentSpace", 0x260, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[8 + 7].pObject", 0x270, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[8 + 7].pConstraint", 0x278, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[8 + 7].parentIndex", 0x280, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 0].originParentSpace", 0x288, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 0].pObject", 0x298, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 0].pConstraint", 0x2a0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 0].parentIndex", 0x2a8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 1].originParentSpace", 0x2b0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 1].pObject", 0x2c0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 1].pConstraint", 0x2c8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 1].parentIndex", 0x2d0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 2].originParentSpace", 0x2d8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 2].pObject", 0x2e8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 2].pConstraint", 0x2f0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 2].parentIndex", 0x2f8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 3].originParentSpace", 0x300, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 3].pObject", 0x310, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 3].pConstraint", 0x318, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 3].parentIndex", 0x320, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 4].originParentSpace", 0x328, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 4].pObject", 0x338, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 4].pConstraint", 0x340, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 4].parentIndex", 0x348, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 5].originParentSpace", 0x350, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 5].pObject", 0x360, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 5].pConstraint", 0x368, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 5].parentIndex", 0x370, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 6].originParentSpace", 0x378, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 6].pObject", 0x388, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 6].pConstraint", 0x390, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 6].parentIndex", 0x398, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[16 + 7].originParentSpace", 0x3a0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[16 + 7].pObject", 0x3b0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[16 + 7].pConstraint", 0x3b8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[16 + 7].parentIndex", 0x3c0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 0].originParentSpace", 0x3c8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 0].pObject", 0x3d8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 0].pConstraint", 0x3e0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 0].parentIndex", 0x3e8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 1].originParentSpace", 0x3f0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 1].pObject", 0x400, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 1].pConstraint", 0x408, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 1].parentIndex", 0x410, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 2].originParentSpace", 0x418, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 2].pObject", 0x428, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 2].pConstraint", 0x430, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 2].parentIndex", 0x438, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 3].originParentSpace", 0x440, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 3].pObject", 0x450, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 3].pConstraint", 0x458, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 3].parentIndex", 0x460, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 4].originParentSpace", 0x468, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 4].pObject", 0x478, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 4].pConstraint", 0x480, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 4].parentIndex", 0x488, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 5].originParentSpace", 0x490, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 5].pObject", 0x4a0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 5].pConstraint", 0x4a8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 5].parentIndex", 0x4b0, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 6].originParentSpace", 0x4b8, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 6].pObject", 0x4c8, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 6].pConstraint", 0x4d0, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 6].parentIndex", 0x4d8, 1, 0x2, nullptr, 4, 4 },
        { 3, "m_ragdoll.list[24 + 7].originParentSpace", 0x4e0, 1, 0x2, nullptr, 12, 4 },
        { 11, "m_ragdoll.list[24 + 7].pObject", 0x4f0, 1, 0x0, nullptr, 8, 8 },
        { 11, "m_ragdoll.list[24 + 7].pConstraint", 0x4f8, 1, 0x0, nullptr, 8, 8 },
        { 5, "m_ragdoll.list[24 + 7].parentIndex", 0x500, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141721BB0.dataNumFields = 131;
    g_DataMap_141721BB0.dataDesc = fields + 1;
    return &g_DataMap_141721BB0;
}
} // namespace CRagdollPredMap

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
    u8 pad0c[0x1c];
    void* pBaseMap;
};

template <void (*Dtor)()>
struct StaticDtor
{
    DataMap* p;
    StaticDtor() : p(nullptr) {}
    ~StaticDtor() { Dtor(); }
};

extern "C" void Dtor_14124B610();
extern "C" void Dtor_14124DDE0();
extern "C" DataMap g_DataMap_141722A40;
extern "C" DataMap g_DataMap_141722AC0;
extern "C" DataMap g_DataMap_141722B60;
extern "C" DataMap g_DataMap_141723560;
} // namespace ClientPredMaps

namespace ClientPredMaps
{

// @decomp va=0x1408525d0 symbol=PredMapInit_PropSpawnData status=cleaned name=PredMapInit<PropSpawnData> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_PropSpawnData()
{
    static StaticDtor<Dtor_14124B610> s_guard;
    (void)&s_guard;
    g_DataMap_141722AC0.pBaseMap = nullptr;
    static TypeDesc fields[] = {
        {},
        { 5, "type", 0x0, 1, 0x2, nullptr, 4, 4 },
        { 13, "hEntity", 0x4, 1, 0x2, nullptr, 4, 4 },
        { 2, "fieldName", 0x8, 1, 0x2, nullptr, 8, 8 },
        { 2, "modelName", 0x10, 1, 0x2, nullptr, 8, 8 },
        { 24, "positionAndOrientation", 0x18, 1, 0x2, nullptr, 48, 4 },
        { 3, "velocity", 0x48, 1, 0x2, nullptr, 12, 4 },
        { 3, "angularVelocity", 0x54, 1, 0x2, nullptr, 12, 4 },
    };
    g_DataMap_141722AC0.dataNumFields = 7;
    g_DataMap_141722AC0.dataDesc = fields + 1;
    return &g_DataMap_141722AC0;
}

// @decomp va=0x1408a2230 symbol=PredMapInit_ReflectDamage status=cleaned name=PredMapInit<ReflectDamage> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_ReflectDamage()
{
    static StaticDtor<Dtor_14124DDE0> s_guard;
    (void)&s_guard;
    g_DataMap_141722A40.pBaseMap = &g_DataMap_141722B60;
    static TypeDesc fields[] = {
        {},
        { 6, "m_reflectDamage", 0x80, 1, 0x2, nullptr, 1, 1 },
        { 3, "m_damageForceDirections", 0x84, 1, 0x2, nullptr, 12, 4 },
        { 13, "m_hTarget", 0x90, 1, 0x2, nullptr, 4, 4 },
    };
    g_DataMap_141722A40.dataNumFields = 3;
    g_DataMap_141722A40.dataDesc = fields + 1;
    return &g_DataMap_141722A40;
}

// @decomp va=0x140853dd0 symbol=PredMapInit_VelocityWindow status=cleaned name=PredMapInit<VelocityWindow> subsys=client_entities
extern "C" DECOMP_NOINLINE DataMap* PredMapInit_VelocityWindow()
{
    static TypeDesc fields[] = {
        {},
        { 3, "velocity", 0x8, 1, 0x100, nullptr, 12, 4 },
        { 16, "beginTime", 0x14, 1, 0x100, nullptr, 4, 4 },
        { 16, "endTime", 0x18, 1, 0x100, nullptr, 4, 4 },
    };
    g_DataMap_141723560.dataNumFields = 3;
    g_DataMap_141723560.dataDesc = fields + 1;
    return &g_DataMap_141723560;
}
} // namespace ClientPredMaps
