// Engine core: creates and connects core application systems during startup.
#include "tier0/platform.h"

namespace
{
struct System
{
    struct Methods
    {
        void* reserved0;
        bool (*Connect)(System*, void*);
        void* reserved2[2];
        int (*Init)(System*);
        void* reserved5[6];
        int (*FindParm)(System*, const char*);
        void* reserved12;
        void (*SetShaderAPI)(System*, int);
    }* methods;

    FORCEINLINE bool Connect(void* factory) { return methods->Connect(this, factory); }
    FORCEINLINE int Init() { return methods->Init(this); }
    FORCEINLINE int FindParm(const char* name) { return methods->FindParm(this, name); }
    FORCEINLINE void SetShaderAPI(int api) { methods->SetShaderAPI(this, api); }
};
struct Group
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void RegisterSystems() = 0;
};
extern "C"
{
    __declspec(dllimport) long CoInitialize(void*);
    void PrepareSystems_140466C00();
    void InitServices_140D38D20();
    void RegisterServices_140D396D0();
    void FinishSystems_1402BAC80();
    void Error_140464C60(const char*, ...);
    extern bool g_ServicesInitialized_16981D18C;
    extern bool g_CommandLineReady_167208B0D;
    extern System g_CommandLine_141F07600;
    extern System* g_pFileSystem_14171A598;
    extern System g_Cvar_141F0EC60;
    extern System g_MaterialAPI_1635A6540;
    extern System g_System2F8_1417320B8;
    extern System g_StudioRender_141F073D0;
    extern System g_System310_14187A8A0;
    extern System g_DataCache_14172FDA0;
    extern System g_ModelCache_14172E090;
    extern System g_System338_141738C08;
    extern System g_System318_141F10730;
    extern System g_System340_141F03730;
    extern System g_VGui_1641E5740;
    extern System g_System3B8_1641E58D0;
    extern System g_System358_141738AF8;
    extern System g_System3A8_141F0ACB0;
    extern System g_System370_141F0AD10;
    extern System g_InputSystem_141878F00;
    extern System g_System350_141878DC0;
    extern System g_System2E8_141733908;
    extern System g_System3A0_14187AA40;
    extern System g_EngineAPI_141874C40;
    extern System g_Avi_141746EE0;
    extern System g_System2F0_160735450;
    extern System g_Surface_1641EE770;
    extern System* g_pCvar_14D40B300;
    extern System* g_pCvarAlias_14D40B348;
    extern System* g_pMaterialAPI_14D40B320;
    extern System* g_pSystem2F8_14D40B2F8;
    extern System* g_pStudioRender_14D40B330;
    extern System* g_pStudioAlias_14D40B2E0;
    extern System* g_pSystem310_14D40B310;
    extern System* g_pSystem388_14D40B388;
    extern System* g_pDataCache_14D40B368;
    extern System* g_pModelCache_14D40B328;
    extern System* g_pSystem338_14D40B338;
    extern System* g_pSystem318_14D40B318;
    extern System* g_pSystem340_14D40B340;
    extern System* g_pVGui_14D40B3C0;
    extern System* g_pSystem3B8_14D40B3B8;
    extern System* g_pSystem358_14D40B358;
    extern System* g_pSystem3A8_14D40B3A8;
    extern System* g_pSystem370_14D40B370;
    extern System* g_pInputSystem_14D40B380;
    extern System* g_pSystem350_14D40B350;
    extern System* g_pSystem2E8_14D40B2E8;
    extern System* g_pSystem3A0_14D40B3A0;
    extern System* g_pEngineAPI_14D40B2D8;
    extern System* g_pAvi_14D40B308;
    extern System* g_pSystem2F0_14D40B2F0;
    extern System* g_pMaterials_14D40B378;
    extern System* g_pSurface_14D40B3B0;
    extern System* g_pMatSystemSurface_14D40B360;
    extern System* g_pOptional_14D40B398;
}
}

// @decomp va=0x14044afa0 symbol=CreateAppSystems_14044AFA0 status=cleaned name=CSourceAppSystemGroup__Create subsys=engine_core
extern "C" DECOMP_NOINLINE bool CreateAppSystems_14044AFA0(Group* group)
{
    PrepareSystems_140466C00();
    CoInitialize(nullptr);
    g_pMaterialAPI_14D40B320 = &g_MaterialAPI_1635A6540;
    g_pMaterials_14D40B378 = &g_MaterialAPI_1635A6540;
    g_pSurface_14D40B3B0 = &g_Surface_1641EE770;
    g_pCvar_14D40B300 = &g_Cvar_141F0EC60;
    g_pCvarAlias_14D40B348 = &g_Cvar_141F0EC60;
    g_pMatSystemSurface_14D40B360 = &g_Surface_1641EE770;
    g_pSystem2F8_14D40B2F8 = &g_System2F8_1417320B8;
    g_pStudioRender_14D40B330 = &g_StudioRender_141F073D0;
    g_pStudioAlias_14D40B2E0 = &g_StudioRender_141F073D0;
    g_pSystem310_14D40B310 = &g_System310_14187A8A0;
    g_pSystem388_14D40B388 = &g_System310_14187A8A0;
    g_pDataCache_14D40B368 = &g_DataCache_14172FDA0;
    g_pModelCache_14D40B328 = &g_ModelCache_14172E090;
    g_pSystem338_14D40B338 = &g_System338_141738C08;
    g_pSystem318_14D40B318 = &g_System318_141F10730;
    g_pSystem340_14D40B340 = &g_System340_141F03730;
    g_pVGui_14D40B3C0 = &g_VGui_1641E5740;
    g_pSystem3B8_14D40B3B8 = &g_System3B8_1641E58D0;
    g_pSystem358_14D40B358 = &g_System358_141738AF8;
    g_pSystem3A8_14D40B3A8 = &g_System3A8_141F0ACB0;
    g_pSystem370_14D40B370 = &g_System370_141F0AD10;
    g_pInputSystem_14D40B380 = &g_InputSystem_141878F00;
    g_pSystem350_14D40B350 = &g_System350_141878DC0;
    g_pSystem2E8_14D40B2E8 = &g_System2E8_141733908;
    g_pSystem3A0_14D40B3A0 = &g_System3A0_14187AA40;
    g_pEngineAPI_14D40B2D8 = &g_EngineAPI_141874C40;
    g_pAvi_14D40B308 = &g_Avi_141746EE0;
    g_pSystem2F0_14D40B2F0 = &g_System2F0_160735450;
    if (!g_ServicesInitialized_16981D18C)
    {
        InitServices_140D38D20();
        RegisterServices_140D396D0();
        g_ServicesInitialized_16981D18C = true;
    }

    int api = 1;
    System* cmd = &g_CommandLine_141F07600;
    if (!g_CommandLineReady_167208B0D)
        cmd = nullptr;
    if (cmd->FindParm("-noshaderapi"))
        api = 2;
    System* materials = &g_MaterialAPI_1635A6540;
    materials->SetShaderAPI(api);
    g_pMaterials_14D40B378->SetShaderAPI(api);
    if (!g_pCvar_14D40B300->Connect(nullptr))
        Error_140464C60("cvar->Connect failed");
    g_pCvar_14D40B300->Init();
    g_pFileSystem_14171A598->Connect(nullptr);
    group->RegisterSystems();
    g_pFileSystem_14171A598->Init();

    if (!g_pInputSystem_14D40B380->Connect(nullptr))
        Error_140464C60("inputSystem->Connect failed");
    if (!g_pMaterials_14D40B378->Connect(nullptr))
        Error_140464C60("materials->Connect failed");
    if (!g_pModelCache_14D40B328->Connect(nullptr))
        Error_140464C60("mdlcache->Connect failed");
    if (!g_pStudioRender_14D40B330->Connect(nullptr))
        Error_140464C60("studioRender->Connect failed");
    if (!g_pAvi_14D40B308->Connect(nullptr))
        Error_140464C60("avi->Connect failed");
    if (!g_pEngineAPI_14D40B2D8->Connect(nullptr))
        Error_140464C60("engineAPI->Connect failed");
    if (!g_pDataCache_14D40B368->Connect(nullptr))
        Error_140464C60("dataCache->Connect failed");
    if (!g_pMatSystemSurface_14D40B360->Connect(nullptr))
        Error_140464C60("matSystemSurface->Connect failed");
    if (!g_pVGui_14D40B3C0->Connect(nullptr))
        Error_140464C60("vgui->Connect failed");

    g_pInputSystem_14D40B380->Init();
    g_pMaterials_14D40B378->Init();
    g_pModelCache_14D40B328->Init();
    g_pStudioRender_14D40B330->Init();
    g_pAvi_14D40B308->Init();
    g_pSystem2F0_14D40B2F0->Init();
    g_pEngineAPI_14D40B2D8->Init();
    if (g_pOptional_14D40B398)
        g_pOptional_14D40B398->Init();
    if (g_pSystem318_14D40B318)
        g_pSystem318_14D40B318->Init();
    g_pSystem310_14D40B310->Init();
    g_pMatSystemSurface_14D40B360->Init();
    g_pVGui_14D40B3C0->Init();
    FinishSystems_1402BAC80();
    PrepareSystems_140466C00();
    return true;
}
