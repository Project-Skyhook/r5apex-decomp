// @decomp-flags /GA
// @decomp-remove-flags /GT
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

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
} using namespace ClientEnvPredMaps;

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
