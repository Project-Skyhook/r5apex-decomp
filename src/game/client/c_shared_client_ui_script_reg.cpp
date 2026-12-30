// @decomp-flags /GA
// @decomp-remove-flag /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Client_RegisterSharedClientAndUIScriptFunctions
// ---------------------------------------------------------------------------

extern "C" void*** g_scriptService_14D415040;

// @decomp va=0x140772df0 symbol=NotifyCharacterSelectBeginEnd status=cleaned name=NotifyCharacterSelectBeginEnd subsys=client_entities
extern "C" DECOMP_NOINLINE void NotifyCharacterSelectBeginEnd(bool active)
{
    using Setter = void (*)(void*, bool);
    reinterpret_cast<Setter>((*g_scriptService_14D415040)[0x6b8 / sizeof(void*)])(g_scriptService_14D415040, active);
}

// @decomp va=0x140772e10 symbol=RequireVolumetricLighting status=cleaned name=RequireVolumetricLighting subsys=client_entities
extern "C" DECOMP_NOINLINE void RequireVolumetricLighting(bool required)
{
    using Setter = void (*)(void*, bool);
    reinterpret_cast<Setter>((*g_scriptService_14D415040)[0x6a8 / sizeof(void*)])(g_scriptService_14D415040, required);
}

// @decomp va=0x140772e30 symbol=LevelInfo_SetPlaneHeight status=cleaned name=LevelInfo_SetPlaneHeight subsys=client_entities
extern "C" DECOMP_NOINLINE void LevelInfo_SetPlaneHeight(float height)
{
    using Setter = void (*)(void*, float);
    reinterpret_cast<Setter>((*g_scriptService_14D415040)[0x6d0 / sizeof(void*)])(g_scriptService_14D415040, height);
}

// @decomp va=0x140772e50 symbol=LevelInfo_SetSeaHeight status=cleaned name=LevelInfo_SetSeaHeight subsys=client_entities
extern "C" DECOMP_NOINLINE void LevelInfo_SetSeaHeight(float height)
{
    using Setter = void (*)(void*, float);
    reinterpret_cast<Setter>((*g_scriptService_14D415040)[0x6d8 / sizeof(void*)])(g_scriptService_14D415040, height);
}

extern "C" float g_MinExposureMultiplier_14171FB2C;

// @decomp va=0x1407720c0 symbol=ScriptAutoExposureSetMinExposureMultiplier status=cleaned name=ScriptAutoExposureSetMinExposureMultiplier subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptAutoExposureSetMinExposureMultiplier(float value)
{
    g_MinExposureMultiplier_14171FB2C = value;
}

extern "C" float g_MaxExposureMultiplier_141720634;

// @decomp va=0x1407720d0 symbol=ScriptAutoExposureSetMaxExposureMultiplier status=cleaned name=ScriptAutoExposureSetMaxExposureMultiplier subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptAutoExposureSetMaxExposureMultiplier(float value)
{
    g_MaxExposureMultiplier_141720634 = value;
}

extern "C" float g_ExposureCompensation_14D474E0C;

// @decomp va=0x1407720e0 symbol=ScriptAutoExposureSetExposureCompensation status=cleaned name=ScriptAutoExposureSetExposureCompensation subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptAutoExposureSetExposureCompensation(float value)
{
    g_ExposureCompensation_14D474E0C = value;
}

extern "C" float g_ExposureCompensationBias_14D415298;

// @decomp va=0x1407720f0 symbol=ScriptAutoExposureSetExposureCompensationBias status=cleaned name=ScriptAutoExposureSetExposureCompensationBias subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptAutoExposureSetExposureCompensationBias(float value)
{
    g_ExposureCompensationBias_14D415298 = value;
}

extern "C" bool g_DoFDilateInfocus_14D46CBDB;

// @decomp va=0x140772100 symbol=ScriptDoFSetDilateInfocus status=cleaned name=ScriptDoFSetDilateInfocus subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptDoFSetDilateInfocus(bool enabled)
{
    g_DoFDilateInfocus_14D46CBDB = enabled;
}

namespace
{
struct MapSettings
{
    byte pad[0xa19];
    bool fogEnabled;
    byte padA1A[2];
    float csmTexelScaleX;
    float csmTexelScaleY;
    float csmStartDistance;
    float bloomScale;
};

struct FlashState
{
    float red, green, blue;
    float holdTime, fadeTime;
    float startTime;
};

struct Globals
{
    byte pad[0x10];
    float curtime;
};

struct ClientEntity
{
    void** methods;
    byte pad08[0x38c];
    u32 flags;
    byte pad398[0x188];
    bool clientOnly;
};

extern "C" MapSettings* g_MapSettings_168160A78;
extern "C" FlashState g_ScreenFlash_168590DD0;
extern "C" Globals* g_Globals_14171F448;
extern "C" bool g_SonyMultiplayer_14D413E14;
extern "C" void DevWarning_8ddb70(const char*, ...);
}

// @decomp va=0x1407726b0 symbol=Script_SetMapSetting_BloomScale status=cleaned name=Script_SetMapSetting_BloomScale subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetMapSetting_BloomScale(float scale)
{
    g_MapSettings_168160A78->bloomScale = scale;
}

// @decomp va=0x1407726c0 symbol=Script_SetMapSetting_FogEnabled status=cleaned name=Script_SetMapSetting_FogEnabled subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetMapSetting_FogEnabled(bool enabled)
{
    g_MapSettings_168160A78->fogEnabled = enabled;
}

// @decomp va=0x1407726d0 symbol=Script_SetMapSetting_CsmTexelScale status=cleaned name=Script_SetMapSetting_CsmTexelScale subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetMapSetting_CsmTexelScale(float x, float y)
{
    MapSettings* settings = g_MapSettings_168160A78;
    settings->csmTexelScaleX = x;
    settings->csmTexelScaleY = y;
}

// @decomp va=0x1407726f0 symbol=Script_SetMapSetting_CsmStartDistance status=cleaned name=Script_SetMapSetting_CsmStartDistance subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetMapSetting_CsmStartDistance(float distance)
{
    g_MapSettings_168160A78->csmStartDistance = distance;
}

// @decomp va=0x140774930 symbol=Script_ScreenFlash status=cleaned name=Script_ScreenFlash subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_ScreenFlash(float red, float green, float blue, float holdTime, float fadeTime)
{
    g_ScreenFlash_168590DD0.red = red;
    g_ScreenFlash_168590DD0.green = green;
    g_ScreenFlash_168590DD0.blue = blue;
    g_ScreenFlash_168590DD0.holdTime = holdTime;
    g_ScreenFlash_168590DD0.fadeTime = fadeTime;
    g_ScreenFlash_168590DD0.startTime = g_Globals_14171F448->curtime;
}

// @decomp va=0x140774980 symbol=Script_SetIsConsideredSonyMultiplayer status=cleaned name=Script_SetIsConsideredSonyMultiplayer subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetIsConsideredSonyMultiplayer(bool enabled)
{
    g_SonyMultiplayer_14D413E14 = enabled;
}

// @decomp va=0x140774990 symbol=Script_SetAnimateInStaticShadow status=cleaned name=Script_SetAnimateInStaticShadow subsys=client_entities
extern "C" DECOMP_NOINLINE void Script_SetAnimateInStaticShadow(ClientEntity* entity, bool enabled)
{
    if (!entity)
        DevWarning_8ddb70("Is not an entity.\n");
    else
    {
        using Setter = void (*)(ClientEntity*, bool);
        reinterpret_cast<Setter>(entity->methods[0x610 / sizeof(void*)])(entity, enabled);
    }
}

// @decomp va=0x1407749b0 symbol=ScriptForceDrawWhileParented status=cleaned name=ScriptForceDrawWhileParented subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptForceDrawWhileParented(ClientEntity* entity, bool enabled)
{
    if (!entity)
        DevWarning_8ddb70("Bad entity parameter");
    else if (!entity->clientOnly)
        DevWarning_8ddb70("Client may only call this function on client-only entities");
    else if (enabled)
        entity->flags |= 8;
    else
        entity->flags &= ~8u;
}

namespace SharedClientUIScriptRegistration
{

struct ParamVec
{
    u32* m_pMemory;        // +0x00
    s64  m_nCapacity;      // +0x08
    s64  m_nCountAndGrow;  // +0x10
    s32  m_nSize;          // +0x18
    s32  m_nPad1c;         // +0x1c
    void Clear();
};

struct ScriptFuncBinding
{
    const char* m_pszScriptName;   // +0x00
    const char* m_pszFunction;     // +0x08
    const char* m_pszDescription;  // +0x10
    const char* m_pszReturnType;   // +0x18
    const char* m_pszArgTypes;     // +0x20
    u8          m_b28;             // +0x28
    u8          m_bIsStatic;       // +0x29
    u8          pad_2a[2];
    s32         m_nFlags;          // +0x2c
    const char* m_pParamTypes;     // +0x30
    s32         m_nParamCount;     // +0x38
    s32         m_nReturnType;     // +0x3c
    ParamVec    m_ParamVec;        // +0x40
    void*       m_pAdapter;        // +0x60
    ScriptFuncBinding();
    ~ScriptFuncBinding();
};

} // namespace SharedClientUIScriptRegistration

using namespace SharedClientUIScriptRegistration;

extern "C"
{
    extern void* g_pClientUIScriptVM;
    void ScriptParamVec_Clear(void* v);
    void ScriptVM_RegisterFunction(void* vm, ScriptFuncBinding* b, bool bFlag);
    void ScriptVM_RegisterBinding(void* vm, ScriptFuncBinding* b, s32 a3, bool a4, bool a5);
    void SharedClientUI_deduce_140317360(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_140698220(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_140698290(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_140698300(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_140698ce0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_140698e30(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_140698ea0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1406993d0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1406995a0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1406997e0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_140699c20(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_14069a0c0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_14069a750(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_14069b9f0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_14069c2c0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_14070afd0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2500(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a26b0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2800(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2900(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a29d0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2a70(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2b70(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2c40(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2ce0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2e00(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a2ed0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a30f0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a3190(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a3290(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a3390(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a34e0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a35e0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a3730(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a3880(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a39d0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a3ad0(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_deduce_1407a3b40(ScriptFuncBinding* b, void* fn);
    void SharedClientUI_fn_140630a20();
    void SharedClientUI_fn_1406eae10();
    void SharedClientUI_fn_1406eb470();
    void SharedClientUI_fn_1406eb5e0();
    void SharedClientUI_fn_1406eb7e0();
    void SharedClientUI_fn_1406eba80();
    void SharedClientUI_fn_1406ebda0();
    void SharedClientUI_fn_1406ec070();
    void SharedClientUI_fn_1406ec380();
    void SharedClientUI_fn_1406ec590();
    void SharedClientUI_fn_1406ee2e0();
    void SharedClientUI_fn_1406ee400();
    void SharedClientUI_fn_1406ee520();
    void SharedClientUI_fn_140722950();
    void SharedClientUI_fn_140771120();
    void SharedClientUI_fn_140771170();
    void SharedClientUI_fn_1407711b0();
    void SharedClientUI_fn_140771290();
    void SharedClientUI_fn_140771450();
    void SharedClientUI_fn_1407715c0();
    void SharedClientUI_fn_140771820();
    void SharedClientUI_fn_1407718c0();
    void SharedClientUI_fn_140771920();
    void SharedClientUI_fn_140771930();
    void SharedClientUI_fn_1407719c0();
    void SharedClientUI_fn_140771aa0();
    void SharedClientUI_fn_140771c60();
    void SharedClientUI_fn_140771f70();
    void SharedClientUI_fn_140771fe0();
    void SharedClientUI_fn_140772070();
    void SharedClientUI_fn_1407724f0();
    void SharedClientUI_fn_140772580();
    void SharedClientUI_fn_140772610();
    void SharedClientUI_fn_140772770();
    void SharedClientUI_fn_1407727c0();
    void SharedClientUI_fn_140772840();
    void SharedClientUI_fn_140772880();
    void SharedClientUI_fn_1407728c0();
    void SharedClientUI_fn_140772950();
    void SharedClientUI_fn_140772990();
    void SharedClientUI_fn_1407729d0();
    void SharedClientUI_fn_1407729f0();
    void SharedClientUI_fn_140772b00();
    void SharedClientUI_fn_140772c40();
    void SharedClientUI_fn_140772cf0();
    void SharedClientUI_fn_140772d20();
    void SharedClientUI_fn_1407733c0();
    void SharedClientUI_fn_140773700();
    void SharedClientUI_fn_140774720();
    void SharedClientUI_fn_140774880();
    void SharedClientUI_fn_140791780();
    void SharedClientUI_fn_140870810();
    void SharedClientUI_fn_1408708d0();
    void SharedClientUI_fn_140870990();
    void ScriptAdapter_1407a2ff0();
    void ScriptAdapter_1407a3030();
    void ScriptAdapter_1407a3070();
    void ScriptAdapter_1407a30b0();
    void ScriptAdapter_1407a3c10();
    void ScriptAdapter_1407a3cd0();
    void ScriptAdapter_1407a3e20();
    void ScriptAdapter_1407a3f70();
    void ScriptAdapter_1407a4000();
    void ScriptAdapter_1407a40a0();
    void ScriptAdapter_1407a4230();
    void ScriptAdapter_1407a43f0();
    void ScriptAdapter_1407a4430();
    void ScriptAdapter_1407a4470();
    void ScriptAdapter_1407a44b0();
    void ScriptAdapter_1407a4560();
    void ScriptAdapter_1407a45e0();
    void ScriptAdapter_1407a4670();
    void ScriptAdapter_1407a46b0();
    void ScriptAdapter_1407a46f0();
    void ScriptAdapter_1407a4780();
    void ScriptAdapter_1407a48b0();
    void ScriptAdapter_1407a48f0();
    void ScriptAdapter_1407a4930();
    void ScriptAdapter_1407a4970();
    void ScriptAdapter_1407a4ac0();
    void ScriptAdapter_1407a4c20();
    void ScriptAdapter_1407a4df0();
    void ScriptAdapter_1407a4fb0();
    void ScriptAdapter_1407a51a0();
    void ScriptAdapter_1407a5330();
    void ScriptAdapter_1407a5370();
    void ScriptAdapter_1407a53c0();
    void ScriptAdapter_1407a5410();
    void ScriptAdapter_1407a5460();
    void ScriptAdapter_1407a54b0();
    void ScriptAdapter_1407a5500();
    void ScriptAdapter_1407a5550();
    void ScriptAdapter_1407a55a0();
    void ScriptAdapter_1407a55f0();
    void ScriptAdapter_1407a5640();
    void ScriptAdapter_1407a5730();
    void ScriptAdapter_1407a5810();
    void ScriptAdapter_1407a5900();
    void ScriptAdapter_1407a59f0();
    void ScriptAdapter_1407a5b20();
    void ScriptAdapter_1407a5b60();
    void ScriptAdapter_1407a5ba0();
    void ScriptAdapter_1407a5be0();
    void ScriptAdapter_1407a5c20();
    void ScriptAdapter_1407a5c60();
    void ScriptAdapter_1407a5ca0();
    void ScriptAdapter_1407a5ce0();
    void ScriptAdapter_1407a5d20();
    void ScriptAdapter_1407a5e20();
    void ScriptAdapter_1407a5ea0();
    void ScriptAdapter_1407a5ee0();
    void ScriptAdapter_1407a5f70();
    void ScriptAdapter_1407a83c0();
    void ScriptAdapter_1407aa0d0();
    void ScriptAdapter_1407aadc0();
    void ScriptAdapter_1407aae40();
    void ScriptAdapter_1407aaeb0();
    void ScriptAdapter_1407aaf30();
    void ScriptAdapter_1407ad660();
    void ScriptAdapter_1407ad7c0();
    void ScriptAdapter_1407aedf0();
    void ScriptAdapter_1407aee30();
    void ScriptAdapter_1407aeeb0();
    void ScriptAdapter_1407af020();
    void ScriptAdapter_1407af080();
    void ScriptAdapter_1407af130();
    void ScriptAdapter_1407af1e0();
    void ScriptAdapter_1407af290();
    void ScriptAdapter_1407af300();
    void ScriptAdapter_1407af3a0();
    void ScriptAdapter_1407af440();
    void ScriptAdapter_1407af500();
    void ScriptAdapter_1407af590();
    void ScriptAdapter_1407af5d0();
    void ScriptAdapter_1407af610();
    void ScriptAdapter_1407af650();
    void ScriptAdapter_1407af700();
    void ScriptAdapter_1407af7e0();
    void ScriptAdapter_1407af830();
    void ScriptAdapter_1407af890();
    void ScriptAdapter_1407af8d0();
    void ScriptAdapter_1407af930();
    void ScriptAdapter_1407af980();
    void ScriptAdapter_1407af9f0();
    void ScriptAdapter_1407afa80();
    void ScriptAdapter_1407afaf0();
    void ScriptAdapter_1407afb60();
    void ScriptAdapter_1407afbc0();
    void ScriptAdapter_1407afc20();
    void ScriptAdapter_1407afc70();
    void ScriptAdapter_1407afcc0();
    void ScriptAdapter_1407afd90();
    void ScriptAdapter_1407afde0();
    void ScriptAdapter_1407afe30();
    void ScriptAdapter_1407afee0();
    void ScriptAdapter_1407aff70();
    void ScriptAdapter_1407b0000();
    void ScriptAdapter_1407b0070();
    void ScriptAdapter_1407b00e0();
    void ScriptAdapter_1407b0170();
    void ScriptAdapter_1407b0240();
    void ScriptAdapter_1407b02f0();
    void ScriptAdapter_1407b03b0();
    void ScriptAdapter_1407b0420();
    void ScriptAdapter_1407b04b0();
    void ScriptAdapter_1407b0530();
    void ScriptAdapter_1407b0590();
    void ScriptAdapter_1407b05f0();
    void ScriptAdapter_1407b0630();
    void ScriptAdapter_1407b06a0();
    void ScriptAdapter_1407b0700();
    void ScriptAdapter_1407b0760();
    void ScriptAdapter_1407b0810();
    void ScriptAdapter_1407b0880();
    void ScriptAdapter_1407b08f0();
    void ScriptAdapter_1407b0990();
    void ScriptAdapter_1407b09f0();
    void ScriptAdapter_1407b0a70();
    void ScriptAdapter_1407b0ac0();
    void ScriptAdapter_1407b0b40();
    void ScriptAdapter_1407b0bc0();
    void ScriptAdapter_1407b0c10();
    void ScriptAdapter_1407b0c70();
    void ScriptAdapter_1407b0cf0();
    void ScriptAdapter_1407b0d40();
    void ScriptAdapter_1407b0da0();
    void ScriptAdapter_1407b0e00();
    void ScriptAdapter_1407b0e90();
    void ScriptAdapter_1407b0f00();
    void ScriptAdapter_1407b0fe0();
    void ScriptAdapter_1407b10b0();
    void ScriptAdapter_1407b11a0();
    void ScriptAdapter_1407b12b0();
    void ScriptAdapter_1407b1390();
    void ScriptAdapter_1407b13d0();
    void ScriptAdapter_1407b1410();
    void ScriptAdapter_1407b1470();
    void ScriptAdapter_1407b14d0();
    void ScriptAdapter_1407b1530();
    void ScriptAdapter_1407b1590();
    void ScriptAdapter_1407b1620();
    void ScriptAdapter_1407b1760();
    void ScriptAdapter_1407b18a0();
    void ScriptAdapter_1407b1960();
    void ScriptAdapter_1407b19f0();
    void ScriptAdapter_1407b1a40();
    void ScriptAdapter_1407b1b30();
    void ScriptAdapter_1407b1ba0();
    void ScriptAdapter_1407b1c10();
    void ScriptAdapter_1407b1c90();
    void ScriptAdapter_1407b1d40();
    void ScriptAdapter_1407b1dc0();
    void ScriptAdapter_1407b1e40();
    void ScriptAdapter_1407b1ec0();
    void ScriptAdapter_1407b1f20();
    void ScriptAdapter_1407b1f90();
    void ScriptAdapter_1407b2070();
    void ScriptAdapter_1407b2110();
    void ScriptAdapter_1407b21f0();
    void ScriptAdapter_1407b22c0();
    void ScriptAdapter_1407b2390();
    void ScriptAdapter_1407b2420();
    void SharedClientUI_post_140871830();
}

// @decomp va=0x140774a00 symbol=Client_RegisterSharedClientAndUIScriptFunctions status=cleaned name=Client_RegisterSharedClientAndUIScriptFunctions subsys=client_entities
extern "C" void Client_RegisterSharedClientAndUIScriptFunctions()
{
    void* vm = g_pClientUIScriptVM;
    {
        static ScriptFuncBinding s_sh_0;
        s_sh_0.m_pszDescription = "Asks specified model to stream in (pretends it is visible for about two seconds.)";
        s_sh_0.m_ParamVec.m_nSize = 0;
        s_sh_0.m_pszScriptName = "StreamModelHint";
        s_sh_0.m_pParamTypes = nullptr;
        s_sh_0.m_pszFunction = "ScriptStreamModelHint";
        s_sh_0.m_nParamCount = 0;
        s_sh_0.m_bIsStatic = 0;
        s_sh_0.m_pszReturnType = "void";
        s_sh_0.m_pszArgTypes = "asset model";
        s_sh_0.m_nFlags = 0;
        SharedClientUI_deduce_140698e30(&s_sh_0, (void*)&SharedClientUI_fn_140771170);
        s_sh_0.m_pAdapter = (void*)&ScriptAdapter_1407b2420;
        ScriptVM_RegisterBinding(vm, &s_sh_0, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_1;
        s_sh_1.m_ParamVec.m_nSize = 0;
        s_sh_1.m_pszDescription = "Returns true if specified model is streamed in.";
        s_sh_1.m_pParamTypes = nullptr;
        s_sh_1.m_pszScriptName = "StreamModelIsResident";
        s_sh_1.m_nParamCount = 0;
        s_sh_1.m_pszFunction = "ScriptStreamModelIsResident";
        s_sh_1.m_bIsStatic = 0;
        s_sh_1.m_pszReturnType = "bool";
        s_sh_1.m_pszArgTypes = "asset model";
        s_sh_1.m_nFlags = 0;
        SharedClientUI_deduce_140317360(&s_sh_1, (void*)&SharedClientUI_fn_140771120);
        s_sh_1.m_pAdapter = (void*)&ScriptAdapter_1407b2390;
        ScriptVM_RegisterBinding(vm, &s_sh_1, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_2;
        s_sh_2.m_ParamVec.m_nSize = 0;
        s_sh_2.m_pszDescription = "Spawns a client only gib. Parameters are: string modelName, Vector origin, Vector angles, Vector forceDir, Vector angularImpulse, float duration, float cullFarDist, float cullRadius";
        s_sh_2.m_pParamTypes = nullptr;
        s_sh_2.m_pszScriptName = "CreateClientsideGib";
        s_sh_2.m_nParamCount = 0;
        s_sh_2.m_pszFunction = "ScriptCreateClientSideGib";
        s_sh_2.m_bIsStatic = 0;
        s_sh_2.m_pszReturnType = "void";
        s_sh_2.m_pszArgTypes = "asset modelName, vector origin, vector angles, vector forceDir, vector velAngles, float duration, float cullFarDist, float cullRadius";
        s_sh_2.m_nFlags = 0;
        SharedClientUI_deduce_1407a2500(&s_sh_2, (void*)&SharedClientUI_fn_1407711b0);
        s_sh_2.m_pAdapter = (void*)&ScriptAdapter_1407b22c0;
        ScriptVM_RegisterBinding(vm, &s_sh_2, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_3;
        s_sh_3.m_ParamVec.m_nSize = 0;
        s_sh_3.m_pszDescription = "Spawns a client only gib and corresponding body group model gibs. Parameters are: string modelName, Vector origin, Vector angles, Vector forceDir, Vector angularImpulse, float duration, float cullFarDist, float cullRadius";
        s_sh_3.m_pParamTypes = nullptr;
        s_sh_3.m_pszScriptName = "CreateClientsideGibWithBodyGroupGibs";
        s_sh_3.m_nParamCount = 0;
        s_sh_3.m_pszFunction = "ScriptCreateClientSideGibWithBodyGroupGibs";
        s_sh_3.m_bIsStatic = 0;
        s_sh_3.m_pszReturnType = "void";
        s_sh_3.m_pszArgTypes = "asset modelName, vector origin, vector angles, vector forceDir, vector velAngles, float duration, float cullFarDist, float cullRadius";
        s_sh_3.m_nFlags = 0;
        SharedClientUI_deduce_1407a2500(&s_sh_3, (void*)&SharedClientUI_fn_140771290);
        s_sh_3.m_pAdapter = (void*)&ScriptAdapter_1407b21f0;
        ScriptVM_RegisterBinding(vm, &s_sh_3, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_4;
        s_sh_4.m_ParamVec.m_nSize = 0;
        s_sh_4.m_pszDescription = "Spawns a client only VGui Screen.";
        s_sh_4.m_pParamTypes = nullptr;
        s_sh_4.m_pszScriptName = "CreateClientsideVGuiScreen";
        s_sh_4.m_nParamCount = 0;
        s_sh_4.m_pszFunction = "ScriptCreateClientSideVGuiScreen";
        s_sh_4.m_bIsStatic = 0;
        s_sh_4.m_pszReturnType = nullptr;
        s_sh_4.m_pszArgTypes = nullptr;
        s_sh_4.m_nFlags = 0;
        SharedClientUI_deduce_1407a26b0(&s_sh_4, (void*)&SharedClientUI_fn_140771450);
        s_sh_4.m_pAdapter = (void*)&ScriptAdapter_1407b2110;
        ScriptVM_RegisterBinding(vm, &s_sh_4, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_5;
        s_sh_5.m_ParamVec.m_nSize = 0;
        s_sh_5.m_pszDescription = "Shakes the screen on the local, active client. Takes four parameters: amplitude (strength of the shake), frequency (how many oscillations over the given duration), duration (how long to shake for), and direction (the direction to shake along, pass in a zero vector to do a 'direction-less' shake instead, which uses a different (older) shaking algorithm. WARNING: Shaking with too much amplitude might push the camera out of the world!";
        s_sh_5.m_pParamTypes = nullptr;
        s_sh_5.m_pszScriptName = "ClientScreenShake";
        s_sh_5.m_nParamCount = 0;
        s_sh_5.m_pszFunction = "Script_ClientScreenShake";
        s_sh_5.m_bIsStatic = 0;
        s_sh_5.m_pszReturnType = nullptr;
        s_sh_5.m_pszArgTypes = nullptr;
        s_sh_5.m_nFlags = 0;
        SharedClientUI_deduce_1407a2800(&s_sh_5, (void*)&SharedClientUI_fn_140771820);
        s_sh_5.m_pAdapter = (void*)&ScriptAdapter_1407b2070;
        ScriptVM_RegisterBinding(vm, &s_sh_5, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_6;
        s_sh_6.m_ParamVec.m_nSize = 0;
        s_sh_6.m_pszDescription = "Shakes the screen on the local, active client.";
        s_sh_6.m_pParamTypes = nullptr;
        s_sh_6.m_pszScriptName = "ClientCockpitShake";
        s_sh_6.m_nParamCount = 0;
        s_sh_6.m_pszFunction = "ScriptClientCockpitShake";
        s_sh_6.m_bIsStatic = 0;
        s_sh_6.m_pszReturnType = nullptr;
        s_sh_6.m_pszArgTypes = nullptr;
        s_sh_6.m_nFlags = 0;
        SharedClientUI_deduce_1407a2800(&s_sh_6, (void*)&SharedClientUI_fn_1407718c0);
        s_sh_6.m_pAdapter = (void*)&ScriptAdapter_1407b1f90;
        ScriptVM_RegisterBinding(vm, &s_sh_6, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_7;
        s_sh_7.m_ParamVec.m_nSize = 0;
        s_sh_7.m_pszDescription = "Spawns a client-only point camera.";
        s_sh_7.m_pParamTypes = nullptr;
        s_sh_7.m_pszScriptName = "CreateClientSidePointCamera";
        s_sh_7.m_nParamCount = 0;
        s_sh_7.m_pszFunction = "ScriptCreateClientSidePointCamera";
        s_sh_7.m_bIsStatic = 0;
        s_sh_7.m_pszReturnType = nullptr;
        s_sh_7.m_pszArgTypes = nullptr;
        s_sh_7.m_nFlags = 0;
        SharedClientUI_deduce_14069b9f0(&s_sh_7, (void*)&SharedClientUI_fn_140771920);
        s_sh_7.m_pAdapter = (void*)&ScriptAdapter_1407b1f20;
        ScriptVM_RegisterBinding(vm, &s_sh_7, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_8;
        s_sh_8.m_ParamVec.m_nSize = 0;
        s_sh_8.m_pszArgTypes = "vector vecOrigin, vector vecAngles, asset model";
        s_sh_8.m_pszDescription = "Spawns a client-only prop_dynamic.";
        s_sh_8.m_pszScriptName = "CreateClientSidePropDynamic";
        s_sh_8.m_pParamTypes = nullptr;
        s_sh_8.m_pszFunction = "ScriptCreateClientSidePropDynamic";
        s_sh_8.m_nParamCount = 0;
        s_sh_8.m_bIsStatic = 0;
        s_sh_8.m_pszReturnType = "entity";
        s_sh_8.m_nFlags = 0;
        SharedClientUI_deduce_1407a2900(&s_sh_8, (void*)&SharedClientUI_fn_140771930);
        s_sh_8.m_pAdapter = (void*)&ScriptAdapter_1407b1ec0;
        ScriptVM_RegisterBinding(vm, &s_sh_8, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_9;
        s_sh_9.m_pszDescription = "Spawns a client-only prop_dynamic.";
        s_sh_9.m_pszArgTypes = "entity, asset modelName";
        s_sh_9.m_ParamVec.m_nSize = 0;
        s_sh_9.m_pszScriptName = "CreateClientSidePropDynamicClone";
        s_sh_9.m_pParamTypes = nullptr;
        s_sh_9.m_pszFunction = "ScriptCreateClientSidePropDynamicClone";
        s_sh_9.m_nParamCount = 0;
        s_sh_9.m_bIsStatic = 0;
        s_sh_9.m_pszReturnType = "entity";
        s_sh_9.m_nFlags = 0;
        SharedClientUI_deduce_1407a29d0(&s_sh_9, (void*)&SharedClientUI_fn_1407719c0);
        s_sh_9.m_pAdapter = (void*)&ScriptAdapter_1407b1e40;
        ScriptVM_RegisterBinding(vm, &s_sh_9, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_10;
        s_sh_10.m_ParamVec.m_nSize = 0;
        s_sh_10.m_pszDescription = "Spawns a client-only light_dynamic.";
        s_sh_10.m_pParamTypes = nullptr;
        s_sh_10.m_pszScriptName = "CreateClientSideDynamicLight";
        s_sh_10.m_nParamCount = 0;
        s_sh_10.m_pszFunction = "ScriptCreateClientSideDynamicLight";
        s_sh_10.m_bIsStatic = 0;
        s_sh_10.m_pszReturnType = nullptr;
        s_sh_10.m_pszArgTypes = nullptr;
        s_sh_10.m_nFlags = 0;
        SharedClientUI_deduce_1407a2a70(&s_sh_10, (void*)&SharedClientUI_fn_140630a20);
        s_sh_10.m_pAdapter = (void*)&ScriptAdapter_1407b1dc0;
        ScriptVM_RegisterBinding(vm, &s_sh_10, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_11;
        s_sh_11.m_ParamVec.m_nSize = 0;
        s_sh_11.m_pszDescription = "Spawns a client-only ambient_generic.";
        s_sh_11.m_pParamTypes = nullptr;
        s_sh_11.m_pszArgTypes = "vector vecOrigin, string soundName, float radius";
        s_sh_11.m_nParamCount = 0;
        s_sh_11.m_pszScriptName = "CreateClientSideAmbientGeneric";
        s_sh_11.m_pszFunction = "ScriptCreateClientSideAmbientGeneric";
        s_sh_11.m_bIsStatic = 0;
        s_sh_11.m_pszReturnType = "entity";
        s_sh_11.m_nFlags = 0;
        SharedClientUI_deduce_1407a2b70(&s_sh_11, (void*)&SharedClientUI_fn_140771aa0);
        s_sh_11.m_pAdapter = (void*)&ScriptAdapter_1407b1d40;
        ScriptVM_RegisterBinding(vm, &s_sh_11, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_12;
        s_sh_12.m_ParamVec.m_nSize = 0;
        s_sh_12.m_pszDescription = "Force entity to be drawn even while parented to an invisible entity (such as the first person player)";
        s_sh_12.m_pParamTypes = nullptr;
        s_sh_12.m_pszScriptName = "SetForceDrawWhileParented";
        s_sh_12.m_nParamCount = 0;
        s_sh_12.m_pszFunction = "ScriptForceDrawWhileParented";
        s_sh_12.m_bIsStatic = 0;
        s_sh_12.m_pszReturnType = nullptr;
        s_sh_12.m_pszArgTypes = nullptr;
        s_sh_12.m_nFlags = 0;
        SharedClientUI_deduce_1407a2c40(&s_sh_12, (void*)&ScriptForceDrawWhileParented);
        s_sh_12.m_pAdapter = (void*)&ScriptAdapter_1407b1c90;
        ScriptVM_RegisterBinding(vm, &s_sh_12, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_13;
        s_sh_13.m_ParamVec.m_nSize = 0;
        s_sh_13.m_pszDescription = "entity baseEnt, bool val";
        s_sh_13.m_pParamTypes = nullptr;
        s_sh_13.m_pszScriptName = "SetAnimateInStaticShadow";
        s_sh_13.m_nParamCount = 0;
        s_sh_13.m_pszFunction = "Script_SetAnimateInStaticShadow";
        s_sh_13.m_bIsStatic = 0;
        s_sh_13.m_pszReturnType = nullptr;
        s_sh_13.m_pszArgTypes = nullptr;
        s_sh_13.m_nFlags = 0;
        SharedClientUI_deduce_1407a2c40(&s_sh_13, (void*)&Script_SetAnimateInStaticShadow);
        s_sh_13.m_pAdapter = (void*)&ScriptAdapter_1407b1c10;
        ScriptVM_RegisterBinding(vm, &s_sh_13, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_14;
        s_sh_14.m_ParamVec.m_nSize = 0;
        s_sh_14.m_pszScriptName = "SetAnnouncementIsActive";
        s_sh_14.m_pszDescription = "Updates RUI sys.game.announcement* vars.";
        s_sh_14.m_pszFunction = "Script_SetAnnouncementIsActive";
        s_sh_14.m_pParamTypes = nullptr;
        s_sh_14.m_pAdapter = (void*)&ScriptAdapter_1407b1ba0;
        s_sh_14.m_nParamCount = 0;
        s_sh_14.m_nReturnType = 0;
        s_sh_14.m_bIsStatic = 0;
        s_sh_14.m_pszReturnType = "void";
        s_sh_14.m_pszArgTypes = "";
        s_sh_14.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_sh_14, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_15;
        s_sh_15.m_pszDescription = "Updates RUI sys.game.announcement* vars.";
        s_sh_15.m_pszScriptName = "ClearAnnouncementIsActive";
        s_sh_15.m_ParamVec.m_nSize = 0;
        s_sh_15.m_pszFunction = "Script_ClearAnnouncementIsActive";
        s_sh_15.m_pParamTypes = nullptr;
        s_sh_15.m_pAdapter = (void*)&ScriptAdapter_1407b1b30;
        s_sh_15.m_nParamCount = 0;
        s_sh_15.m_nReturnType = 0;
        s_sh_15.m_bIsStatic = 0;
        s_sh_15.m_pszReturnType = "void";
        s_sh_15.m_pszArgTypes = "";
        s_sh_15.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_sh_15, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_16;
        s_sh_16.m_ParamVec.m_nSize = 0;
        s_sh_16.m_pszDescription = "Flashes the game window on the taskbar if it isn't focused.";
        s_sh_16.m_pParamTypes = nullptr;
        s_sh_16.m_pszScriptName = "FlashGameWindow";
        s_sh_16.m_nParamCount = 0;
        s_sh_16.m_nReturnType = 0;
        s_sh_16.m_pszFunction = "Script_ClientFlashGameWindow";
        s_sh_16.m_bIsStatic = 0;
        s_sh_16.m_pAdapter = (void*)&ScriptAdapter_1407a83c0;
        s_sh_16.m_pszReturnType = nullptr;
        s_sh_16.m_pszArgTypes = nullptr;
        s_sh_16.m_nFlags = 0;
        ScriptVM_RegisterBinding(vm, &s_sh_16, 0, false, false);
    }
    {
        static ScriptFuncBinding s_sh_17;
        s_sh_17.m_pszDescription = "";
        s_sh_17.m_pszArgTypes = "float colorR, float colorG, float colorB, float holdTime, float fadeTime";
        s_sh_17.m_ParamVec.m_nSize = 0;
        s_sh_17.m_pszScriptName = "ScreenFlash";
        s_sh_17.m_pParamTypes = nullptr;
        s_sh_17.m_pszFunction = "Script_ScreenFlash";
        s_sh_17.m_nParamCount = 0;
        s_sh_17.m_bIsStatic = 0;
        s_sh_17.m_pszReturnType = "void";
        s_sh_17.m_nFlags = 0;
        SharedClientUI_deduce_1407a2ce0(&s_sh_17, (void*)&Script_ScreenFlash);
        s_sh_17.m_pAdapter = (void*)&ScriptAdapter_1407b1a40;
        ScriptVM_RegisterFunction(vm, &s_sh_17, false);
    }
    {
        static ScriptFuncBinding s_sh_18;
        s_sh_18.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_18.m_ParamVec);
        s_sh_18.m_pParamTypes = nullptr;
        s_sh_18.m_pszScriptName = "ScreenFlashClear";
        s_sh_18.m_nParamCount = 0;
        s_sh_18.m_nReturnType = 0;
        s_sh_18.m_pszFunction = "Script_ScreenFlashClear";
        s_sh_18.m_bIsStatic = 0;
        s_sh_18.m_pAdapter = (void*)&ScriptAdapter_1407b19f0;
        s_sh_18.m_pszReturnType = "void";
        s_sh_18.m_pszArgTypes = "";
        s_sh_18.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_18, false);
    }
    {
        static ScriptFuncBinding s_sh_19;
        s_sh_19.m_pszDescription = "Sets the blur of the world on the client";
        ScriptParamVec_Clear(&s_sh_19.m_ParamVec);
        s_sh_19.m_pParamTypes = nullptr;
        s_sh_19.m_pszScriptName = "SetScreenBlur";
        s_sh_19.m_nParamCount = 0;
        s_sh_19.m_pszFunction = "Script_SetScreenBlur";
        s_sh_19.m_bIsStatic = 0;
        s_sh_19.m_pszReturnType = nullptr;
        s_sh_19.m_pszArgTypes = nullptr;
        s_sh_19.m_nFlags = 0;
        SharedClientUI_deduce_1407a2e00(&s_sh_19, (void*)&SharedClientUI_fn_140771c60);
        s_sh_19.m_pAdapter = (void*)&ScriptAdapter_1407b1960;
        ScriptVM_RegisterFunction(vm, &s_sh_19, false);
    }
    {
        static ScriptFuncBinding s_sh_20;
        s_sh_20.m_pszDescription = "Sets the binding for the given +ability command.";
        ScriptParamVec_Clear(&s_sh_20.m_ParamVec);
        s_sh_20.m_pParamTypes = nullptr;
        s_sh_20.m_pszScriptName = "SetAbilityBinding";
        s_sh_20.m_nParamCount = 0;
        s_sh_20.m_pszFunction = "ScriptClient_SetAbilityBinding";
        s_sh_20.m_bIsStatic = 0;
        s_sh_20.m_pszReturnType = nullptr;
        s_sh_20.m_pszArgTypes = nullptr;
        s_sh_20.m_nFlags = 0;
        SharedClientUI_deduce_1407a2ed0(&s_sh_20, (void*)&SharedClientUI_fn_140774880);
        s_sh_20.m_pAdapter = (void*)&ScriptAdapter_1407b18a0;
        ScriptVM_RegisterFunction(vm, &s_sh_20, false);
    }
    {
        static ScriptFuncBinding s_sh_21;
        s_sh_21.m_pszDescription = "";
        s_sh_21.m_pszArgTypes = "string format, ...";
        s_sh_21.m_pszReturnType = "string";
        s_sh_21.m_pszScriptName = "Localize";
        s_sh_21.m_b28 = 0;
        s_sh_21.m_pszFunction = "Script_Localize";
        s_sh_21.m_nFlags = 0;
        s_sh_21.m_pAdapter = (void*)&ScriptAdapter_1407a2ff0;
        ScriptVM_RegisterFunction(vm, &s_sh_21, true);
    }
    {
        static ScriptFuncBinding s_sh_22;
        s_sh_22.m_pszReturnType = "string";
        s_sh_22.m_pszDescription = "Condenses text by adding an ellipsis if it goes beyond a certain point.";
        s_sh_22.m_b28 = 0;
        s_sh_22.m_pszArgTypes = "string text, int maxWordLen, int maxTextLen";
        s_sh_22.m_nFlags = 0;
        s_sh_22.m_pszScriptName = "CondenseText";
        s_sh_22.m_pszFunction = "Script_Rui_CondenseText";
        s_sh_22.m_pAdapter = (void*)&ScriptAdapter_1407a3030;
        ScriptVM_RegisterFunction(vm, &s_sh_22, true);
    }
    {
        static ScriptFuncBinding s_sh_23;
        s_sh_23.m_pszDescription = "Gets the last render origin for the given splitscreen player";
        ScriptParamVec_Clear(&s_sh_23.m_ParamVec);
        s_sh_23.m_pParamTypes = nullptr;
        s_sh_23.m_pszScriptName = "GetLastRenderOrigin";
        s_sh_23.m_nParamCount = 0;
        s_sh_23.m_pszFunction = "ScriptGetLastRenderOrigin";
        s_sh_23.m_bIsStatic = 0;
        s_sh_23.m_pszReturnType = nullptr;
        s_sh_23.m_pszArgTypes = nullptr;
        s_sh_23.m_nFlags = 0;
        SharedClientUI_deduce_140698ce0(&s_sh_23, (void*)&SharedClientUI_fn_140771f70);
        s_sh_23.m_pAdapter = (void*)&ScriptAdapter_1407b1760;
        ScriptVM_RegisterFunction(vm, &s_sh_23, false);
    }
    {
        static ScriptFuncBinding s_sh_24;
        s_sh_24.m_pszDescription = "Gets the last render angle for the given splitscreen player";
        ScriptParamVec_Clear(&s_sh_24.m_ParamVec);
        s_sh_24.m_pParamTypes = nullptr;
        s_sh_24.m_pszScriptName = "GetLastRenderAngle";
        s_sh_24.m_nParamCount = 0;
        s_sh_24.m_pszFunction = "ScriptGetLastRenderAngle";
        s_sh_24.m_bIsStatic = 0;
        s_sh_24.m_pszReturnType = nullptr;
        s_sh_24.m_pszArgTypes = nullptr;
        s_sh_24.m_nFlags = 0;
        SharedClientUI_deduce_140698ce0(&s_sh_24, (void*)&SharedClientUI_fn_140771fe0);
        s_sh_24.m_pAdapter = (void*)&ScriptAdapter_1407b1620;
        ScriptVM_RegisterFunction(vm, &s_sh_24, false);
    }
    {
        static ScriptFuncBinding s_sh_25;
        s_sh_25.m_pszDescription = "Set cockpit downsample enabled state.  Cockpit downsample is required for cockpit lighting to work.";
        ScriptParamVec_Clear(&s_sh_25.m_ParamVec);
        s_sh_25.m_pParamTypes = nullptr;
        s_sh_25.m_pszScriptName = "SetCockpitLightingEnabled";
        s_sh_25.m_nParamCount = 0;
        s_sh_25.m_pszFunction = "ScriptSetCockpitLightingEnabled";
        s_sh_25.m_bIsStatic = 0;
        s_sh_25.m_pszReturnType = nullptr;
        s_sh_25.m_pszArgTypes = nullptr;
        s_sh_25.m_nFlags = 0;
        SharedClientUI_deduce_140698300(&s_sh_25, (void*)&SharedClientUI_fn_140772070);
        s_sh_25.m_pAdapter = (void*)&ScriptAdapter_1407b1590;
        ScriptVM_RegisterFunction(vm, &s_sh_25, false);
    }
    {
        static ScriptFuncBinding s_sh_26;
        s_sh_26.m_pszDescription = "Allows increasing or decreasing the clamp on how dark exposure can go. Default is 1.";
        ScriptParamVec_Clear(&s_sh_26.m_ParamVec);
        s_sh_26.m_pParamTypes = nullptr;
        s_sh_26.m_pszScriptName = "AutoExposureSetMinExposureMultiplier";
        s_sh_26.m_nParamCount = 0;
        s_sh_26.m_pszFunction = "ScriptAutoExposureSetMinExposureMultiplier";
        s_sh_26.m_bIsStatic = 0;
        s_sh_26.m_pszReturnType = nullptr;
        s_sh_26.m_pszArgTypes = nullptr;
        s_sh_26.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_26, (void*)&ScriptAutoExposureSetMinExposureMultiplier);
        s_sh_26.m_pAdapter = (void*)&ScriptAdapter_1407b1530;
        ScriptVM_RegisterFunction(vm, &s_sh_26, false);
    }
    {
        static ScriptFuncBinding s_sh_27;
        s_sh_27.m_pszDescription = "Allows increasing or decreasing the clamp on how bright exposure can go. Default is 1.";
        ScriptParamVec_Clear(&s_sh_27.m_ParamVec);
        s_sh_27.m_pParamTypes = nullptr;
        s_sh_27.m_pszScriptName = "AutoExposureSetMaxExposureMultiplier";
        s_sh_27.m_nParamCount = 0;
        s_sh_27.m_pszFunction = "ScriptAutoExposureSetMaxExposureMultiplier";
        s_sh_27.m_bIsStatic = 0;
        s_sh_27.m_pszReturnType = nullptr;
        s_sh_27.m_pszArgTypes = nullptr;
        s_sh_27.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_27, (void*)&ScriptAutoExposureSetMaxExposureMultiplier);
        s_sh_27.m_pAdapter = (void*)&ScriptAdapter_1407b14d0;
        ScriptVM_RegisterFunction(vm, &s_sh_27, false);
    }
    {
        static ScriptFuncBinding s_sh_28;
        s_sh_28.m_pszDescription = "Allows us to control how bright or dark a scene should be. The units are in EV, like on a real camera. 0 is default and means no adjustment. -1 means half as bright, 1 means twice as bright, 2 means 4 times as bright, etc., in powers of 2, ie: 2^x.";
        ScriptParamVec_Clear(&s_sh_28.m_ParamVec);
        s_sh_28.m_pParamTypes = nullptr;
        s_sh_28.m_pszScriptName = "AutoExposureSetExposureCompensation";
        s_sh_28.m_nParamCount = 0;
        s_sh_28.m_pszFunction = "ScriptAutoExposureSetExposureCompensation";
        s_sh_28.m_bIsStatic = 0;
        s_sh_28.m_pszReturnType = nullptr;
        s_sh_28.m_pszArgTypes = nullptr;
        s_sh_28.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_28, (void*)&ScriptAutoExposureSetExposureCompensation);
        s_sh_28.m_pAdapter = (void*)&ScriptAdapter_1407b1470;
        ScriptVM_RegisterFunction(vm, &s_sh_28, false);
    }
    {
        static ScriptFuncBinding s_sh_29;
        s_sh_29.m_pszDescription = "Allows us to apply temporary special effects over the autoexposure, like blowing things out white or fading to black, without affecting the tuned lighting (set above). Note: forcing an exposure bias immediately requires a call to AutoExposureSnap, otherwise the exposure will adjust slowly to the indicated value. The units are in EV, like on a real camera. 0EV is default and means no adjustment. -1EV means half as bright, 1EV means twice as bright, 2EV means 4 times as bright, etc., in powers of 2, ie: 2^x.";
        ScriptParamVec_Clear(&s_sh_29.m_ParamVec);
        s_sh_29.m_pParamTypes = nullptr;
        s_sh_29.m_pszScriptName = "AutoExposureSetExposureCompensationBias";
        s_sh_29.m_nParamCount = 0;
        s_sh_29.m_pszFunction = "ScriptAutoExposureSetExposureCompensationBias";
        s_sh_29.m_bIsStatic = 0;
        s_sh_29.m_pszReturnType = nullptr;
        s_sh_29.m_pszArgTypes = nullptr;
        s_sh_29.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_29, (void*)&ScriptAutoExposureSetExposureCompensationBias);
        s_sh_29.m_pAdapter = (void*)&ScriptAdapter_1407b1410;
        ScriptVM_RegisterFunction(vm, &s_sh_29, false);
    }
    {
        static ScriptFuncBinding s_sh_30;
        s_sh_30.m_pszDescription = "Snaps the current exposure to the indicated exposure without delay/fade. Can be used for camera cuts, or forcing overrides.";
        ScriptParamVec_Clear(&s_sh_30.m_ParamVec);
        s_sh_30.m_pParamTypes = nullptr;
        s_sh_30.m_pszScriptName = "AutoExposureSnap";
        s_sh_30.m_nParamCount = 0;
        s_sh_30.m_nReturnType = 0;
        s_sh_30.m_pszFunction = "ScriptAutoExposureSnap";
        s_sh_30.m_bIsStatic = 0;
        s_sh_30.m_pAdapter = (void*)&ScriptAdapter_1407b13d0;
        s_sh_30.m_pszReturnType = nullptr;
        s_sh_30.m_pszArgTypes = nullptr;
        s_sh_30.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_30, false);
    }
    {
        static ScriptFuncBinding s_sh_31;
        s_sh_31.m_pszDescription = "Sets whether in-focus pixels should be preferred, to reduce DOF aliasing around antialiased edges.";
        ScriptParamVec_Clear(&s_sh_31.m_ParamVec);
        s_sh_31.m_pParamTypes = nullptr;
        s_sh_31.m_pszScriptName = "DoFSetDilateInfocus";
        s_sh_31.m_nParamCount = 0;
        s_sh_31.m_pszFunction = "ScriptDoFSetDilateInfocus";
        s_sh_31.m_bIsStatic = 0;
        s_sh_31.m_pszReturnType = nullptr;
        s_sh_31.m_pszArgTypes = nullptr;
        s_sh_31.m_nFlags = 0;
        SharedClientUI_deduce_140698ea0(&s_sh_31, (void*)&ScriptDoFSetDilateInfocus);
        s_sh_31.m_pAdapter = (void*)&ScriptAdapter_1407b1390;
        ScriptVM_RegisterFunction(vm, &s_sh_31, false);
    }
    {
        static ScriptFuncBinding s_sh_32;
        s_sh_32.m_pszDescription = "Get the latest fps that the client is running at.";
        ScriptParamVec_Clear(&s_sh_32.m_ParamVec);
        s_sh_32.m_pParamTypes = nullptr;
        s_sh_32.m_pszScriptName = "GetClientFPS";
        s_sh_32.m_nParamCount = 0;
        s_sh_32.m_pszFunction = "ScriptGetClientFPS";
        s_sh_32.m_bIsStatic = 0;
        s_sh_32.m_pAdapter = (void*)&ScriptAdapter_1407b12b0;
        s_sh_32.m_pszReturnType = nullptr;
        s_sh_32.m_pszArgTypes = nullptr;
        s_sh_32.m_nFlags = 0;
        s_sh_32.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &s_sh_32, false);
    }
    {
        static ScriptFuncBinding s_sh_33;
        s_sh_33.m_pszDescription = "Get the current sound volume as a float 0 to 1.";
        ScriptParamVec_Clear(&s_sh_33.m_ParamVec);
        s_sh_33.m_pParamTypes = nullptr;
        s_sh_33.m_pszScriptName = "GetSoundVolume";
        s_sh_33.m_nParamCount = 0;
        s_sh_33.m_pszFunction = "Script_GetSoundVolume";
        s_sh_33.m_bIsStatic = 0;
        s_sh_33.m_pAdapter = (void*)&ScriptAdapter_1407b11a0;
        s_sh_33.m_pszReturnType = nullptr;
        s_sh_33.m_pszArgTypes = nullptr;
        s_sh_33.m_nFlags = 0;
        s_sh_33.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &s_sh_33, false);
    }
    {
        static ScriptFuncBinding s_sh_34;
        s_sh_34.m_pszDescription = "Set the current sound volume as a float 0 to 1.";
        ScriptParamVec_Clear(&s_sh_34.m_ParamVec);
        s_sh_34.m_pParamTypes = nullptr;
        s_sh_34.m_pszScriptName = "SetSoundVolume";
        s_sh_34.m_nParamCount = 0;
        s_sh_34.m_pszFunction = "Script_SetSoundVolume";
        s_sh_34.m_bIsStatic = 0;
        s_sh_34.m_pszReturnType = nullptr;
        s_sh_34.m_pszArgTypes = nullptr;
        s_sh_34.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_34, (void*)&SharedClientUI_fn_1407724f0);
        s_sh_34.m_pAdapter = (void*)&ScriptAdapter_1407b10b0;
        ScriptVM_RegisterFunction(vm, &s_sh_34, false);
    }
    {
        static ScriptFuncBinding s_sh_35;
        s_sh_35.m_pszDescription = "Get the current joy invert as a float.";
        ScriptParamVec_Clear(&s_sh_35.m_ParamVec);
        s_sh_35.m_pParamTypes = nullptr;
        s_sh_35.m_pszScriptName = "GetJoyInvert";
        s_sh_35.m_nParamCount = 0;
        s_sh_35.m_pszFunction = "Script_GetJoyInvert";
        s_sh_35.m_bIsStatic = 0;
        s_sh_35.m_pAdapter = (void*)&ScriptAdapter_1407b0fe0;
        s_sh_35.m_pszReturnType = nullptr;
        s_sh_35.m_pszArgTypes = nullptr;
        s_sh_35.m_nFlags = 0;
        s_sh_35.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_35, false);
    }
    {
        static ScriptFuncBinding s_sh_36;
        s_sh_36.m_pszDescription = "Set the current joy invert as a float.";
        ScriptParamVec_Clear(&s_sh_36.m_ParamVec);
        s_sh_36.m_pParamTypes = nullptr;
        s_sh_36.m_pszScriptName = "SetJoyInvert";
        s_sh_36.m_nParamCount = 0;
        s_sh_36.m_pszFunction = "Script_SetJoyInvert";
        s_sh_36.m_bIsStatic = 0;
        s_sh_36.m_pszReturnType = nullptr;
        s_sh_36.m_pszArgTypes = nullptr;
        s_sh_36.m_nFlags = 0;
        SharedClientUI_deduce_140698ea0(&s_sh_36, (void*)&SharedClientUI_fn_140772580);
        s_sh_36.m_pAdapter = (void*)&ScriptAdapter_1407b0f00;
        ScriptVM_RegisterFunction(vm, &s_sh_36, false);
    }
    {
        static ScriptFuncBinding s_sh_37;
        s_sh_37.m_pszDescription = "Sets the crosshair's current state. See CROSSHAIR_STATE_*** constants";
        ScriptParamVec_Clear(&s_sh_37.m_ParamVec);
        s_sh_37.m_pParamTypes = nullptr;
        s_sh_37.m_pszScriptName = "Crosshair_SetState";
        s_sh_37.m_nParamCount = 0;
        s_sh_37.m_pszFunction = "Script_Crosshair_SetState";
        s_sh_37.m_bIsStatic = 0;
        s_sh_37.m_pszReturnType = nullptr;
        s_sh_37.m_pszArgTypes = nullptr;
        s_sh_37.m_nFlags = 0;
        SharedClientUI_deduce_140698290(&s_sh_37, (void*)&SharedClientUI_fn_140772610);
        s_sh_37.m_pAdapter = (void*)&ScriptAdapter_1407b0e90;
        ScriptVM_RegisterFunction(vm, &s_sh_37, false);
    }
    {
        static ScriptFuncBinding s_sh_38;
        s_sh_38.m_pszDescription = "Gets the crosshair's current state. See CROSSHAIR_STATE_*** constants";
        ScriptParamVec_Clear(&s_sh_38.m_ParamVec);
        s_sh_38.m_pParamTypes = nullptr;
        s_sh_38.m_pszScriptName = "Crosshair_GetState";
        s_sh_38.m_nParamCount = 0;
        s_sh_38.m_pszFunction = "Script_Crosshair_GetState";
        s_sh_38.m_bIsStatic = 0;
        s_sh_38.m_pAdapter = (void*)&ScriptAdapter_1407b0e00;
        s_sh_38.m_pszReturnType = nullptr;
        s_sh_38.m_pszArgTypes = nullptr;
        s_sh_38.m_nFlags = 0;
        s_sh_38.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &s_sh_38, false);
    }
    {
        static ScriptFuncBinding s_sh_39;
        s_sh_39.m_pszDescription = "Returns true if the client is rendering in freecam.";
        ScriptParamVec_Clear(&s_sh_39.m_ParamVec);
        s_sh_39.m_pParamTypes = nullptr;
        s_sh_39.m_pszScriptName = "IsFreeCam";
        s_sh_39.m_nParamCount = 0;
        s_sh_39.m_pszFunction = "Script_IsFreeCam";
        s_sh_39.m_bIsStatic = 0;
        s_sh_39.m_pAdapter = (void*)&ScriptAdapter_1407b0da0;
        s_sh_39.m_pszReturnType = nullptr;
        s_sh_39.m_pszArgTypes = nullptr;
        s_sh_39.m_nFlags = 0;
        s_sh_39.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_39, false);
    }
    {
        static ScriptFuncBinding s_sh_40;
        s_sh_40.m_pszDescription = "Returns true if client is connected to a server.";
        ScriptParamVec_Clear(&s_sh_40.m_ParamVec);
        s_sh_40.m_pParamTypes = nullptr;
        s_sh_40.m_pszScriptName = "IsConnected";
        s_sh_40.m_nParamCount = 0;
        s_sh_40.m_pszFunction = "ClientScript_IsConnected";
        s_sh_40.m_bIsStatic = 0;
        s_sh_40.m_pAdapter = (void*)&ScriptAdapter_1407ad7c0;
        s_sh_40.m_pszReturnType = nullptr;
        s_sh_40.m_pszArgTypes = nullptr;
        s_sh_40.m_nFlags = 0;
        s_sh_40.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_40, false);
    }
    {
        static ScriptFuncBinding s_sh_41;
        s_sh_41.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_41.m_ParamVec);
        s_sh_41.m_pParamTypes = nullptr;
        s_sh_41.m_pszScriptName = "SetMapSetting_BloomScale";
        s_sh_41.m_nParamCount = 0;
        s_sh_41.m_pszFunction = "Script_SetMapSetting_BloomScale";
        s_sh_41.m_bIsStatic = 0;
        s_sh_41.m_pszReturnType = nullptr;
        s_sh_41.m_pszArgTypes = nullptr;
        s_sh_41.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_41, (void*)&Script_SetMapSetting_BloomScale);
        s_sh_41.m_pAdapter = (void*)&ScriptAdapter_1407b0d40;
        ScriptVM_RegisterFunction(vm, &s_sh_41, false);
    }
    {
        static ScriptFuncBinding s_sh_42;
        s_sh_42.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_42.m_ParamVec);
        s_sh_42.m_pParamTypes = nullptr;
        s_sh_42.m_pszScriptName = "SetMapSetting_FogEnabled";
        s_sh_42.m_nParamCount = 0;
        s_sh_42.m_pszFunction = "Script_SetMapSetting_FogEnabled";
        s_sh_42.m_bIsStatic = 0;
        s_sh_42.m_pszReturnType = nullptr;
        s_sh_42.m_pszArgTypes = nullptr;
        s_sh_42.m_nFlags = 0;
        SharedClientUI_deduce_140698ea0(&s_sh_42, (void*)&Script_SetMapSetting_FogEnabled);
        s_sh_42.m_pAdapter = (void*)&ScriptAdapter_1407b0cf0;
        ScriptVM_RegisterFunction(vm, &s_sh_42, false);
    }
    {
        static ScriptFuncBinding s_sh_43;
        s_sh_43.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_43.m_ParamVec);
        s_sh_43.m_pParamTypes = nullptr;
        s_sh_43.m_pszScriptName = "SetMapSetting_CsmTexelScale";
        s_sh_43.m_nParamCount = 0;
        s_sh_43.m_pszFunction = "Script_SetMapSetting_CsmTexelScale";
        s_sh_43.m_bIsStatic = 0;
        s_sh_43.m_pszReturnType = nullptr;
        s_sh_43.m_pszArgTypes = nullptr;
        s_sh_43.m_nFlags = 0;
        SharedClientUI_deduce_1406995a0(&s_sh_43, (void*)&Script_SetMapSetting_CsmTexelScale);
        s_sh_43.m_pAdapter = (void*)&ScriptAdapter_1407b0c70;
        ScriptVM_RegisterFunction(vm, &s_sh_43, false);
    }
    {
        static ScriptFuncBinding s_sh_44;
        s_sh_44.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_44.m_ParamVec);
        s_sh_44.m_pParamTypes = nullptr;
        s_sh_44.m_pszScriptName = "SetMapSetting_CsmStartDistance";
        s_sh_44.m_nParamCount = 0;
        s_sh_44.m_pszFunction = "Script_SetMapSetting_CsmStartDistance";
        s_sh_44.m_bIsStatic = 0;
        s_sh_44.m_pszReturnType = nullptr;
        s_sh_44.m_pszArgTypes = nullptr;
        s_sh_44.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_44, (void*)&Script_SetMapSetting_CsmStartDistance);
        s_sh_44.m_pAdapter = (void*)&ScriptAdapter_1407b0c10;
        ScriptVM_RegisterFunction(vm, &s_sh_44, false);
    }
    {
        static ScriptFuncBinding s_sh_45;
        s_sh_45.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_45.m_ParamVec);
        s_sh_45.m_pParamTypes = nullptr;
        s_sh_45.m_pszScriptName = "AreSpectatorControlsActiveForLocalClientPlayer";
        s_sh_45.m_nParamCount = 0;
        s_sh_45.m_pszFunction = "Script_AreSpectatorControlsActiveForLocalClientPlayer";
        s_sh_45.m_bIsStatic = 0;
        s_sh_45.m_pAdapter = (void*)&ScriptAdapter_1407b0bc0;
        s_sh_45.m_pszReturnType = nullptr;
        s_sh_45.m_pszArgTypes = nullptr;
        s_sh_45.m_nFlags = 0;
        s_sh_45.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_45, false);
    }
    {
        static ScriptFuncBinding s_sh_46;
        s_sh_46.m_pszDescription = "Has any text chat window been closed recently. Hack for stopping input duplication";
        ScriptParamVec_Clear(&s_sh_46.m_ParamVec);
        s_sh_46.m_pParamTypes = nullptr;
        s_sh_46.m_pszScriptName = "HudChat_HasAnyMessageModeStoppedRecently";
        s_sh_46.m_pszFunction = "HudChat_HasAnyMessageModeStoppedRecently";
        s_sh_46.m_nParamCount = 0;
        s_sh_46.m_pAdapter = (void*)&ScriptAdapter_1407b0b40;
        s_sh_46.m_bIsStatic = 0;
        s_sh_46.m_pszReturnType = nullptr;
        s_sh_46.m_pszArgTypes = nullptr;
        s_sh_46.m_nFlags = 0;
        s_sh_46.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_46, false);
    }
    {
        static ScriptFuncBinding s_sh_47;
        s_sh_47.m_pszDescription = "Returns true if the local client is watching a kill replay.";
        ScriptParamVec_Clear(&s_sh_47.m_ParamVec);
        s_sh_47.m_pParamTypes = nullptr;
        s_sh_47.m_pszScriptName = "IsWatchingKillReplay";
        s_sh_47.m_pszFunction = "IsWatchingKillReplay";
        s_sh_47.m_nParamCount = 0;
        s_sh_47.m_pAdapter = (void*)&ScriptAdapter_1407b0ac0;
        s_sh_47.m_bIsStatic = 0;
        s_sh_47.m_pszReturnType = nullptr;
        s_sh_47.m_pszArgTypes = nullptr;
        s_sh_47.m_nFlags = 0;
        s_sh_47.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_47, false);
    }
    {
        static ScriptFuncBinding s_sh_48;
        s_sh_48.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_48.m_ParamVec);
        s_sh_48.m_pParamTypes = nullptr;
        s_sh_48.m_pszScriptName = "IsWatchingThirdPersonKillReplay";
        s_sh_48.m_nParamCount = 0;
        s_sh_48.m_pszFunction = "Script_IsWatchingThirdPersonKillReplay";
        s_sh_48.m_bIsStatic = 0;
        s_sh_48.m_pAdapter = (void*)&ScriptAdapter_1407b0a70;
        s_sh_48.m_pszReturnType = "bool";
        s_sh_48.m_pszArgTypes = "";
        s_sh_48.m_nFlags = 0;
        s_sh_48.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_48, false);
    }
    {
        static ScriptFuncBinding s_sh_49;
        s_sh_49.m_pszDescription = "Returns true if the local client is watching a spectator replay.";
        ScriptParamVec_Clear(&s_sh_49.m_ParamVec);
        s_sh_49.m_pParamTypes = nullptr;
        s_sh_49.m_pszScriptName = "IsWatchingSpecReplay";
        s_sh_49.m_pszFunction = "IsWatchingSpecReplay";
        s_sh_49.m_nParamCount = 0;
        s_sh_49.m_pAdapter = (void*)&ScriptAdapter_1407b09f0;
        s_sh_49.m_bIsStatic = 0;
        s_sh_49.m_pszReturnType = nullptr;
        s_sh_49.m_pszArgTypes = nullptr;
        s_sh_49.m_nFlags = 0;
        s_sh_49.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_49, false);
    }
    {
        static ScriptFuncBinding s_sh_50;
        s_sh_50.m_pszDescription = "Returns value set on the server by SetIsReplayRoundWinning()";
        ScriptParamVec_Clear(&s_sh_50.m_ParamVec);
        s_sh_50.m_pParamTypes = nullptr;
        s_sh_50.m_pszScriptName = "IsReplayRoundWinning";
        s_sh_50.m_pszFunction = "IsReplayRoundWinning";
        s_sh_50.m_nParamCount = 0;
        s_sh_50.m_pAdapter = (void*)&ScriptAdapter_1407b0990;
        s_sh_50.m_bIsStatic = 0;
        s_sh_50.m_pszReturnType = nullptr;
        s_sh_50.m_pszArgTypes = nullptr;
        s_sh_50.m_nFlags = 0;
        s_sh_50.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_50, false);
    }
    {
        static ScriptFuncBinding s_sh_51;
        s_sh_51.m_pszDescription = "Get the time adjusted for times in a replay to be correct while played back.  For times sent to the client using remote calls.  You shouldn't normally need to use this.";
        ScriptParamVec_Clear(&s_sh_51.m_ParamVec);
        s_sh_51.m_pParamTypes = nullptr;
        s_sh_51.m_pszScriptName = "TimeAdjustmentForRemoteReplayCall";
        s_sh_51.m_pszFunction = "TimeAdjustmentForRemoteReplayCall";
        s_sh_51.m_nParamCount = 0;
        s_sh_51.m_pAdapter = (void*)&ScriptAdapter_1407b08f0;
        s_sh_51.m_bIsStatic = 0;
        s_sh_51.m_pszReturnType = nullptr;
        s_sh_51.m_pszArgTypes = nullptr;
        s_sh_51.m_nFlags = 0;
        s_sh_51.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &s_sh_51, false);
    }
    {
        static ScriptFuncBinding s_sh_52;
        s_sh_52.m_pszDescription = "Toggles mute voice on a player.";
        ScriptParamVec_Clear(&s_sh_52.m_ParamVec);
        s_sh_52.m_pParamTypes = nullptr;
        s_sh_52.m_pszScriptName = "TogglePlayerVoiceMute";
        s_sh_52.m_pszFunction = "TogglePlayerVoiceMute";
        s_sh_52.m_nParamCount = 0;
        s_sh_52.m_bIsStatic = 0;
        s_sh_52.m_pszReturnType = nullptr;
        s_sh_52.m_pszArgTypes = nullptr;
        s_sh_52.m_nFlags = 0;
        SharedClientUI_deduce_140699c20(&s_sh_52, (void*)&SharedClientUI_fn_1407727c0);
        s_sh_52.m_pAdapter = (void*)&ScriptAdapter_1407b0880;
        ScriptVM_RegisterFunction(vm, &s_sh_52, false);
    }
    {
        static ScriptFuncBinding s_sh_53;
        s_sh_53.m_pszDescription = "Toggles mute voice on a player by uid.";
        ScriptParamVec_Clear(&s_sh_53.m_ParamVec);
        s_sh_53.m_pParamTypes = nullptr;
        s_sh_53.m_pszScriptName = "TogglePlayerVoiceMutedForUID";
        s_sh_53.m_pszFunction = "TogglePlayerVoiceMutedForUID";
        s_sh_53.m_nParamCount = 0;
        s_sh_53.m_bIsStatic = 0;
        s_sh_53.m_pszReturnType = nullptr;
        s_sh_53.m_pszArgTypes = nullptr;
        s_sh_53.m_nFlags = 0;
        SharedClientUI_deduce_140698e30(&s_sh_53, (void*)&SharedClientUI_fn_140772840);
        s_sh_53.m_pAdapter = (void*)&ScriptAdapter_1407aaf30;
        ScriptVM_RegisterFunction(vm, &s_sh_53, false);
    }
    {
        static ScriptFuncBinding s_sh_54;
        s_sh_54.m_pszDescription = "Is this UID in voice mute list?";
        ScriptParamVec_Clear(&s_sh_54.m_ParamVec);
        s_sh_54.m_pParamTypes = nullptr;
        s_sh_54.m_pszScriptName = "IsPlayerVoiceMutedForUID";
        s_sh_54.m_pszFunction = "IsPlayerVoiceMutedForUID";
        s_sh_54.m_nParamCount = 0;
        s_sh_54.m_bIsStatic = 0;
        s_sh_54.m_pszReturnType = nullptr;
        s_sh_54.m_pszArgTypes = nullptr;
        s_sh_54.m_nFlags = 0;
        SharedClientUI_deduce_140317360(&s_sh_54, (void*)&SharedClientUI_fn_140772880);
        s_sh_54.m_pAdapter = (void*)&ScriptAdapter_1407aaeb0;
        ScriptVM_RegisterFunction(vm, &s_sh_54, false);
    }
    {
        static ScriptFuncBinding s_sh_55;
        s_sh_55.m_pszDescription = "Toggles text mute on a player.";
        ScriptParamVec_Clear(&s_sh_55.m_ParamVec);
        s_sh_55.m_pParamTypes = nullptr;
        s_sh_55.m_pszScriptName = "TogglePlayerTextMute";
        s_sh_55.m_pszFunction = "TogglePlayerTextMute";
        s_sh_55.m_nParamCount = 0;
        s_sh_55.m_bIsStatic = 0;
        s_sh_55.m_pszReturnType = nullptr;
        s_sh_55.m_pszArgTypes = nullptr;
        s_sh_55.m_nFlags = 0;
        SharedClientUI_deduce_140699c20(&s_sh_55, (void*)&SharedClientUI_fn_1407728c0);
        s_sh_55.m_pAdapter = (void*)&ScriptAdapter_1407b0810;
        ScriptVM_RegisterFunction(vm, &s_sh_55, false);
    }
    {
        static ScriptFuncBinding s_sh_56;
        s_sh_56.m_pszDescription = "Toggles text mute on a player by uid.";
        ScriptParamVec_Clear(&s_sh_56.m_ParamVec);
        s_sh_56.m_pParamTypes = nullptr;
        s_sh_56.m_pszScriptName = "TogglePlayerTextMutedForUID";
        s_sh_56.m_pszFunction = "TogglePlayerTextMutedForUID";
        s_sh_56.m_nParamCount = 0;
        s_sh_56.m_bIsStatic = 0;
        s_sh_56.m_pszReturnType = nullptr;
        s_sh_56.m_pszArgTypes = nullptr;
        s_sh_56.m_nFlags = 0;
        SharedClientUI_deduce_140698e30(&s_sh_56, (void*)&SharedClientUI_fn_140772950);
        s_sh_56.m_pAdapter = (void*)&ScriptAdapter_1407aae40;
        ScriptVM_RegisterFunction(vm, &s_sh_56, false);
    }
    {
        static ScriptFuncBinding s_sh_57;
        s_sh_57.m_pszDescription = "Is this UID in text mute list?";
        ScriptParamVec_Clear(&s_sh_57.m_ParamVec);
        s_sh_57.m_pParamTypes = nullptr;
        s_sh_57.m_pszScriptName = "IsPlayerTextMutedForUID";
        s_sh_57.m_pszFunction = "IsPlayerTextMutedForUID";
        s_sh_57.m_nParamCount = 0;
        s_sh_57.m_bIsStatic = 0;
        s_sh_57.m_pszReturnType = nullptr;
        s_sh_57.m_pszArgTypes = nullptr;
        s_sh_57.m_nFlags = 0;
        SharedClientUI_deduce_140317360(&s_sh_57, (void*)&SharedClientUI_fn_140772990);
        s_sh_57.m_pAdapter = (void*)&ScriptAdapter_1407aadc0;
        ScriptVM_RegisterFunction(vm, &s_sh_57, false);
    }
    {
        static ScriptFuncBinding s_sh_58;
        s_sh_58.m_pszDescription = "Shows a player's profile.";
        ScriptParamVec_Clear(&s_sh_58.m_ParamVec);
        s_sh_58.m_pParamTypes = nullptr;
        s_sh_58.m_pszScriptName = "ShowPlayerProfile";
        s_sh_58.m_pszFunction = "ShowPlayerProfile";
        s_sh_58.m_nParamCount = 0;
        s_sh_58.m_bIsStatic = 0;
        s_sh_58.m_pszReturnType = nullptr;
        s_sh_58.m_pszArgTypes = nullptr;
        s_sh_58.m_nFlags = 0;
        SharedClientUI_deduce_1406997e0(&s_sh_58, (void*)&SharedClientUI_fn_140772770);
        s_sh_58.m_pAdapter = (void*)&ScriptAdapter_1407b0760;
        ScriptVM_RegisterFunction(vm, &s_sh_58, false);
    }
    {
        static ScriptFuncBinding s_sh_59;
        s_sh_59.m_b28 = 0;
        s_sh_59.m_pszDescription = "Get array of entities matching a script name";
        s_sh_59.m_pszReturnType = "array< entity >";
        s_sh_59.m_pszArgTypes = "string name";
        s_sh_59.m_nFlags = 0;
        s_sh_59.m_pszScriptName = "GetEntArrayByScriptName";
        s_sh_59.m_pszFunction = "ScriptClientGetEntArrayByScriptName";
        s_sh_59.m_pAdapter = (void*)&ScriptAdapter_1407a3070;
        ScriptVM_RegisterFunction(vm, &s_sh_59, true);
    }
    {
        static ScriptFuncBinding s_sh_60;
        s_sh_60.m_pszReturnType = "array< entity >";
        s_sh_60.m_pszDescription = "Get array of entities matching a script name and instance name";
        s_sh_60.m_b28 = 0;
        s_sh_60.m_pszArgTypes = "string scriptName, string instanceName";
        s_sh_60.m_nFlags = 0;
        s_sh_60.m_pszScriptName = "GetEntArrayByScriptNameInInstance";
        s_sh_60.m_pszFunction = "ScriptClientGetEntArrayByScriptNameInInstance";
        s_sh_60.m_pAdapter = (void*)&ScriptAdapter_1407a30b0;
        ScriptVM_RegisterFunction(vm, &s_sh_60, true);
    }
    {
        static ScriptFuncBinding s_sh_61;
        s_sh_61.m_pszDescription = "Get entity matching the given script name. It will script error if no entity is found or more than one entity is found.";
        ScriptParamVec_Clear(&s_sh_61.m_ParamVec);
        s_sh_61.m_pParamTypes = nullptr;
        s_sh_61.m_pszScriptName = "GetEntByScriptName";
        s_sh_61.m_nParamCount = 0;
        s_sh_61.m_pszFunction = "ScriptClientGetEntByScriptName";
        s_sh_61.m_bIsStatic = 0;
        s_sh_61.m_pszReturnType = nullptr;
        s_sh_61.m_pszArgTypes = nullptr;
        s_sh_61.m_nFlags = 0;
        SharedClientUI_deduce_14069a750(&s_sh_61, (void*)&SharedClientUI_fn_1407733c0);
        s_sh_61.m_pAdapter = (void*)&ScriptAdapter_1407b0700;
        ScriptVM_RegisterFunction(vm, &s_sh_61, false);
    }
    {
        static ScriptFuncBinding s_sh_62;
        s_sh_62.m_pszDescription = "Get entity matching the given script name and instance. It will script error if no entity is found or more than one entity is found.";
        ScriptParamVec_Clear(&s_sh_62.m_ParamVec);
        s_sh_62.m_pParamTypes = nullptr;
        s_sh_62.m_pszScriptName = "GetEntByScriptNameInstance";
        s_sh_62.m_nParamCount = 0;
        s_sh_62.m_pszFunction = "ScriptClientGetEntByScriptNameInInstance";
        s_sh_62.m_bIsStatic = 0;
        s_sh_62.m_pszReturnType = nullptr;
        s_sh_62.m_pszArgTypes = nullptr;
        s_sh_62.m_nFlags = 0;
        SharedClientUI_deduce_1407a30f0(&s_sh_62, (void*)&SharedClientUI_fn_140773700);
        s_sh_62.m_pAdapter = (void*)&ScriptAdapter_1407b06a0;
        ScriptVM_RegisterFunction(vm, &s_sh_62, false);
    }
    {
        static ScriptFuncBinding s_sh_63;
        s_sh_63.m_pszDescription = "Start model fx definition: groupName, modelName, visibleTo, startActive";
        ScriptParamVec_Clear(&s_sh_63.m_ParamVec);
        s_sh_63.m_pParamTypes = nullptr;
        s_sh_63.m_pszArgTypes = "string modelFXGroup, asset modelName, string visibleTo, bool startActive";
        s_sh_63.m_nParamCount = 0;
        s_sh_63.m_pszScriptName = "ModelFX_BeginData";
        s_sh_63.m_bIsStatic = 0;
        s_sh_63.m_pszFunction = "Script_ModelFX_BeginData";
        s_sh_63.m_pszReturnType = "void";
        s_sh_63.m_nFlags = 0;
        SharedClientUI_deduce_1407a3190(&s_sh_63, (void*)&SharedClientUI_fn_1406eae10);
        s_sh_63.m_pAdapter = (void*)&ScriptAdapter_1407b0630;
        ScriptVM_RegisterFunction(vm, &s_sh_63, false);
    }
    {
        static ScriptFuncBinding s_sh_64;
        s_sh_64.m_pszDescription = "End model fx definition";
        ScriptParamVec_Clear(&s_sh_64.m_ParamVec);
        s_sh_64.m_pParamTypes = nullptr;
        s_sh_64.m_pszScriptName = "ModelFX_EndData";
        s_sh_64.m_nParamCount = 0;
        s_sh_64.m_nReturnType = 0;
        s_sh_64.m_pszFunction = "Script_ModelFX_EndData";
        s_sh_64.m_bIsStatic = 0;
        s_sh_64.m_pAdapter = (void*)&ScriptAdapter_1407b05f0;
        s_sh_64.m_pszReturnType = nullptr;
        s_sh_64.m_pszArgTypes = nullptr;
        s_sh_64.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_64, false);
    }
    {
        static ScriptFuncBinding s_sh_65;
        s_sh_65.m_pszDescription = "Don't show fx for local player";
        ScriptParamVec_Clear(&s_sh_65.m_ParamVec);
        s_sh_65.m_pParamTypes = nullptr;
        s_sh_65.m_pszScriptName = "ModelFX_HideFromLocalPlayer";
        s_sh_65.m_nParamCount = 0;
        s_sh_65.m_nReturnType = 0;
        s_sh_65.m_pszFunction = "Script_ModelFX_HideFromLocalPlayer";
        s_sh_65.m_bIsStatic = 0;
        s_sh_65.m_pAdapter = (void*)&ScriptAdapter_1407b0590;
        s_sh_65.m_pszReturnType = nullptr;
        s_sh_65.m_pszArgTypes = nullptr;
        s_sh_65.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_65, false);
    }
    {
        static ScriptFuncBinding s_sh_66;
        s_sh_66.m_pszDescription = "Add model spawn fx: tagName, fxName";
        ScriptParamVec_Clear(&s_sh_66.m_ParamVec);
        s_sh_66.m_pParamTypes = nullptr;
        s_sh_66.m_pszArgTypes = "string, asset";
        s_sh_66.m_nParamCount = 0;
        s_sh_66.m_pszScriptName = "ModelFX_AddTagSpawnFX";
        s_sh_66.m_bIsStatic = 0;
        s_sh_66.m_pszFunction = "Script_ModelFX_AddTagSpawnFX";
        s_sh_66.m_pszReturnType = "void";
        s_sh_66.m_nFlags = 0;
        SharedClientUI_deduce_14069c2c0(&s_sh_66, (void*)&SharedClientUI_fn_1406eb470);
        s_sh_66.m_pAdapter = (void*)&ScriptAdapter_1407b0530;
        ScriptVM_RegisterFunction(vm, &s_sh_66, false);
    }
    {
        static ScriptFuncBinding s_sh_67;
        s_sh_67.m_pszDescription = "Add model health fx: healthFrac, tagName, fxName, oneShotOnly";
        ScriptParamVec_Clear(&s_sh_67.m_ParamVec);
        s_sh_67.m_pParamTypes = nullptr;
        s_sh_67.m_pszArgTypes = "float healthFrac, string tagName, asset fxName, bool oneShotOnly";
        s_sh_67.m_nParamCount = 0;
        s_sh_67.m_pszScriptName = "ModelFX_AddTagHealthFX";
        s_sh_67.m_bIsStatic = 0;
        s_sh_67.m_pszFunction = "Script_ModelFX_AddTagHealthFX";
        s_sh_67.m_pszReturnType = "void";
        s_sh_67.m_nFlags = 0;
        SharedClientUI_deduce_1407a3290(&s_sh_67, (void*)&SharedClientUI_fn_1406eb5e0);
        s_sh_67.m_pAdapter = (void*)&ScriptAdapter_1407b04b0;
        ScriptVM_RegisterFunction(vm, &s_sh_67, false);
    }
    {
        static ScriptFuncBinding s_sh_68;
        s_sh_68.m_pszDescription = "Add model health fx and sound: healthFrac, tagName, fxName, oneShotOnly, soundName, oneShotSoundName";
        ScriptParamVec_Clear(&s_sh_68.m_ParamVec);
        s_sh_68.m_pParamTypes = nullptr;
        s_sh_68.m_pszArgTypes = "float healthFrac, string tagName, asset fxName, bool oneShotOnly, string soundName, string oneShotSoundName";
        s_sh_68.m_nParamCount = 0;
        s_sh_68.m_pszScriptName = "ModelFX_AddTagHealthFXAndSound";
        s_sh_68.m_bIsStatic = 0;
        s_sh_68.m_pszFunction = "Script_ModelFX_AddTagHealthFXAndSound";
        s_sh_68.m_pszReturnType = "void";
        s_sh_68.m_nFlags = 0;
        SharedClientUI_deduce_1407a3390(&s_sh_68, (void*)&SharedClientUI_fn_1406eb7e0);
        s_sh_68.m_pAdapter = (void*)&ScriptAdapter_1407b0420;
        ScriptVM_RegisterFunction(vm, &s_sh_68, false);
    }
    {
        static ScriptFuncBinding s_sh_69;
        s_sh_69.m_pszDescription = "Add model break fx and sound: stateIndex, tagName, fxName, soundName";
        ScriptParamVec_Clear(&s_sh_69.m_ParamVec);
        s_sh_69.m_pParamTypes = nullptr;
        s_sh_69.m_pszArgTypes = "int stateIndex, string tagName, asset fxName, string soundName";
        s_sh_69.m_nParamCount = 0;
        s_sh_69.m_pszScriptName = "ModelFX_AddTagBreakFX";
        s_sh_69.m_bIsStatic = 0;
        s_sh_69.m_pszFunction = "Script_ModelFX_AddTagBreakFX";
        s_sh_69.m_pszReturnType = "void";
        s_sh_69.m_nFlags = 0;
        SharedClientUI_deduce_1407a34e0(&s_sh_69, (void*)&SharedClientUI_fn_1406eba80);
        s_sh_69.m_pAdapter = (void*)&ScriptAdapter_1407b03b0;
        ScriptVM_RegisterFunction(vm, &s_sh_69, false);
    }
    {
        static ScriptFuncBinding s_sh_70;
        s_sh_70.m_pszDescription = "Add model break gib: stateIndex, tagName, modelName, gibType, minVelocity, maxVelocity";
        ScriptParamVec_Clear(&s_sh_70.m_ParamVec);
        s_sh_70.m_pParamTypes = nullptr;
        s_sh_70.m_pszArgTypes = "int stateIndex, string tagName, asset modelName, int gibType, float minVelocity, float maxVelocity";
        s_sh_70.m_nParamCount = 0;
        s_sh_70.m_pszScriptName = "ModelFX_AddTagBreakGib";
        s_sh_70.m_bIsStatic = 0;
        s_sh_70.m_pszFunction = "Script_ModelFX_AddTagBreakGib";
        s_sh_70.m_pszReturnType = "void";
        s_sh_70.m_nFlags = 0;
        SharedClientUI_deduce_1407a35e0(&s_sh_70, (void*)&SharedClientUI_fn_1406ebda0);
        s_sh_70.m_pAdapter = (void*)&ScriptAdapter_1407b02f0;
        ScriptVM_RegisterFunction(vm, &s_sh_70, false);
    }
    {
        static ScriptFuncBinding s_sh_71;
        s_sh_71.m_pszDescription = "Add model damage fx: stateIndex, tagName, fxName, mindelay, maxdelay, soundName";
        ScriptParamVec_Clear(&s_sh_71.m_ParamVec);
        s_sh_71.m_pParamTypes = nullptr;
        s_sh_71.m_pszArgTypes = "int stateIndex, string tagName, asset fxName, float minDelay, float maxDelay, string soundName";
        s_sh_71.m_nParamCount = 0;
        s_sh_71.m_pszScriptName = "ModelFX_AddTagDamageFX";
        s_sh_71.m_bIsStatic = 0;
        s_sh_71.m_pszFunction = "Script_ModelFX_AddTagDamageFX";
        s_sh_71.m_pszReturnType = "void";
        s_sh_71.m_nFlags = 0;
        SharedClientUI_deduce_1407a3730(&s_sh_71, (void*)&SharedClientUI_fn_1406ec070);
        s_sh_71.m_pAdapter = (void*)&ScriptAdapter_1407b0240;
        ScriptVM_RegisterFunction(vm, &s_sh_71, false);
    }
    {
        static ScriptFuncBinding s_sh_72;
        s_sh_72.m_pszDescription = "Add model health damage fx: stateIndex, healthFrac, tagName, fxName, mindelay, maxdelay";
        ScriptParamVec_Clear(&s_sh_72.m_ParamVec);
        s_sh_72.m_pParamTypes = nullptr;
        s_sh_72.m_pszArgTypes = "int stateIndex, float healthFrac, string tagName, asset fxName, float minDelay, float maxDelay";
        s_sh_72.m_nParamCount = 0;
        s_sh_72.m_pszScriptName = "ModelFX_AddTagHealthDamageFX";
        s_sh_72.m_bIsStatic = 0;
        s_sh_72.m_pszFunction = "Script_ModelFX_AddTagHealthDamageFX";
        s_sh_72.m_pszReturnType = "void";
        s_sh_72.m_nFlags = 0;
        SharedClientUI_deduce_1407a3880(&s_sh_72, (void*)&SharedClientUI_fn_1406ec380);
        s_sh_72.m_pAdapter = (void*)&ScriptAdapter_1407b0170;
        ScriptVM_RegisterFunction(vm, &s_sh_72, false);
    }
    {
        static ScriptFuncBinding s_sh_73;
        s_sh_73.m_pszDescription = "Add model health damage looping fx: stateIndex, healthFrac, tagName, fxName";
        ScriptParamVec_Clear(&s_sh_73.m_ParamVec);
        s_sh_73.m_pParamTypes = nullptr;
        s_sh_73.m_pszArgTypes = "int stateIndex, float healthFrac, string tagName, asset fxName";
        s_sh_73.m_nParamCount = 0;
        s_sh_73.m_pszScriptName = "ModelFX_AddTagHealthDamageFXLoop";
        s_sh_73.m_bIsStatic = 0;
        s_sh_73.m_pszFunction = "Script_ModelFX_AddTagHealthDamageFXLoop";
        s_sh_73.m_pszReturnType = "void";
        s_sh_73.m_nFlags = 0;
        SharedClientUI_deduce_1407a39d0(&s_sh_73, (void*)&SharedClientUI_fn_1406ec590);
        s_sh_73.m_pAdapter = (void*)&ScriptAdapter_1407b00e0;
        ScriptVM_RegisterFunction(vm, &s_sh_73, false);
    }
    {
        static ScriptFuncBinding s_sh_74;
        s_sh_74.m_pszDescription = "Enable model fx group";
        ScriptParamVec_Clear(&s_sh_74.m_ParamVec);
        s_sh_74.m_pParamTypes = nullptr;
        s_sh_74.m_pszScriptName = "ModelFX_EnableGroup";
        s_sh_74.m_nParamCount = 0;
        s_sh_74.m_pszFunction = "Script_ModelFX_EnableGroup";
        s_sh_74.m_bIsStatic = 0;
        s_sh_74.m_pszReturnType = nullptr;
        s_sh_74.m_pszArgTypes = nullptr;
        s_sh_74.m_nFlags = 0;
        SharedClientUI_deduce_14070afd0(&s_sh_74, (void*)&SharedClientUI_fn_1406ee2e0);
        s_sh_74.m_pAdapter = (void*)&ScriptAdapter_1407b0070;
        ScriptVM_RegisterFunction(vm, &s_sh_74, false);
    }
    {
        static ScriptFuncBinding s_sh_75;
        s_sh_75.m_pszDescription = "Disable model fx group";
        ScriptParamVec_Clear(&s_sh_75.m_ParamVec);
        s_sh_75.m_pParamTypes = nullptr;
        s_sh_75.m_pszScriptName = "ModelFX_DisableGroup";
        s_sh_75.m_nParamCount = 0;
        s_sh_75.m_pszFunction = "Script_ModelFX_DisableGroup";
        s_sh_75.m_bIsStatic = 0;
        s_sh_75.m_pszReturnType = nullptr;
        s_sh_75.m_pszArgTypes = nullptr;
        s_sh_75.m_nFlags = 0;
        SharedClientUI_deduce_14070afd0(&s_sh_75, (void*)&SharedClientUI_fn_1406ee400);
        s_sh_75.m_pAdapter = (void*)&ScriptAdapter_1407b0000;
        ScriptVM_RegisterFunction(vm, &s_sh_75, false);
    }
    {
        static ScriptFuncBinding s_sh_76;
        s_sh_76.m_pszDescription = "Disable all model fx groups";
        ScriptParamVec_Clear(&s_sh_76.m_ParamVec);
        s_sh_76.m_pParamTypes = nullptr;
        s_sh_76.m_pszScriptName = "ModelFX_DisableAllGroups";
        s_sh_76.m_nParamCount = 0;
        s_sh_76.m_pszFunction = "Script_ModelFX_DisableAllGroups";
        s_sh_76.m_bIsStatic = 0;
        s_sh_76.m_pszReturnType = nullptr;
        s_sh_76.m_pszArgTypes = nullptr;
        s_sh_76.m_nFlags = 0;
        SharedClientUI_deduce_1406997e0(&s_sh_76, (void*)&SharedClientUI_fn_1406ee520);
        s_sh_76.m_pAdapter = (void*)&ScriptAdapter_1407aff70;
        ScriptVM_RegisterFunction(vm, &s_sh_76, false);
    }
    {
        static ScriptFuncBinding s_sh_77;
        s_sh_77.m_pszDescription = "Returns 0 for minspec, 1 for medium spec, and 2 for max spec.";
        ScriptParamVec_Clear(&s_sh_77.m_ParamVec);
        s_sh_77.m_pParamTypes = nullptr;
        s_sh_77.m_pszScriptName = "GetCPULevel";
        s_sh_77.m_nParamCount = 0;
        s_sh_77.m_pszFunction = "Script_GetCPULevel";
        s_sh_77.m_bIsStatic = 0;
        s_sh_77.m_pAdapter = (void*)&ScriptAdapter_1407afee0;
        s_sh_77.m_pszReturnType = nullptr;
        s_sh_77.m_pszArgTypes = nullptr;
        s_sh_77.m_nFlags = 0;
        s_sh_77.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &s_sh_77, false);
    }
    {
        static ScriptFuncBinding s_sh_78;
        s_sh_78.m_pszDescription = "Get the player's ping";
        ScriptParamVec_Clear(&s_sh_78.m_ParamVec);
        s_sh_78.m_pParamTypes = nullptr;
        s_sh_78.m_pszScriptName = "MyPing";
        s_sh_78.m_nParamCount = 0;
        s_sh_78.m_pszFunction = "ClientScript_MyPing";
        s_sh_78.m_bIsStatic = 0;
        s_sh_78.m_pAdapter = (void*)&ScriptAdapter_1407aa0d0;
        s_sh_78.m_pszReturnType = nullptr;
        s_sh_78.m_pszArgTypes = nullptr;
        s_sh_78.m_nFlags = 0;
        s_sh_78.m_nReturnType = 5;
        ScriptVM_RegisterFunction(vm, &s_sh_78, false);
    }
    {
        static ScriptFuncBinding s_sh_79;
        s_sh_79.m_pszDescription = "Returns if local player has an entitlement";
        ScriptParamVec_Clear(&s_sh_79.m_ParamVec);
        s_sh_79.m_pParamTypes = nullptr;
        s_sh_79.m_pszScriptName = "LocalPlayerHasEntitlement";
        s_sh_79.m_nParamCount = 0;
        s_sh_79.m_pszFunction = "Script_LocalPlayerHasEntitlement";
        s_sh_79.m_bIsStatic = 0;
        s_sh_79.m_pszReturnType = nullptr;
        s_sh_79.m_pszArgTypes = nullptr;
        s_sh_79.m_nFlags = 0;
        SharedClientUI_deduce_140698220(&s_sh_79, (void*)&SharedClientUI_fn_140772b00);
        s_sh_79.m_pAdapter = (void*)&ScriptAdapter_1407afe30;
        ScriptVM_RegisterFunction(vm, &s_sh_79, false);
    }
    {
        static ScriptFuncBinding s_sh_80;
        s_sh_80.m_pszDescription = "Returns if client is playing in softened gore locale.";
        ScriptParamVec_Clear(&s_sh_80.m_ParamVec);
        s_sh_80.m_pParamTypes = nullptr;
        s_sh_80.m_pszScriptName = "IsSoftenedLocale";
        s_sh_80.m_pszFunction = "IsSoftenedLocale";
        s_sh_80.m_nParamCount = 0;
        s_sh_80.m_pAdapter = (void*)&ScriptAdapter_1407afde0;
        s_sh_80.m_bIsStatic = 0;
        s_sh_80.m_pszReturnType = nullptr;
        s_sh_80.m_pszArgTypes = nullptr;
        s_sh_80.m_nFlags = 0;
        s_sh_80.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_80, false);
    }
    {
        static ScriptFuncBinding s_sh_81;
        s_sh_81.m_pszDescription = "sends a chat message to the game chat for your current team";
        ScriptParamVec_Clear(&s_sh_81.m_ParamVec);
        s_sh_81.m_pParamTypes = nullptr;
        s_sh_81.m_pszScriptName = "SendTeamChatMessage";
        s_sh_81.m_nParamCount = 0;
        s_sh_81.m_pszFunction = "Script_SendTeamChatMessage";
        s_sh_81.m_bIsStatic = 0;
        s_sh_81.m_pszReturnType = nullptr;
        s_sh_81.m_pszArgTypes = nullptr;
        s_sh_81.m_nFlags = 0;
        SharedClientUI_deduce_140698e30(&s_sh_81, (void*)&SharedClientUI_fn_140772c40);
        s_sh_81.m_pAdapter = (void*)&ScriptAdapter_1407afd90;
        ScriptVM_RegisterFunction(vm, &s_sh_81, false);
    }
    {
        static ScriptFuncBinding s_sh_82;
        s_sh_82.m_pszDescription = "Get's the mic level of a player";
        ScriptParamVec_Clear(&s_sh_82.m_ParamVec);
        s_sh_82.m_pParamTypes = nullptr;
        s_sh_82.m_pszScriptName = "GetPlayerMicStatus";
        s_sh_82.m_nParamCount = 0;
        s_sh_82.m_pszFunction = "Script_GetPlayerMicStatus";
        s_sh_82.m_bIsStatic = 0;
        s_sh_82.m_pszReturnType = nullptr;
        s_sh_82.m_pszArgTypes = nullptr;
        s_sh_82.m_nFlags = 0;
        SharedClientUI_deduce_1407a3ad0(&s_sh_82, (void*)&SharedClientUI_fn_140772cf0);
        s_sh_82.m_pAdapter = (void*)&ScriptAdapter_1407afcc0;
        ScriptVM_RegisterFunction(vm, &s_sh_82, false);
    }
    {
        static ScriptFuncBinding s_sh_83;
        s_sh_83.m_pszDescription = "True if 'debugClientDamageFeedback_victim' has been enabled.";
        ScriptParamVec_Clear(&s_sh_83.m_ParamVec);
        s_sh_83.m_pParamTypes = nullptr;
        s_sh_83.m_pszScriptName = "DebugVictimClientDamageFeedbackIsEnabled";
        s_sh_83.m_pszFunction = "DebugVictimClientDamageFeedbackIsEnabled";
        s_sh_83.m_nParamCount = 0;
        s_sh_83.m_pAdapter = (void*)&ScriptAdapter_1407ad660;
        s_sh_83.m_bIsStatic = 0;
        s_sh_83.m_pszReturnType = nullptr;
        s_sh_83.m_pszArgTypes = nullptr;
        s_sh_83.m_nFlags = 0;
        s_sh_83.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_83, false);
    }
    {
        static ScriptFuncBinding s_sh_84;
        s_sh_84.m_pszDescription = "Let code know that model viewer mode was enabled.";
        ScriptParamVec_Clear(&s_sh_84.m_ParamVec);
        s_sh_84.m_pParamTypes = nullptr;
        s_sh_84.m_pszScriptName = "ModelViewerModeEnabled";
        s_sh_84.m_pszFunction = "ModelViewerModeEnabled";
        s_sh_84.m_nParamCount = 0;
        s_sh_84.m_nReturnType = 0;
        s_sh_84.m_pAdapter = (void*)&ScriptAdapter_1407afc70;
        s_sh_84.m_bIsStatic = 0;
        s_sh_84.m_pszReturnType = nullptr;
        s_sh_84.m_pszArgTypes = nullptr;
        s_sh_84.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_84, false);
    }
    {
        static ScriptFuncBinding s_sh_85;
        s_sh_85.m_pszDescription = "NotifyDropSequence.";
        ScriptParamVec_Clear(&s_sh_85.m_ParamVec);
        s_sh_85.m_pParamTypes = nullptr;
        s_sh_85.m_pszScriptName = "NotifyDropSequence";
        s_sh_85.m_pszFunction = "NotifyDropSequence";
        s_sh_85.m_nParamCount = 0;
        s_sh_85.m_bIsStatic = 0;
        s_sh_85.m_pszReturnType = nullptr;
        s_sh_85.m_pszArgTypes = nullptr;
        s_sh_85.m_nFlags = 0;
        SharedClientUI_deduce_140698ea0(&s_sh_85, (void*)&SharedClientUI_fn_140772d20);
        s_sh_85.m_pAdapter = (void*)&ScriptAdapter_1407afc20;
        ScriptVM_RegisterFunction(vm, &s_sh_85, false);
    }
    {
        static ScriptFuncBinding s_sh_86;
        s_sh_86.m_pszDescription = "NotifyCharacterSelectBeginEnd.";
        ScriptParamVec_Clear(&s_sh_86.m_ParamVec);
        s_sh_86.m_pParamTypes = nullptr;
        s_sh_86.m_pszScriptName = "NotifyCharacterSelectBeginEnd";
        s_sh_86.m_pszFunction = "NotifyCharacterSelectBeginEnd";
        s_sh_86.m_nParamCount = 0;
        s_sh_86.m_bIsStatic = 0;
        s_sh_86.m_pszReturnType = nullptr;
        s_sh_86.m_pszArgTypes = nullptr;
        s_sh_86.m_nFlags = 0;
        SharedClientUI_deduce_140698ea0(&s_sh_86, (void*)&NotifyCharacterSelectBeginEnd);
        s_sh_86.m_pAdapter = (void*)&ScriptAdapter_1407afbc0;
        ScriptVM_RegisterFunction(vm, &s_sh_86, false);
    }
    {
        static ScriptFuncBinding s_sh_87;
        s_sh_87.m_pszDescription = "RequireVolumetricLighting.";
        ScriptParamVec_Clear(&s_sh_87.m_ParamVec);
        s_sh_87.m_pParamTypes = nullptr;
        s_sh_87.m_pszScriptName = "RequireVolumetricLighting";
        s_sh_87.m_pszFunction = "RequireVolumetricLighting";
        s_sh_87.m_nParamCount = 0;
        s_sh_87.m_bIsStatic = 0;
        s_sh_87.m_pszReturnType = nullptr;
        s_sh_87.m_pszArgTypes = nullptr;
        s_sh_87.m_nFlags = 0;
        SharedClientUI_deduce_140698ea0(&s_sh_87, (void*)&RequireVolumetricLighting);
        s_sh_87.m_pAdapter = (void*)&ScriptAdapter_1407afb60;
        ScriptVM_RegisterFunction(vm, &s_sh_87, false);
    }
    {
        static ScriptFuncBinding s_sh_88;
        s_sh_88.m_pszDescription = "LevelInfo_SetPlaneHeight.";
        ScriptParamVec_Clear(&s_sh_88.m_ParamVec);
        s_sh_88.m_pParamTypes = nullptr;
        s_sh_88.m_pszScriptName = "LevelInfo_SetPlaneHeight";
        s_sh_88.m_pszFunction = "LevelInfo_SetPlaneHeight";
        s_sh_88.m_nParamCount = 0;
        s_sh_88.m_bIsStatic = 0;
        s_sh_88.m_pszReturnType = nullptr;
        s_sh_88.m_pszArgTypes = nullptr;
        s_sh_88.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_88, (void*)&LevelInfo_SetPlaneHeight);
        s_sh_88.m_pAdapter = (void*)&ScriptAdapter_1407afaf0;
        ScriptVM_RegisterFunction(vm, &s_sh_88, false);
    }
    {
        static ScriptFuncBinding s_sh_89;
        s_sh_89.m_pszDescription = "LevelInfo_SetSeaHeight.";
        ScriptParamVec_Clear(&s_sh_89.m_ParamVec);
        s_sh_89.m_pParamTypes = nullptr;
        s_sh_89.m_pszScriptName = "LevelInfo_SetSeaHeight";
        s_sh_89.m_pszFunction = "LevelInfo_SetSeaHeight";
        s_sh_89.m_nParamCount = 0;
        s_sh_89.m_bIsStatic = 0;
        s_sh_89.m_pszReturnType = nullptr;
        s_sh_89.m_pszArgTypes = nullptr;
        s_sh_89.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_89, (void*)&LevelInfo_SetSeaHeight);
        s_sh_89.m_pAdapter = (void*)&ScriptAdapter_1407afa80;
        ScriptVM_RegisterFunction(vm, &s_sh_89, false);
    }
    {
        static ScriptFuncBinding s_sh_90;
        s_sh_90.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_90.m_ParamVec);
        s_sh_90.m_pParamTypes = nullptr;
        s_sh_90.m_pszScriptName = "GetAimAssistCurrentTarget";
        s_sh_90.m_nParamCount = 0;
        s_sh_90.m_pszFunction = "Script_GetAimAssistCurrentTarget";
        s_sh_90.m_bIsStatic = 0;
        s_sh_90.m_pAdapter = (void*)&ScriptAdapter_1407af9f0;
        s_sh_90.m_pszReturnType = "entity";
        s_sh_90.m_pszArgTypes = "";
        s_sh_90.m_nFlags = 0;
        s_sh_90.m_nReturnType = 13;
        ScriptVM_RegisterFunction(vm, &s_sh_90, false);
    }
    {
        static ScriptFuncBinding s_sh_91;
        s_sh_91.m_pszDescription = "Set entity player is considered to be standing on for map streaming. Provide entity, with its original position and angles.";
        ScriptParamVec_Clear(&s_sh_91.m_ParamVec);
        s_sh_91.m_pParamTypes = nullptr;
        s_sh_91.m_pszArgTypes = "entity relativeEntity, vector baseOrigin, vector baseAngles";
        s_sh_91.m_nParamCount = 0;
        s_sh_91.m_pszScriptName = "SetStreamingRelativeEntity";
        s_sh_91.m_bIsStatic = 0;
        s_sh_91.m_pszFunction = "Script_SetStreamingRelativeEntity";
        s_sh_91.m_pszReturnType = "void";
        s_sh_91.m_nFlags = 0;
        SharedClientUI_deduce_1407a3b40(&s_sh_91, (void*)&SharedClientUI_fn_140774720);
        s_sh_91.m_pAdapter = (void*)&ScriptAdapter_1407af980;
        ScriptVM_RegisterFunction(vm, &s_sh_91, false);
    }
    {
        static ScriptFuncBinding s_sh_92;
        s_sh_92.m_pszDescription = "Halt effects of SetStreamingRelativeEntity. Map will be streamed against the player's ordinary world position.";
        ScriptParamVec_Clear(&s_sh_92.m_ParamVec);
        s_sh_92.m_pParamTypes = nullptr;
        s_sh_92.m_pszScriptName = "ClearStreamingRelativeEntity";
        s_sh_92.m_nParamCount = 0;
        s_sh_92.m_nReturnType = 0;
        s_sh_92.m_pszFunction = "Script_ClearStreamingRelativeEntity";
        s_sh_92.m_bIsStatic = 0;
        s_sh_92.m_pAdapter = (void*)&ScriptAdapter_1407af930;
        s_sh_92.m_pszReturnType = "void";
        s_sh_92.m_pszArgTypes = "";
        s_sh_92.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_92, false);
    }
    {
        static ScriptFuncBinding s_sh_93;
        s_sh_93.m_b28 = 0;
        s_sh_93.m_pszDescription = "Creates a new RUI plane topology, with optional clipping: org, right, down, clip";
        s_sh_93.m_pszReturnType = "var";
        s_sh_93.m_pszArgTypes = "vector org, vector right, vector down, bool clip";
        s_sh_93.m_nFlags = 0;
        s_sh_93.m_pszScriptName = "RuiTopology_CreatePlane";
        s_sh_93.m_pszFunction = "Script_RuiTopology_CreatePlane";
        s_sh_93.m_pAdapter = (void*)&ScriptAdapter_1407a3c10;
        ScriptVM_RegisterFunction(vm, &s_sh_93, true);
    }
    {
        static ScriptFuncBinding s_sh_94;
        s_sh_94.m_pszReturnType = "var";
        s_sh_94.m_pszDescription = "Creates a new RUI sphere topology: org, right, down, radius, arcHorzDeg, arcVertDeg, arcSubdivDeg";
        s_sh_94.m_b28 = 0;
        s_sh_94.m_pszArgTypes = "vector org, vector right, vector down, float radius, float arcHorzDeg, float arcVertDeg, float arcSubdivDeg";
        s_sh_94.m_nFlags = 0;
        s_sh_94.m_pszScriptName = "RuiTopology_CreateSphere";
        s_sh_94.m_pszFunction = "Script_RuiTopology_CreateSphere";
        s_sh_94.m_pAdapter = (void*)&ScriptAdapter_1407a3cd0;
        ScriptVM_RegisterFunction(vm, &s_sh_94, true);
    }
    {
        static ScriptFuncBinding s_sh_95;
        s_sh_95.m_pszReturnType = "void";
        s_sh_95.m_pszDescription = "Destroys an existing RUI topology, and script errors if it is still in use or was already destroyed: topo";
        s_sh_95.m_b28 = 0;
        s_sh_95.m_pszArgTypes = "var topo";
        s_sh_95.m_nFlags = 0;
        s_sh_95.m_pszScriptName = "RuiTopology_Destroy";
        s_sh_95.m_pszFunction = "Script_RuiTopology_Destroy";
        s_sh_95.m_pAdapter = (void*)&ScriptAdapter_1407a3e20;
        ScriptVM_RegisterFunction(vm, &s_sh_95, true);
    }
    {
        static ScriptFuncBinding s_sh_96;
        s_sh_96.m_pszReturnType = "void";
        s_sh_96.m_pszDescription = "Tell's code to use this topology for this RUI_CODE_TOPO_* category: topo, codeCat";
        s_sh_96.m_b28 = 0;
        s_sh_96.m_pszArgTypes = "var topo, int codeCat";
        s_sh_96.m_nFlags = 0;
        s_sh_96.m_pszScriptName = "RuiTopology_ShareWithCode";
        s_sh_96.m_pszFunction = "Script_RuiTopology_ShareWithCode";
        s_sh_96.m_pAdapter = (void*)&ScriptAdapter_1407a3f70;
        ScriptVM_RegisterFunction(vm, &s_sh_96, true);
    }
    {
        static ScriptFuncBinding s_sh_97;
        s_sh_97.m_pszReturnType = "void";
        s_sh_97.m_pszDescription = "Changes an existing RUI topology's position and orientation: topo, org, right, down";
        s_sh_97.m_b28 = 0;
        s_sh_97.m_pszArgTypes = "var topo, vector org, vector right, vector down";
        s_sh_97.m_nFlags = 0;
        s_sh_97.m_pszScriptName = "RuiTopology_UpdatePos";
        s_sh_97.m_pszFunction = "Script_RuiTopology_UpdatePos";
        s_sh_97.m_pAdapter = (void*)&ScriptAdapter_1407a4000;
        ScriptVM_RegisterFunction(vm, &s_sh_97, true);
    }
    {
        static ScriptFuncBinding s_sh_98;
        s_sh_98.m_pszReturnType = "void";
        s_sh_98.m_pszDescription = "Changes an existing RUI sphere topology's arc subdivisions: topo, arcHorzDeg, arcVertDeg, arcSubdivDeg";
        s_sh_98.m_b28 = 0;
        s_sh_98.m_pszArgTypes = "var topo, float arcHorzDeg, float arcVertDeg, float arcSubdivDeg";
        s_sh_98.m_nFlags = 0;
        s_sh_98.m_pszScriptName = "RuiTopology_UpdateSphereArcs";
        s_sh_98.m_pszFunction = "Script_RuiTopology_UpdateSphereArcs";
        s_sh_98.m_pAdapter = (void*)&ScriptAdapter_1407a40a0;
        ScriptVM_RegisterFunction(vm, &s_sh_98, true);
    }
    {
        static ScriptFuncBinding s_sh_99;
        s_sh_99.m_pszReturnType = "void";
        s_sh_99.m_pszDescription = "Make this topology's origin, right, and down relative to a tag on an entity: topo, parentEnt, attachment";
        s_sh_99.m_b28 = 0;
        s_sh_99.m_pszArgTypes = "var topo, entity parentEnt, string attachment = \"\"";
        s_sh_99.m_nFlags = 0;
        s_sh_99.m_pszScriptName = "RuiTopology_SetParent";
        s_sh_99.m_pszFunction = "Script_RuiTopology_SetParent";
        s_sh_99.m_pAdapter = (void*)&ScriptAdapter_1407a4230;
        ScriptVM_RegisterFunction(vm, &s_sh_99, true);
    }
    {
        static ScriptFuncBinding s_sh_100;
        s_sh_100.m_pszReturnType = "var";
        s_sh_100.m_pszDescription = "Creates a new RUI instance on the given topology: uiName, topo, drawGroup, sortKey";
        s_sh_100.m_b28 = 0;
        s_sh_100.m_pszArgTypes = "asset uiName, var topo, int drawGroup, int sortKey";
        s_sh_100.m_nFlags = 0;
        s_sh_100.m_pszScriptName = "RuiCreate";
        s_sh_100.m_pszFunction = "Script_Rui_Create";
        s_sh_100.m_pAdapter = (void*)&ScriptAdapter_1407a43f0;
        ScriptVM_RegisterFunction(vm, &s_sh_100, true);
    }
    {
        static ScriptFuncBinding s_sh_101;
        s_sh_101.m_pszReturnType = "var";
        s_sh_101.m_pszDescription = "Creates a new RUI instance for a nested widget and assigns the new instance handle to an argument : ruiHandle, argName, uiName";
        s_sh_101.m_b28 = 0;
        s_sh_101.m_pszArgTypes = "var ruiHandle, string argName, asset uiName";
        s_sh_101.m_nFlags = 0;
        s_sh_101.m_pszScriptName = "RuiCreateNested";
        s_sh_101.m_pszFunction = "Script_Rui_CreateNested";
        s_sh_101.m_pAdapter = (void*)&ScriptAdapter_1407a4430;
        ScriptVM_RegisterFunction(vm, &s_sh_101, true);
    }
    {
        static ScriptFuncBinding s_sh_102;
        s_sh_102.m_pszReturnType = "var";
        s_sh_102.m_pszDescription = "Creates a new RUI instance on the given static prop: propRui";
        s_sh_102.m_b28 = 0;
        s_sh_102.m_pszArgTypes = "StaticPropRui propRui";
        s_sh_102.m_nFlags = 0;
        s_sh_102.m_pszScriptName = "RuiCreateOnStaticProp";
        s_sh_102.m_pszFunction = "Script_Rui_CreateOnStaticProp";
        s_sh_102.m_pAdapter = (void*)&ScriptAdapter_1407a4470;
        ScriptVM_RegisterFunction(vm, &s_sh_102, true);
    }
    {
        static ScriptFuncBinding s_sh_103;
        s_sh_103.m_pszReturnType = "void";
        s_sh_103.m_pszDescription = "Change the draw group of a RUI instance";
        s_sh_103.m_b28 = 0;
        s_sh_103.m_pszArgTypes = "var uiInst, int drawGroup";
        s_sh_103.m_nFlags = 0;
        s_sh_103.m_pszScriptName = "RuiChangeDrawGroup";
        s_sh_103.m_pszFunction = "Script_Rui_ChangeDrawGroup";
        s_sh_103.m_pAdapter = (void*)&ScriptAdapter_1407a44b0;
        ScriptVM_RegisterFunction(vm, &s_sh_103, true);
    }
    {
        static ScriptFuncBinding s_sh_104;
        s_sh_104.m_pszReturnType = "void";
        s_sh_104.m_pszDescription = "Destroys an existing RUI instance, and script errors if the RUI was already destroyed: uiInst";
        s_sh_104.m_pszArgTypes = "var uiInst";
        s_sh_104.m_pszScriptName = "RuiDestroy";
        s_sh_104.m_b28 = 0;
        s_sh_104.m_pszFunction = "Script_Rui_Destroy";
        s_sh_104.m_nFlags = 0;
        s_sh_104.m_pAdapter = (void*)&ScriptAdapter_1407a4560;
        ScriptVM_RegisterFunction(vm, &s_sh_104, true);
    }
    {
        static ScriptFuncBinding s_sh_105;
        s_sh_105.m_pszReturnType = "void";
        s_sh_105.m_pszDescription = "Destroys an existing RUI instance, and silently does nothing if the RUI died on its own: uiInst";
        s_sh_105.m_pszArgTypes = "var uiInst";
        s_sh_105.m_pszScriptName = "RuiDestroyIfAlive";
        s_sh_105.m_b28 = 0;
        s_sh_105.m_pszFunction = "Script_Rui_DestroyIfAlive";
        s_sh_105.m_nFlags = 0;
        s_sh_105.m_pAdapter = (void*)&ScriptAdapter_1407a45e0;
        ScriptVM_RegisterFunction(vm, &s_sh_105, true);
    }
    {
        static ScriptFuncBinding s_sh_106;
        s_sh_106.m_pszReturnType = "void";
        s_sh_106.m_pszDescription = "Destroys an existing RUI instance that is nested in another parent RUI instance: uiInstParent, argName";
        s_sh_106.m_pszArgTypes = "var uiInstParent, string argName";
        s_sh_106.m_pszScriptName = "RuiDestroyNested";
        s_sh_106.m_b28 = 0;
        s_sh_106.m_pszFunction = "Script_Rui_DestroyNested";
        s_sh_106.m_nFlags = 0;
        s_sh_106.m_pAdapter = (void*)&ScriptAdapter_1407a4670;
        ScriptVM_RegisterFunction(vm, &s_sh_106, true);
    }
    {
        static ScriptFuncBinding s_sh_107;
        s_sh_107.m_pszReturnType = "void";
        s_sh_107.m_pszDescription = "Destroys an existing RUI instance that is nested in another parent RUI instance, and does nothing if the RUI was already destroyed: uiInstParent, argName";
        s_sh_107.m_pszArgTypes = "var uiInstParent, string argName";
        s_sh_107.m_pszScriptName = "RuiDestroyNestedIfAlive";
        s_sh_107.m_b28 = 0;
        s_sh_107.m_pszFunction = "Script_Rui_DestroyNestedIfAlive";
        s_sh_107.m_nFlags = 0;
        s_sh_107.m_pAdapter = (void*)&ScriptAdapter_1407a46b0;
        ScriptVM_RegisterFunction(vm, &s_sh_107, true);
    }
    {
        static ScriptFuncBinding s_sh_108;
        s_sh_108.m_pszReturnType = "void";
        s_sh_108.m_pszDescription = "Set whether this RUI is visible: uiInst, visible";
        s_sh_108.m_b28 = 0;
        s_sh_108.m_pszArgTypes = "var uiInst, bool visible";
        s_sh_108.m_nFlags = 0;
        s_sh_108.m_pszScriptName = "RuiSetVisible";
        s_sh_108.m_pszFunction = "Script_Rui_SetVisible";
        s_sh_108.m_pAdapter = (void*)&ScriptAdapter_1407a46f0;
        ScriptVM_RegisterFunction(vm, &s_sh_108, true);
    }
    {
        static ScriptFuncBinding s_sh_109;
        s_sh_109.m_pszReturnType = "void";
        s_sh_109.m_pszDescription = "Change this UI's actual resolution, usually to fix aspect ratio issues for a fullscreen RUI: uiInst, resX, resY";
        s_sh_109.m_b28 = 0;
        s_sh_109.m_pszArgTypes = "var uiInst, float resX, float resY";
        s_sh_109.m_nFlags = 0;
        s_sh_109.m_pszScriptName = "RuiSetResolution";
        s_sh_109.m_pszFunction = "Script_Rui_SetResolution";
        s_sh_109.m_pAdapter = (void*)&ScriptAdapter_1407a4780;
        ScriptVM_RegisterFunction(vm, &s_sh_109, true);
    }
    {
        static ScriptFuncBinding s_sh_110;
        s_sh_110.m_pszReturnType = "void";
        s_sh_110.m_pszDescription = "Sets a string argument: uiInst, argName, value";
        s_sh_110.m_b28 = 0;
        s_sh_110.m_pszArgTypes = "var uiInst, string argName, string value";
        s_sh_110.m_nFlags = 0;
        s_sh_110.m_pszScriptName = "RuiSetString";
        s_sh_110.m_pszFunction = "Script_Rui_SetString";
        s_sh_110.m_pAdapter = (void*)&ScriptAdapter_1407a48b0;
        ScriptVM_RegisterFunction(vm, &s_sh_110, true);
    }
    {
        static ScriptFuncBinding s_sh_111;
        s_sh_111.m_pszReturnType = "void";
        s_sh_111.m_pszDescription = "Sets an asset argument: uiInst, argName, value";
        s_sh_111.m_pszArgTypes = "var uiInst, string argName, asset value";
        s_sh_111.m_pszScriptName = "RuiSetAsset";
        s_sh_111.m_b28 = 0;
        s_sh_111.m_pszFunction = "Script_Rui_SetAsset";
        s_sh_111.m_nFlags = 0;
        s_sh_111.m_pAdapter = (void*)&ScriptAdapter_1407a48f0;
        ScriptVM_RegisterFunction(vm, &s_sh_111, true);
    }
    {
        static ScriptFuncBinding s_sh_112;
        s_sh_112.m_pszReturnType = "void";
        s_sh_112.m_pszDescription = "Sets an image argument: uiInst, argName, value";
        s_sh_112.m_pszArgTypes = "var uiInst, string argName, asset value";
        s_sh_112.m_pszScriptName = "RuiSetImage";
        s_sh_112.m_b28 = 0;
        s_sh_112.m_pszFunction = "Script_Rui_SetImage";
        s_sh_112.m_nFlags = 0;
        s_sh_112.m_pAdapter = (void*)&ScriptAdapter_1407a4930;
        ScriptVM_RegisterFunction(vm, &s_sh_112, true);
    }
    {
        static ScriptFuncBinding s_sh_113;
        s_sh_113.m_pszReturnType = "void";
        s_sh_113.m_pszDescription = "Sets a bool argument: uiInst, argName, value";
        s_sh_113.m_b28 = 0;
        s_sh_113.m_pszArgTypes = "var uiInst, string argName, bool value";
        s_sh_113.m_nFlags = 0;
        s_sh_113.m_pszScriptName = "RuiSetBool";
        s_sh_113.m_pszFunction = "Script_Rui_SetBool";
        s_sh_113.m_pAdapter = (void*)&ScriptAdapter_1407a4970;
        ScriptVM_RegisterFunction(vm, &s_sh_113, true);
    }
    {
        static ScriptFuncBinding s_sh_114;
        s_sh_114.m_pszReturnType = "void";
        s_sh_114.m_pszDescription = "Sets an integer argument: uiInst, argName, value";
        s_sh_114.m_b28 = 0;
        s_sh_114.m_pszArgTypes = "var uiInst, string argName, int value";
        s_sh_114.m_nFlags = 0;
        s_sh_114.m_pszScriptName = "RuiSetInt";
        s_sh_114.m_pszFunction = "Script_Rui_SetInt";
        s_sh_114.m_pAdapter = (void*)&ScriptAdapter_1407a4ac0;
        ScriptVM_RegisterFunction(vm, &s_sh_114, true);
    }
    {
        static ScriptFuncBinding s_sh_115;
        s_sh_115.m_pszReturnType = "void";
        s_sh_115.m_pszDescription = "Sets a float argument: uiInst, argName, value";
        s_sh_115.m_pszArgTypes = "var uiInst, string argName, float value";
        s_sh_115.m_pszScriptName = "RuiSetFloat";
        s_sh_115.m_b28 = 0;
        s_sh_115.m_pszFunction = "Script_Rui_SetFloat";
        s_sh_115.m_nFlags = 0;
        s_sh_115.m_pAdapter = (void*)&ScriptAdapter_1407a4c20;
        ScriptVM_RegisterFunction(vm, &s_sh_115, true);
    }
    {
        static ScriptFuncBinding s_sh_116;
        s_sh_116.m_pszReturnType = "void";
        s_sh_116.m_pszDescription = "Sets a float2 argument: uiInst, argName, value";
        s_sh_116.m_pszArgTypes = "var uiInst, string argName, vector value";
        s_sh_116.m_pszScriptName = "RuiSetFloat2";
        s_sh_116.m_b28 = 0;
        s_sh_116.m_pszFunction = "Script_Rui_SetFloat2";
        s_sh_116.m_nFlags = 0;
        s_sh_116.m_pAdapter = (void*)&ScriptAdapter_1407a4df0;
        ScriptVM_RegisterFunction(vm, &s_sh_116, true);
    }
    {
        static ScriptFuncBinding s_sh_117;
        s_sh_117.m_pszReturnType = "void";
        s_sh_117.m_pszDescription = "Sets a float3 argument: uiInst, argName, value";
        s_sh_117.m_pszArgTypes = "var uiInst, string argName, vector value";
        s_sh_117.m_pszScriptName = "RuiSetFloat3";
        s_sh_117.m_b28 = 0;
        s_sh_117.m_pszFunction = "Script_Rui_SetFloat3";
        s_sh_117.m_nFlags = 0;
        s_sh_117.m_pAdapter = (void*)&ScriptAdapter_1407a4fb0;
        ScriptVM_RegisterFunction(vm, &s_sh_117, true);
    }
    {
        static ScriptFuncBinding s_sh_118;
        s_sh_118.m_pszReturnType = "void";
        s_sh_118.m_pszDescription = "Sets a game time argument: uiInst, argName, value";
        s_sh_118.m_pszArgTypes = "var uiInst, string argName, float value";
        s_sh_118.m_pszScriptName = "RuiSetGameTime";
        s_sh_118.m_b28 = 0;
        s_sh_118.m_pszFunction = "Script_Rui_SetGameTime";
        s_sh_118.m_nFlags = 0;
        s_sh_118.m_pAdapter = (void*)&ScriptAdapter_1407a51a0;
        ScriptVM_RegisterFunction(vm, &s_sh_118, true);
    }
    {
        static ScriptFuncBinding s_sh_119;
        s_sh_119.m_pszReturnType = "void";
        s_sh_119.m_pszDescription = "Sets a float4 argument from color/alpha: uiInst, argName, color, alpha";
        s_sh_119.m_b28 = 0;
        s_sh_119.m_pszArgTypes = "var uiInst, string argName, vector color, float alpha";
        s_sh_119.m_nFlags = 0;
        s_sh_119.m_pszScriptName = "RuiSetColorAlpha";
        s_sh_119.m_pszFunction = "Script_Rui_SetColorAlpha";
        s_sh_119.m_pAdapter = (void*)&ScriptAdapter_1407a5330;
        ScriptVM_RegisterFunction(vm, &s_sh_119, true);
    }
    {
        static ScriptFuncBinding s_sh_120;
        s_sh_120.m_pszReturnType = "void";
        s_sh_120.m_pszDescription = "Continuously tracks a float4 argument";
        s_sh_120.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_120.m_pszScriptName = "RuiTrackFloat4";
        s_sh_120.m_b28 = 0;
        s_sh_120.m_pszFunction = "Script_Rui_TrackFloat4";
        s_sh_120.m_nFlags = 0;
        s_sh_120.m_pAdapter = (void*)&ScriptAdapter_1407a5370;
        ScriptVM_RegisterFunction(vm, &s_sh_120, true);
    }
    {
        static ScriptFuncBinding s_sh_121;
        s_sh_121.m_pszReturnType = "void";
        s_sh_121.m_pszDescription = "Continuously tracks a float3 argument";
        s_sh_121.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_121.m_pszScriptName = "RuiTrackFloat3";
        s_sh_121.m_b28 = 0;
        s_sh_121.m_pszFunction = "Script_Rui_TrackFloat3";
        s_sh_121.m_nFlags = 0;
        s_sh_121.m_pAdapter = (void*)&ScriptAdapter_1407a53c0;
        ScriptVM_RegisterFunction(vm, &s_sh_121, true);
    }
    {
        static ScriptFuncBinding s_sh_122;
        s_sh_122.m_pszReturnType = "void";
        s_sh_122.m_pszDescription = "Continuously tracks a float2 argument";
        s_sh_122.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_122.m_pszScriptName = "RuiTrackFloat2";
        s_sh_122.m_b28 = 0;
        s_sh_122.m_pszFunction = "Script_Rui_TrackFloat2";
        s_sh_122.m_nFlags = 0;
        s_sh_122.m_pAdapter = (void*)&ScriptAdapter_1407a5410;
        ScriptVM_RegisterFunction(vm, &s_sh_122, true);
    }
    {
        static ScriptFuncBinding s_sh_123;
        s_sh_123.m_pszReturnType = "void";
        s_sh_123.m_pszDescription = "Continuously tracks a float argument";
        s_sh_123.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_123.m_pszScriptName = "RuiTrackFloat";
        s_sh_123.m_b28 = 0;
        s_sh_123.m_pszFunction = "Script_Rui_TrackFloat";
        s_sh_123.m_nFlags = 0;
        s_sh_123.m_pAdapter = (void*)&ScriptAdapter_1407a5460;
        ScriptVM_RegisterFunction(vm, &s_sh_123, true);
    }
    {
        static ScriptFuncBinding s_sh_124;
        s_sh_124.m_pszReturnType = "void";
        s_sh_124.m_pszDescription = "Continuously tracks an int argument";
        s_sh_124.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_124.m_pszScriptName = "RuiTrackInt";
        s_sh_124.m_b28 = 0;
        s_sh_124.m_pszFunction = "Script_Rui_TrackInt";
        s_sh_124.m_nFlags = 0;
        s_sh_124.m_pAdapter = (void*)&ScriptAdapter_1407a54b0;
        ScriptVM_RegisterFunction(vm, &s_sh_124, true);
    }
    {
        static ScriptFuncBinding s_sh_125;
        s_sh_125.m_pszReturnType = "void";
        s_sh_125.m_pszDescription = "Continuously tracks a boolean argument";
        s_sh_125.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_125.m_pszScriptName = "RuiTrackBool";
        s_sh_125.m_b28 = 0;
        s_sh_125.m_pszFunction = "Script_Rui_TrackBool";
        s_sh_125.m_nFlags = 0;
        s_sh_125.m_pAdapter = (void*)&ScriptAdapter_1407a5500;
        ScriptVM_RegisterFunction(vm, &s_sh_125, true);
    }
    {
        static ScriptFuncBinding s_sh_126;
        s_sh_126.m_pszReturnType = "void";
        s_sh_126.m_pszDescription = "Continuously tracks a gametime argument";
        s_sh_126.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_126.m_pszScriptName = "RuiTrackGameTime";
        s_sh_126.m_b28 = 0;
        s_sh_126.m_pszFunction = "Script_Rui_TrackGameTime";
        s_sh_126.m_nFlags = 0;
        s_sh_126.m_pAdapter = (void*)&ScriptAdapter_1407a5550;
        ScriptVM_RegisterFunction(vm, &s_sh_126, true);
    }
    {
        static ScriptFuncBinding s_sh_127;
        s_sh_127.m_pszReturnType = "void";
        s_sh_127.m_pszDescription = "Continuously tracks an image argument";
        s_sh_127.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_127.m_pszScriptName = "RuiTrackImage";
        s_sh_127.m_b28 = 0;
        s_sh_127.m_pszFunction = "Script_Rui_TrackImage";
        s_sh_127.m_nFlags = 0;
        s_sh_127.m_pAdapter = (void*)&ScriptAdapter_1407a55a0;
        ScriptVM_RegisterFunction(vm, &s_sh_127, true);
    }
    {
        static ScriptFuncBinding s_sh_128;
        s_sh_128.m_pszReturnType = "void";
        s_sh_128.m_pszDescription = "Continuously tracks a string argument";
        s_sh_128.m_pszArgTypes = "var uiInst, string argName, entity trackEnt, int trackProp, int customInt = 0";
        s_sh_128.m_pszScriptName = "RuiTrackString";
        s_sh_128.m_b28 = 0;
        s_sh_128.m_pszFunction = "Script_Rui_TrackString";
        s_sh_128.m_nFlags = 0;
        s_sh_128.m_pAdapter = (void*)&ScriptAdapter_1407a55f0;
        ScriptVM_RegisterFunction(vm, &s_sh_128, true);
    }
    {
        static ScriptFuncBinding s_sh_129;
        s_sh_129.m_b28 = 0;
        s_sh_129.m_pszDescription = "Calculate distance sort key : eye, pos";
        s_sh_129.m_nFlags = 0;
        s_sh_129.m_pszReturnType = "int";
        s_sh_129.m_pszArgTypes = "vector eye, vector pos";
        s_sh_129.m_pszScriptName = "RuiCalculateDistanceSortKey";
        s_sh_129.m_pszFunction = "Script_Rui_CalculateDistanceSortKey";
        s_sh_129.m_pAdapter = (void*)&ScriptAdapter_1407a5640;
        ScriptVM_RegisterFunction(vm, &s_sh_129, true);
    }
    {
        static ScriptFuncBinding s_sh_130;
        s_sh_130.m_pszReturnType = "void";
        s_sh_130.m_pszDescription = "Keeps sort key updated : uiInst, update, argName";
        s_sh_130.m_b28 = 0;
        s_sh_130.m_pszArgTypes = "var uiInst, bool update, string argName";
        s_sh_130.m_nFlags = 0;
        s_sh_130.m_pszScriptName = "RuiKeepSortKeyUpdated";
        s_sh_130.m_pszFunction = "Script_Rui_KeepSortKeyUpdated";
        s_sh_130.m_pAdapter = (void*)&ScriptAdapter_1407a5730;
        ScriptVM_RegisterFunction(vm, &s_sh_130, true);
    }
    {
        static ScriptFuncBinding s_sh_131;
        s_sh_131.m_pszDescription = "Checks if an asset exists for this image name";
        ScriptParamVec_Clear(&s_sh_131.m_ParamVec);
        s_sh_131.m_pParamTypes = nullptr;
        s_sh_131.m_pszScriptName = "RuiImageExists";
        s_sh_131.m_nParamCount = 0;
        s_sh_131.m_pszFunction = "Script_Rui_ImageExists";
        s_sh_131.m_bIsStatic = 0;
        s_sh_131.m_pszReturnType = nullptr;
        s_sh_131.m_pszArgTypes = nullptr;
        s_sh_131.m_nFlags = 0;
        SharedClientUI_deduce_140317360(&s_sh_131, (void*)&SharedClientUI_fn_140722950);
        s_sh_131.m_pAdapter = (void*)&ScriptAdapter_1407af8d0;
        ScriptVM_RegisterFunction(vm, &s_sh_131, false);
    }
    {
        static ScriptFuncBinding s_sh_132;
        s_sh_132.m_pszArgTypes = "var uiInst";
        s_sh_132.m_pszDescription = "Gets the size of the rui (in virtual coordinates) from the last time it was drawn";
        s_sh_132.m_pszReturnType = "vector";
        s_sh_132.m_pszScriptName = "RuiGetLastScreenSize";
        s_sh_132.m_b28 = 0;
        s_sh_132.m_pszFunction = "Script_Rui_GetLastScreenSize";
        s_sh_132.m_nFlags = 0;
        s_sh_132.m_pAdapter = (void*)&ScriptAdapter_1407a5810;
        ScriptVM_RegisterFunction(vm, &s_sh_132, true);
    }
    {
        static ScriptFuncBinding s_sh_133;
        s_sh_133.m_pszReturnType = "vector";
        s_sh_133.m_pszDescription = "Gets the position of the rui (in virtual coordinates) from the last time it was drawn";
        s_sh_133.m_pszArgTypes = "var uiInst";
        s_sh_133.m_pszScriptName = "RuiGetLastScreenPosition";
        s_sh_133.m_b28 = 0;
        s_sh_133.m_pszFunction = "Script_Rui_GetLastScreenPosition";
        s_sh_133.m_nFlags = 0;
        s_sh_133.m_pAdapter = (void*)&ScriptAdapter_1407a5900;
        ScriptVM_RegisterFunction(vm, &s_sh_133, true);
    }
    {
        static ScriptFuncBinding s_sh_134;
        s_sh_134.m_pszReturnType = "var";
        s_sh_134.m_pszDescription = "Gets the embedded rui that will draw with the given substitution name";
        s_sh_134.m_b28 = 0;
        s_sh_134.m_pszArgTypes = "string substitutionName";
        s_sh_134.m_nFlags = 0;
        s_sh_134.m_pszScriptName = "RuiGetEmbeddedHandle";
        s_sh_134.m_pszFunction = "Script_Rui_GetEmbeddedRuiHandle";
        s_sh_134.m_pAdapter = (void*)&ScriptAdapter_1407a59f0;
        ScriptVM_RegisterFunction(vm, &s_sh_134, true);
    }
    {
        static ScriptFuncBinding s_sh_135;
        s_sh_135.m_pszReturnType = "void";
        s_sh_135.m_pszDescription = "Sets a bool argument in a macro rui";
        s_sh_135.m_b28 = 0;
        s_sh_135.m_pszArgTypes = "var embeddedHandle, string argName, bool value";
        s_sh_135.m_nFlags = 0;
        s_sh_135.m_pszScriptName = "RuiSetEmbeddedRuiBool";
        s_sh_135.m_pszFunction = "Script_Rui_SetEmbeddedRuiBool";
        s_sh_135.m_pAdapter = (void*)&ScriptAdapter_1407a5b20;
        ScriptVM_RegisterFunction(vm, &s_sh_135, true);
    }
    {
        static ScriptFuncBinding s_sh_136;
        s_sh_136.m_pszReturnType = "void";
        s_sh_136.m_pszDescription = "Sets a int argument in a macro rui";
        s_sh_136.m_b28 = 0;
        s_sh_136.m_pszArgTypes = "var embeddedHandle, string argName, int value";
        s_sh_136.m_nFlags = 0;
        s_sh_136.m_pszScriptName = "RuiSetEmbeddedRuiInt";
        s_sh_136.m_pszFunction = "Script_Rui_SetEmbeddedRuiInt";
        s_sh_136.m_pAdapter = (void*)&ScriptAdapter_1407a5b60;
        ScriptVM_RegisterFunction(vm, &s_sh_136, true);
    }
    {
        static ScriptFuncBinding s_sh_137;
        s_sh_137.m_pszReturnType = "void";
        s_sh_137.m_pszDescription = "Sets a float argument in a macro rui";
        s_sh_137.m_b28 = 0;
        s_sh_137.m_pszArgTypes = "var embeddedHandle, string argName, float value";
        s_sh_137.m_nFlags = 0;
        s_sh_137.m_pszScriptName = "RuiSetEmbeddedRuiFloat";
        s_sh_137.m_pszFunction = "Script_Rui_SetEmbeddedRuiFloat";
        s_sh_137.m_pAdapter = (void*)&ScriptAdapter_1407a5ba0;
        ScriptVM_RegisterFunction(vm, &s_sh_137, true);
    }
    {
        static ScriptFuncBinding s_sh_138;
        s_sh_138.m_pszReturnType = "void";
        s_sh_138.m_pszDescription = "Sets a float2 argument in a macro rui";
        s_sh_138.m_pszArgTypes = "var embeddedHandle, string argName, vector value";
        s_sh_138.m_pszScriptName = "RuiSetEmbeddedRuiFloat2";
        s_sh_138.m_b28 = 0;
        s_sh_138.m_pszFunction = "Script_Rui_SetEmbeddedRuiFloat2";
        s_sh_138.m_nFlags = 0;
        s_sh_138.m_pAdapter = (void*)&ScriptAdapter_1407a5be0;
        ScriptVM_RegisterFunction(vm, &s_sh_138, true);
    }
    {
        static ScriptFuncBinding s_sh_139;
        s_sh_139.m_pszReturnType = "void";
        s_sh_139.m_pszDescription = "Sets a float3 argument in a macro rui";
        s_sh_139.m_pszArgTypes = "var embeddedHandle, string argName, vector value";
        s_sh_139.m_pszScriptName = "RuiSetEmbeddedRuiFloat3";
        s_sh_139.m_b28 = 0;
        s_sh_139.m_pszFunction = "Script_Rui_SetEmbeddedRuiFloat3";
        s_sh_139.m_nFlags = 0;
        s_sh_139.m_pAdapter = (void*)&ScriptAdapter_1407a5c20;
        ScriptVM_RegisterFunction(vm, &s_sh_139, true);
    }
    {
        static ScriptFuncBinding s_sh_140;
        s_sh_140.m_pszReturnType = "void";
        s_sh_140.m_pszDescription = "Sets a float4 argument from color/alpha in a macro rui";
        s_sh_140.m_b28 = 0;
        s_sh_140.m_pszArgTypes = "var embeddedHandle, string argName, vector color, float alpha";
        s_sh_140.m_nFlags = 0;
        s_sh_140.m_pszScriptName = "RuiSetEmbeddedRuiColorAlpha";
        s_sh_140.m_pszFunction = "Script_Rui_SetEmbeddedRuiColorAlpha";
        s_sh_140.m_pAdapter = (void*)&ScriptAdapter_1407a5c60;
        ScriptVM_RegisterFunction(vm, &s_sh_140, true);
    }
    {
        static ScriptFuncBinding s_sh_141;
        s_sh_141.m_pszReturnType = "void";
        s_sh_141.m_pszDescription = "Sets a string argument in a macro rui";
        s_sh_141.m_b28 = 0;
        s_sh_141.m_pszArgTypes = "var embeddedHandle, string argName, string value";
        s_sh_141.m_nFlags = 0;
        s_sh_141.m_pszScriptName = "RuiSetEmbeddedRuiString";
        s_sh_141.m_pszFunction = "Script_Rui_SetEmbeddedRuiString";
        s_sh_141.m_pAdapter = (void*)&ScriptAdapter_1407a5ca0;
        ScriptVM_RegisterFunction(vm, &s_sh_141, true);
    }
    {
        static ScriptFuncBinding s_sh_142;
        s_sh_142.m_pszReturnType = "void";
        s_sh_142.m_pszDescription = "Executes a UI script function with arbitrary arguments. (supports int, float, bool, vector, string, and the fake UI player entity)";
        s_sh_142.m_b28 = 0;
        s_sh_142.m_pszArgTypes = "string funcName, ...";
        s_sh_142.m_nFlags = 0;
        s_sh_142.m_pszScriptName = "RunUIScript";
        s_sh_142.m_pszFunction = "Script_RunUIScript";
        s_sh_142.m_pAdapter = (void*)&ScriptAdapter_1407a5ce0;
        ScriptVM_RegisterFunction(vm, &s_sh_142, true);
    }
    {
        static ScriptFuncBinding s_sh_143;
        s_sh_143.m_pszReturnType = "vector";
        s_sh_143.m_pszDescription = "Converts standard RGB to linear color";
        s_sh_143.m_pszArgTypes = "vector";
        s_sh_143.m_pszScriptName = "SrgbToLinear";
        s_sh_143.m_b28 = 0;
        s_sh_143.m_pszFunction = "Script_SrgbToLinear";
        s_sh_143.m_nFlags = 0;
        s_sh_143.m_pAdapter = (void*)&ScriptAdapter_1407a5d20;
        ScriptVM_RegisterFunction(vm, &s_sh_143, true);
    }
    {
        static ScriptFuncBinding s_sh_144;
        s_sh_144.m_b28 = 0;
        s_sh_144.m_pszDescription = "Converts a string to an asset. Caution: Do not use unless you understand vbspinfo.";
        s_sh_144.m_nFlags = 0;
        s_sh_144.m_pszReturnType = "asset";
        s_sh_144.m_pszArgTypes = "string assetPath";
        s_sh_144.m_pszScriptName = "GetAssetFromString";
        s_sh_144.m_pszFunction = "Script_AssetDownloads_GetAssetFromString";
        s_sh_144.m_pAdapter = (void*)&ScriptAdapter_1407a5e20;
        ScriptVM_RegisterFunction(vm, &s_sh_144, true);
    }
    {
        static ScriptFuncBinding s_sh_145;
        s_sh_145.m_pszDescription = "Lock FOV to 70 until an equal number of PopLockFOV calls.";
        ScriptParamVec_Clear(&s_sh_145.m_ParamVec);
        s_sh_145.m_pParamTypes = nullptr;
        s_sh_145.m_pszScriptName = "PushLockFOV";
        s_sh_145.m_pszFunction = "PushLockFOV";
        s_sh_145.m_nParamCount = 0;
        s_sh_145.m_nReturnType = 0;
        s_sh_145.m_pAdapter = (void*)&ScriptAdapter_1407af890;
        s_sh_145.m_bIsStatic = 0;
        s_sh_145.m_pszReturnType = "void";
        s_sh_145.m_pszArgTypes = "";
        s_sh_145.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_145, false);
    }
    {
        static ScriptFuncBinding s_sh_146;
        s_sh_146.m_pszDescription = "Lock FOV to 70 until an equal number of PopLockFOV calls.";
        ScriptParamVec_Clear(&s_sh_146.m_ParamVec);
        s_sh_146.m_pParamTypes = nullptr;
        s_sh_146.m_pszScriptName = "PopLockFOV";
        s_sh_146.m_pszFunction = "PopLockFOV";
        s_sh_146.m_nParamCount = 0;
        s_sh_146.m_nReturnType = 0;
        s_sh_146.m_pAdapter = (void*)&ScriptAdapter_1407af830;
        s_sh_146.m_bIsStatic = 0;
        s_sh_146.m_pszReturnType = "void";
        s_sh_146.m_pszArgTypes = "";
        s_sh_146.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_146, false);
    }
    {
        static ScriptFuncBinding s_sh_147;
        s_sh_147.m_pszDescription = "Returns true if the client is currently in overview mode.";
        ScriptParamVec_Clear(&s_sh_147.m_ParamVec);
        s_sh_147.m_pParamTypes = nullptr;
        s_sh_147.m_pszScriptName = "IsInOverviewMode";
        s_sh_147.m_nParamCount = 0;
        s_sh_147.m_pszFunction = "Script_IsInOverviewMode";
        s_sh_147.m_bIsStatic = 0;
        s_sh_147.m_pAdapter = (void*)&ScriptAdapter_1407af7e0;
        s_sh_147.m_pszReturnType = nullptr;
        s_sh_147.m_pszArgTypes = nullptr;
        s_sh_147.m_nFlags = 0;
        s_sh_147.m_nReturnType = 6;
        ScriptVM_RegisterFunction(vm, &s_sh_147, false);
    }
    {
        static ScriptFuncBinding s_sh_148;
        s_sh_148.m_pszDescription = "Given a UI position (in pixels), get a 3D vector pointing from main view origin to that UI position. Cannot be used in overview mode, so make sure to check IsInOverviewMode() first before calling this function.";
        ScriptParamVec_Clear(&s_sh_148.m_ParamVec);
        s_sh_148.m_pParamTypes = nullptr;
        s_sh_148.m_pszScriptName = "GetWorldDirectionFor2DPoint";
        s_sh_148.m_nParamCount = 0;
        s_sh_148.m_pszFunction = "Script_GetWorldDirectionFor2DPoint";
        s_sh_148.m_bIsStatic = 0;
        s_sh_148.m_pszReturnType = nullptr;
        s_sh_148.m_pszArgTypes = nullptr;
        s_sh_148.m_nFlags = 0;
        SharedClientUI_deduce_14069a0c0(&s_sh_148, (void*)&SharedClientUI_fn_1407715c0);
        s_sh_148.m_pAdapter = (void*)&ScriptAdapter_1407af700;
        ScriptVM_RegisterFunction(vm, &s_sh_148, false);
    }
    {
        static ScriptFuncBinding s_sh_149;
        s_sh_149.m_pszDescription = "Returns main view origin for the client. May NOT match the player's aim origin, since client does a bunch of stuff to the client's camera that doesn't get accounted for on the server.";
        ScriptParamVec_Clear(&s_sh_149.m_ParamVec);
        s_sh_149.m_pParamTypes = nullptr;
        s_sh_149.m_pszScriptName = "GetFinalClientMainViewOrigin";
        s_sh_149.m_nParamCount = 0;
        s_sh_149.m_pszFunction = "Script_GetFinalClientMainViewOrigin";
        s_sh_149.m_bIsStatic = 0;
        s_sh_149.m_pAdapter = (void*)&ScriptAdapter_1407af650;
        s_sh_149.m_pszReturnType = nullptr;
        s_sh_149.m_pszArgTypes = nullptr;
        s_sh_149.m_nFlags = 0;
        s_sh_149.m_nReturnType = 3;
        ScriptVM_RegisterFunction(vm, &s_sh_149, false);
    }
    {
        static ScriptFuncBinding s_sh_150;
        s_sh_150.m_pszDescription = "Disables in game movement and displays the game cursor";
        ScriptParamVec_Clear(&s_sh_150.m_ParamVec);
        s_sh_150.m_pParamTypes = nullptr;
        s_sh_150.m_pszScriptName = "EnableGameCursorInGame";
        s_sh_150.m_nParamCount = 0;
        s_sh_150.m_nReturnType = 0;
        s_sh_150.m_pszFunction = "Script_EnableGameCursorInGame";
        s_sh_150.m_bIsStatic = 0;
        s_sh_150.m_pAdapter = (void*)&ScriptAdapter_1407af610;
        s_sh_150.m_pszReturnType = nullptr;
        s_sh_150.m_pszArgTypes = nullptr;
        s_sh_150.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_150, false);
    }
    {
        static ScriptFuncBinding s_sh_151;
        s_sh_151.m_pszDescription = "Enables in game movement and hides the game cursor";
        ScriptParamVec_Clear(&s_sh_151.m_ParamVec);
        s_sh_151.m_pParamTypes = nullptr;
        s_sh_151.m_pszScriptName = "DisableGameCursorInGame";
        s_sh_151.m_nParamCount = 0;
        s_sh_151.m_nReturnType = 0;
        s_sh_151.m_pszFunction = "Script_DisableGameCursorInGame";
        s_sh_151.m_bIsStatic = 0;
        s_sh_151.m_pAdapter = (void*)&ScriptAdapter_1407af5d0;
        s_sh_151.m_pszReturnType = nullptr;
        s_sh_151.m_pszArgTypes = nullptr;
        s_sh_151.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_151, false);
    }
    {
        static ScriptFuncBinding s_sh_152;
        s_sh_152.m_pszReturnType = "var";
        s_sh_152.m_pszDescription = "Sets the rui for cursor tooltips";
        s_sh_152.m_b28 = 0;
        s_sh_152.m_pszArgTypes = "string ruiPath";
        s_sh_152.m_nFlags = 0;
        s_sh_152.m_pszScriptName = "SetTooltipRui";
        s_sh_152.m_pszFunction = "Script_GameCursor_SetTooltipRui";
        s_sh_152.m_pAdapter = (void*)&ScriptAdapter_1407a5ea0;
        ScriptVM_RegisterFunction(vm, &s_sh_152, true);
    }
    {
        static ScriptFuncBinding s_sh_153;
        s_sh_153.m_pszDescription = "Hides the cursor tooltip";
        ScriptParamVec_Clear(&s_sh_153.m_ParamVec);
        s_sh_153.m_pParamTypes = nullptr;
        s_sh_153.m_pszScriptName = "HideTooltipRui";
        s_sh_153.m_nParamCount = 0;
        s_sh_153.m_nReturnType = 0;
        s_sh_153.m_pszFunction = "Script_GameCursor_HideTooltipRui";
        s_sh_153.m_bIsStatic = 0;
        s_sh_153.m_pAdapter = (void*)&ScriptAdapter_1407af590;
        s_sh_153.m_pszReturnType = nullptr;
        s_sh_153.m_pszArgTypes = nullptr;
        s_sh_153.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_153, false);
    }
    {
        static ScriptFuncBinding s_sh_154;
        s_sh_154.m_pszDescription = "Shows the cursor tooltip";
        ScriptParamVec_Clear(&s_sh_154.m_ParamVec);
        s_sh_154.m_pParamTypes = nullptr;
        s_sh_154.m_pszScriptName = "ShowTooltipRui";
        s_sh_154.m_nParamCount = 0;
        s_sh_154.m_nReturnType = 0;
        s_sh_154.m_pszFunction = "Script_GameCursor_ShowTooltipRui";
        s_sh_154.m_bIsStatic = 0;
        s_sh_154.m_pAdapter = (void*)&ScriptAdapter_1407af500;
        s_sh_154.m_pszReturnType = nullptr;
        s_sh_154.m_pszArgTypes = nullptr;
        s_sh_154.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_154, false);
    }
    {
        static ScriptFuncBinding s_sh_155;
        s_sh_155.m_pszReturnType = "var";
        s_sh_155.m_pszDescription = "Returns the rui for cursor tooltips";
        s_sh_155.m_pszArgTypes = "";
        s_sh_155.m_pszScriptName = "GetTooltipRui";
        s_sh_155.m_b28 = 0;
        s_sh_155.m_pszFunction = "Script_GameCursor_GetTooltipRui";
        s_sh_155.m_nFlags = 0;
        s_sh_155.m_pAdapter = (void*)&ScriptAdapter_1407a5ee0;
        ScriptVM_RegisterFunction(vm, &s_sh_155, true);
    }
    {
        static ScriptFuncBinding s_sh_156;
        s_sh_156.m_pszReturnType = "var";
        s_sh_156.m_pszDescription = "Returns the rui for the game cursor";
        s_sh_156.m_pszArgTypes = "";
        s_sh_156.m_pszScriptName = "GetCursorRui";
        s_sh_156.m_b28 = 0;
        s_sh_156.m_pszFunction = "Script_GameCursor_GetCursorRui";
        s_sh_156.m_nFlags = 0;
        s_sh_156.m_pAdapter = (void*)&ScriptAdapter_1407a5f70;
        ScriptVM_RegisterFunction(vm, &s_sh_156, true);
    }
    {
        static ScriptFuncBinding s_sh_157;
        s_sh_157.m_pszDescription = "Returns the anchor for the big map. Z is always 0";
        ScriptParamVec_Clear(&s_sh_157.m_ParamVec);
        s_sh_157.m_pParamTypes = nullptr;
        s_sh_157.m_pszScriptName = "GetBigMapZoomAnchor";
        s_sh_157.m_nParamCount = 0;
        s_sh_157.m_pszFunction = "Script_GetBigMapZoomAnchor";
        s_sh_157.m_bIsStatic = 0;
        s_sh_157.m_pAdapter = (void*)&ScriptAdapter_1407af440;
        s_sh_157.m_pszReturnType = nullptr;
        s_sh_157.m_pszArgTypes = nullptr;
        s_sh_157.m_nFlags = 0;
        s_sh_157.m_nReturnType = 3;
        ScriptVM_RegisterFunction(vm, &s_sh_157, false);
    }
    {
        static ScriptFuncBinding s_sh_158;
        s_sh_158.m_pszDescription = "Sets the anchor for the big map. Takes an x and a y";
        ScriptParamVec_Clear(&s_sh_158.m_ParamVec);
        s_sh_158.m_pParamTypes = nullptr;
        s_sh_158.m_pszScriptName = "SetBigMapZoomAnchor";
        s_sh_158.m_nParamCount = 0;
        s_sh_158.m_pszFunction = "Script_SetBigMapZoomAnchor";
        s_sh_158.m_bIsStatic = 0;
        s_sh_158.m_pszReturnType = nullptr;
        s_sh_158.m_pszArgTypes = nullptr;
        s_sh_158.m_nFlags = 0;
        SharedClientUI_deduce_1406995a0(&s_sh_158, (void*)&SharedClientUI_fn_1407729f0);
        s_sh_158.m_pAdapter = (void*)&ScriptAdapter_1407af3a0;
        ScriptVM_RegisterFunction(vm, &s_sh_158, false);
    }
    {
        static ScriptFuncBinding s_sh_159;
        s_sh_159.m_pszDescription = "Gets the zoom scale for the big map";
        ScriptParamVec_Clear(&s_sh_159.m_ParamVec);
        s_sh_159.m_pParamTypes = nullptr;
        s_sh_159.m_pszScriptName = "GetBigMapZoomScale";
        s_sh_159.m_nParamCount = 0;
        s_sh_159.m_pszFunction = "Script_GetBigMapZoomScale";
        s_sh_159.m_bIsStatic = 0;
        s_sh_159.m_pAdapter = (void*)&ScriptAdapter_1407af300;
        s_sh_159.m_pszReturnType = nullptr;
        s_sh_159.m_pszArgTypes = nullptr;
        s_sh_159.m_nFlags = 0;
        s_sh_159.m_nReturnType = 1;
        ScriptVM_RegisterFunction(vm, &s_sh_159, false);
    }
    {
        static ScriptFuncBinding s_sh_160;
        s_sh_160.m_pszDescription = "Sets the zoom scale for the big map";
        ScriptParamVec_Clear(&s_sh_160.m_ParamVec);
        s_sh_160.m_pParamTypes = nullptr;
        s_sh_160.m_pszScriptName = "SetBigMapZoomScale";
        s_sh_160.m_nParamCount = 0;
        s_sh_160.m_pszFunction = "Script_SetBigMapZoomScale";
        s_sh_160.m_bIsStatic = 0;
        s_sh_160.m_pszReturnType = nullptr;
        s_sh_160.m_pszArgTypes = nullptr;
        s_sh_160.m_nFlags = 0;
        SharedClientUI_deduce_1406993d0(&s_sh_160, (void*)&SharedClientUI_fn_1407729d0);
        s_sh_160.m_pAdapter = (void*)&ScriptAdapter_1407af290;
        ScriptVM_RegisterFunction(vm, &s_sh_160, false);
    }
    SharedClientUI_post_140871830();
    {
        static ScriptFuncBinding s_sh_161;
        s_sh_161.m_pszDescription = "Returns true if given player is playing a first-person animation only.";
        ScriptParamVec_Clear(&s_sh_161.m_ParamVec);
        s_sh_161.m_pParamTypes = nullptr;
        s_sh_161.m_pszScriptName = "IsPlayingFirstPersonAnimation";
        s_sh_161.m_nParamCount = 0;
        s_sh_161.m_pszFunction = "Client_ScriptIsPlayingFirstPersonAnimation";
        s_sh_161.m_bIsStatic = 0;
        s_sh_161.m_pszReturnType = nullptr;
        s_sh_161.m_pszArgTypes = nullptr;
        s_sh_161.m_nFlags = 0;
        SharedClientUI_deduce_140699c20(&s_sh_161, (void*)&SharedClientUI_fn_140870810);
        s_sh_161.m_pAdapter = (void*)&ScriptAdapter_1407af1e0;
        ScriptVM_RegisterFunction(vm, &s_sh_161, false);
    }
    {
        static ScriptFuncBinding s_sh_162;
        s_sh_162.m_pszDescription = "Returns true if given player is playing a first-person and third-person animation.";
        ScriptParamVec_Clear(&s_sh_162.m_ParamVec);
        s_sh_162.m_pParamTypes = nullptr;
        s_sh_162.m_pszScriptName = "IsPlayingFirstAndThirdPersonAnimation";
        s_sh_162.m_nParamCount = 0;
        s_sh_162.m_pszFunction = "Client_ScriptIsPlayingFirstAndThirdPersonAnimation";
        s_sh_162.m_bIsStatic = 0;
        s_sh_162.m_pszReturnType = nullptr;
        s_sh_162.m_pszArgTypes = nullptr;
        s_sh_162.m_nFlags = 0;
        SharedClientUI_deduce_140699c20(&s_sh_162, (void*)&SharedClientUI_fn_1408708d0);
        s_sh_162.m_pAdapter = (void*)&ScriptAdapter_1407af130;
        ScriptVM_RegisterFunction(vm, &s_sh_162, false);
    }
    {
        static ScriptFuncBinding s_sh_163;
        s_sh_163.m_pszDescription = "Returns true if given player is playing a first-person and third-person animation while parented to something.";
        ScriptParamVec_Clear(&s_sh_163.m_ParamVec);
        s_sh_163.m_pParamTypes = nullptr;
        s_sh_163.m_pszScriptName = "IsPlayingParentedFirstAndThirdPersonAnimation";
        s_sh_163.m_nParamCount = 0;
        s_sh_163.m_pszFunction = "Client_ScriptIsPlayingParentedFirstAndThirdPersonAnimation";
        s_sh_163.m_bIsStatic = 0;
        s_sh_163.m_pszReturnType = nullptr;
        s_sh_163.m_pszArgTypes = nullptr;
        s_sh_163.m_nFlags = 0;
        SharedClientUI_deduce_140699c20(&s_sh_163, (void*)&SharedClientUI_fn_140870990);
        s_sh_163.m_pAdapter = (void*)&ScriptAdapter_1407af080;
        ScriptVM_RegisterFunction(vm, &s_sh_163, false);
    }
    {
        static ScriptFuncBinding s_sh_164;
        s_sh_164.m_pszDescription = "Update spinner. You should call this every 50ms or so if you have a script function called during loading that takes more than 50ms.";
        ScriptParamVec_Clear(&s_sh_164.m_ParamVec);
        s_sh_164.m_pParamTypes = nullptr;
        s_sh_164.m_pszScriptName = "UpdateLoadingProgress";
        s_sh_164.m_nParamCount = 0;
        s_sh_164.m_nReturnType = 0;
        s_sh_164.m_pszFunction = "UpdateLoadingProgress_SuppressPumpMessages";
        s_sh_164.m_bIsStatic = 0;
        s_sh_164.m_pAdapter = (void*)&ScriptAdapter_1407af020;
        s_sh_164.m_pszReturnType = "void";
        s_sh_164.m_pszArgTypes = "";
        s_sh_164.m_nFlags = 0;
        ScriptVM_RegisterFunction(vm, &s_sh_164, false);
    }
    {
        static ScriptFuncBinding s_sh_165;
        s_sh_165.m_pszDescription = "Play text as speech audio.";
        ScriptParamVec_Clear(&s_sh_165.m_ParamVec);
        s_sh_165.m_pParamTypes = nullptr;
        s_sh_165.m_pszScriptName = "PlayTextToSpeech";
        s_sh_165.m_nParamCount = 0;
        s_sh_165.m_pszFunction = "Script_PlayTextToSpeech";
        s_sh_165.m_bIsStatic = 0;
        s_sh_165.m_pszReturnType = nullptr;
        s_sh_165.m_pszArgTypes = nullptr;
        s_sh_165.m_nFlags = 0;
        SharedClientUI_deduce_140698e30(&s_sh_165, (void*)&SharedClientUI_fn_140791780);
        s_sh_165.m_pAdapter = (void*)&ScriptAdapter_1407aeeb0;
        ScriptVM_RegisterFunction(vm, &s_sh_165, false);
    }
    {
        static ScriptFuncBinding s_sh_166;
        s_sh_166.m_pszDescription = "";
        ScriptParamVec_Clear(&s_sh_166.m_ParamVec);
        s_sh_166.m_pParamTypes = nullptr;
        s_sh_166.m_pszScriptName = "PIN_GetSessionId";
        s_sh_166.m_nParamCount = 0;
        s_sh_166.m_pszFunction = "Script_PIN_GetSessionId";
        s_sh_166.m_bIsStatic = 0;
        s_sh_166.m_pAdapter = (void*)&ScriptAdapter_1407aee30;
        s_sh_166.m_pszReturnType = nullptr;
        s_sh_166.m_pszArgTypes = nullptr;
        s_sh_166.m_nFlags = 0;
        s_sh_166.m_nReturnType = 34;
        ScriptVM_RegisterFunction(vm, &s_sh_166, false);
    }
    {
        static ScriptFuncBinding s_sh_167;
        s_sh_167.m_pszDescription = "Sets whether the current gameplay is considered \"multiplayer\" for Sony's cert requirements";
        ScriptParamVec_Clear(&s_sh_167.m_ParamVec);
        s_sh_167.m_pParamTypes = nullptr;
        s_sh_167.m_pszScriptName = "SetIsConsideredSonyMultiplayer";
        s_sh_167.m_nParamCount = 0;
        s_sh_167.m_pszFunction = "Script_SetIsConsideredSonyMultiplayer";
        s_sh_167.m_bIsStatic = 0;
        s_sh_167.m_pszReturnType = nullptr;
        s_sh_167.m_pszArgTypes = nullptr;
        s_sh_167.m_nFlags = 0;
        SharedClientUI_deduce_140698ea0(&s_sh_167, (void*)&Script_SetIsConsideredSonyMultiplayer);
        s_sh_167.m_pAdapter = (void*)&ScriptAdapter_1407aedf0;
        ScriptVM_RegisterFunction(vm, &s_sh_167, false);
    }
}
