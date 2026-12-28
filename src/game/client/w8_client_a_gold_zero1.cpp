#include "tier0/platform.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>

// ---------------------------------------------------------------------------
// Source Engine client entity straight-line math, proxy, VGUI, and render ops
// ---------------------------------------------------------------------------

struct Vec3GZ1
{
    float x, y, z;
};

struct ColorGZ1
{
    u8 r, g, b, a;
};

struct Mat3x4GZ1
{
    float m[3][4];
};

struct Ent2F7CGZ1
{
    u8      pad_00[0x2f7c];
    Vec3GZ1 m_v0; // +0x2f7c
    Vec3GZ1 m_v1; // +0x2f88
};

struct Particle44GZ1
{
    u8    pad_00[0x44];
    float x; // +0x44
    float y; // +0x48
    float z; // +0x4c
};

struct SimplePartGZ1
{
    u8    pad_00[0x38];
    float m_flLife; // +0x38
    float m_flAge;  // +0x3c
    u8    pad_40[0x03];
    u8    m_uStart; // +0x43
    u8    m_uEnd;   // +0x44
};

struct ThinkEntGZ1;
struct ThinkEntVtblGZ1
{
    u8   pad_00[0x3a0];
    void (*SetNextThink)(ThinkEntGZ1* pThis, float flTime); // +0x3a0
};
struct ThinkEntGZ1
{
    ThinkEntVtblGZ1* vtbl;
    u8               pad_08[0xa34];
    Vec3GZ1          m_vecPos; // +0xa3c
};

struct ConVarFltGZ1
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct GlobalVarsGZ1
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct ViewPortGZ1;
struct ViewPortVtblGZ1
{
    u8   pad_00[0x1f8];
    void (*GetViewport)(ViewPortGZ1* pThis, s32* pX, s32* pY, s32* pW, s32* pH); // +0x1f8
};
struct ViewPortGZ1
{
    ViewPortVtblGZ1* vtbl;
};

struct Renderable5F5GZ1;
struct Renderable5F5VtblGZ1
{
    u8       pad_00[0x10];
    Vec3GZ1* (*GetOrigin)(Renderable5F5GZ1* pThis); // +0x10
};
struct Renderable5F5GZ1
{
    Renderable5F5VtblGZ1* vtbl;
};

struct Ent5F5GZ1
{
    u8               pad_00[0x10];
    Renderable5F5GZ1 m_Rend; // +0x10
    u8               pad_18[0xa0];
    Vec3GZ1          m_vecOffset; // +0xb8
};

struct Mat771ArgGZ1
{
    s32     m_nFlags; // +0x00
    Vec3GZ1 m_v0;     // +0x04
    Vec3GZ1 m_v1;     // +0x10
};

struct IMat771SysGZ1;
struct IMat771SysVtblGZ1
{
    u8   pad_00[0x18];
    void (*Submit)(IMat771SysGZ1* pThis, const Mat771ArgGZ1* pArg); // +0x18
};
struct IMat771SysGZ1
{
    IMat771SysVtblGZ1* vtbl;
};

struct AllocSrc728GZ1
{
    u8  pad_00[0xa0];
    s32 m_nCount; // +0xa0
};

struct AllocDesc728GZ1
{
    u8    pad_00[0x14];
    u16   m_w14; // +0x14
    u8    pad_16[0x0a];
    void* m_p20; // +0x20
};

struct AllocOut728GZ1
{
    u16   m_w00; // +0x00
    u16   m_w02; // +0x02
    s32   m_n04; // +0x04
    void* m_p08; // +0x08
};

struct IMaterialGZ1;
struct IMaterialVtblGZ1
{
    u8    pad_00[0x318];
    s16   (*FindVar)(IMaterialGZ1* pThis, const char* pszName, s32 nType, bool bCreate); // +0x318
    u8    pad_320[0x40];
    float (*GetFloat)(IMaterialGZ1* pThis, u16 h);                                       // +0x360
    u8    pad_368[0x50];
    void  (*SetFloat)(IMaterialGZ1* pThis, u16 h, float v);                              // +0x3b8
    u8    pad_3c0[0x18];
    void  (*SetVec3)(IMaterialGZ1* pThis, u16 h, float x, float y, float z);             // +0x3d8
};
struct IMaterialGZ1
{
    IMaterialVtblGZ1* vtbl;
};

struct MatProxyGZ1
{
    void*         vtbl;    // +0x00
    IMaterialGZ1* m_pMat;  // +0x08
    s16           m_hVar;  // +0x10
};

struct EntOriginSrcGZ1;
struct EntOriginSrcVtblGZ1
{
    u8       pad_00[0x40];
    Vec3GZ1* (*GetOrigin)(EntOriginSrcGZ1* pThis); // +0x40
};
struct EntOriginSrcGZ1
{
    EntOriginSrcVtblGZ1* vtbl;
};

struct TEPhysPropGZ1
{
    u8      pad_00[0x18];
    Vec3GZ1 m_v18; // +0x18
    Vec3GZ1 m_v24; // +0x24
    Vec3GZ1 m_v30; // +0x30
    s32     m_n3C; // +0x3c
    s32     m_n40; // +0x40
    s32     m_n44; // +0x44
    s32     m_n48; // +0x48
};

struct ITEPhysSysGZ1;
struct ITEPhysSysVtblGZ1
{
    u8   pad_00[0x58];
    void (*Spawn)(ITEPhysSysGZ1* pThis, s32 a, s32 b, const Vec3GZ1* p0, const Vec3GZ1* p1,
                  const Vec3GZ1* p2, s32 c, s32 d); // +0x58
};
struct ITEPhysSysGZ1
{
    ITEPhysSysVtblGZ1* vtbl;
};

struct WaterLODGZ1
{
    u8    pad_00[0x9e8];
    float m_flStart; // +0x9e8
    float m_flEnd;   // +0x9ec
};

struct IWaterSysGZ1;
struct IWaterSysVtblGZ1
{
    u8   pad_00[0x98];
    void (*SetStart)(IWaterSysGZ1* pThis, float v); // +0x98
    void (*SetEnd)(IWaterSysGZ1* pThis, float v);   // +0xa0
};
struct IWaterSysGZ1
{
    IWaterSysVtblGZ1* vtbl;
};

struct IRandomGZ1;
struct IRandomVtblGZ1
{
    u8    pad_00[0x10];
    float (*RandomFloat)(IRandomGZ1* pThis, float lo, float hi); // +0x10
};
struct IRandomGZ1
{
    IRandomVtblGZ1* vtbl;
};

struct DroneGZ1
{
    u8    pad_00[0x1a34];
    float m_flRand; // +0x1a34
    u64   m_u1A38;  // +0x1a38
};

struct Rend5EEGZ1;
struct Rend5EEVtblGZ1
{
    u8   pad_00[0x80];
    void (*Fn80)(Rend5EEGZ1* pThis, s32 a, s32 b, s32 c, float d); // +0x80
};
struct Rend5EEGZ1
{
    Rend5EEVtblGZ1* vtbl;
};

struct Ent5EEGZ1
{
    u8         pad_00[0x10];
    Rend5EEGZ1 m_Rend; // +0x10
    u8         pad_18[0x948];
    void*      m_p960; // +0x960
};

struct MsgCharsGZ1;
struct MsgCharsVtblGZ1
{
    u8   pad_00[0x20];
    void (*Draw)(MsgCharsGZ1* pThis, s32 zero, s32 a, s32 b, s32 c, s32 d, void* e, void* f); // +0x20
};
struct MsgCharsGZ1
{
    MsgCharsVtblGZ1* vtbl;
};

struct VGuiWrapGZ1;
struct VGuiWrapVtblGZ1
{
    u64 (*GetVPanel)(VGuiWrapGZ1* pThis); // +0x00
};
struct VGuiWrapGZ1
{
    VGuiWrapVtblGZ1* vtbl;
};

struct CloseCaptionGZ1
{
    u8          pad_00[0x50];
    VGuiWrapGZ1 m_Wrap; // +0x50
};

struct IPanelGZ1;
struct IPanelVtblGZ1
{
    u8   pad_00[0xf8];
    void (*FnF8)(IPanelGZ1* pThis, u64 vpanel); // +0xf8
};
struct IPanelGZ1
{
    IPanelVtblGZ1* vtbl;
};

struct W71FFObjGZ1
{
    u8  pad_00[0x10];
    u16 m_w10; // +0x10
};

struct CenterLabelGZ1;
struct CenterLabelVtblGZ1
{
    u8   pad_00[0x8c8];
    void (*Fn8C8)(CenterLabelGZ1* pThis, void* a, void* b, void* c, s32 d); // +0x8c8
    void (*Fn8D0)(CenterLabelGZ1* pThis, void* d);                          // +0x8d0
    void (*Fn8D8)(CenterLabelGZ1* pThis, void* d);                          // +0x8d8
};
struct CenterLabelGZ1
{
    CenterLabelVtblGZ1* vtbl;
};

struct Rend743GZ1;
struct Rend743VtblGZ1
{
    u8    pad_00[0x58];
    void* (*GetModel)(Rend743GZ1* pThis); // +0x58
};
struct Rend743GZ1
{
    Rend743VtblGZ1* vtbl;
};

struct Ent743ArgGZ1
{
    u8         pad_00[0x10];
    Rend743GZ1 m_Rend; // +0x10
};

struct Ent743DstGZ1
{
    u8      pad_00[0xbb0];
    Vec3GZ1 m_mins; // +0xbb0
    Vec3GZ1 m_maxs; // +0xbbc
};

struct IModelInfo743GZ1;
struct IModelInfo743VtblGZ1
{
    u8   pad_00[0x40];
    void (*GetModelBounds)(IModelInfo743GZ1* pThis, void* pModel, Vec3GZ1* pMins, Vec3GZ1* pMaxs); // +0x40
    u8   pad_48[0xd0];
    bool (*Fn118)(IModelInfo743VtblGZ1* pThis, void* a, s32 b, s32 c, void* d); // unused
};
struct IModelInfo743GZ1
{
    IModelInfo743VtblGZ1* vtbl;
};

struct IModelInfo5ECGZ1;
struct IModelInfo5ECVtblGZ1
{
    u8   pad_00[0x118];
    bool (*Fn118)(IModelInfo5ECGZ1* pThis, void* a, s32 b, s32 c, void* d); // +0x118
};
struct IModelInfo5ECGZ1
{
    IModelInfo5ECVtblGZ1* vtbl;
};

struct FadeSub6F4GZ1
{
    u8    pad_00[0x204];
    float m_flAlpha; // +0x204
};

struct FadeHolder6F4GZ1
{
    u8             pad_00[0x280];
    FadeSub6F4GZ1* m_p0; // +0x280
    FadeSub6F4GZ1* m_p1; // +0x288
};

struct FadePanel6F4GZ1;
struct FadePanel6F4VtblGZ1
{
    u8   pad_00[0x210];
    void (*SetColor)(FadePanel6F4GZ1* pThis, ColorGZ1 col); // +0x210
};
struct FadePanel6F4GZ1
{
    FadePanel6F4VtblGZ1* vtbl;
    u8                   pad_08[0x2f0];
    float                m_flAlpha; // +0x2f8
    ColorGZ1             m_clr0;    // +0x2fc
    u8                   pad_300[0x10];
    ColorGZ1             m_clr1;    // +0x310
    u8                   pad_314[0x0c];
    FadeHolder6F4GZ1*    m_pHolder; // +0x320
    FadePanel6F4GZ1*     m_pChild;  // +0x328
};

struct HudMsgGZ1
{
    u8  pad_00[0x4d8];
    s32 m_hFont; // +0x4d8
};

struct ISurf728GZ1;
struct ISurf728VtblGZ1
{
    u8  pad_00[0x2c0];
    s32 (*GetFontTall)(ISurf728GZ1* pThis, s32 font);          // +0x2c0
    u8  pad_2c8[0x370];
    s32 (*GetTextWidth)(ISurf728GZ1* pThis, s32 font, void* p);// +0x638
};
struct ISurf728GZ1
{
    ISurf728VtblGZ1* vtbl;
};

struct IMatCtx75AGZ1;
struct IMatCtx75AVtblGZ1
{
    u8   pad_00[0xe0];
    void (*Push)(IMatCtx75AGZ1* pThis, s32 zero, s32 flag); // +0xe0
    void (*Pop)(IMatCtx75AGZ1* pThis);                      // +0xe8
};
struct IMatCtx75AGZ1
{
    IMatCtx75AVtblGZ1* vtbl;
};

struct DrawCall75AGZ1;
struct DrawCall75AVtblGZ1
{
    u8   pad_00[0x60];
    void (*Draw)(DrawCall75AGZ1* pThis, void* pA, s32 flags, void* pB); // +0x60
};
struct DrawCall75AGZ1
{
    DrawCall75AVtblGZ1* vtbl;
};

struct DrawArg75AGZ1
{
    DrawCall75AGZ1* m_pObj; // +0x00
    void*           m_pB;   // +0x08
};

struct IViewSys5CDGZ1;
struct IViewSys5CDVtblGZ1
{
    u8   pad_00[0xe0];
    void (*FnE0)(IViewSys5CDGZ1* pThis, s32 id, u64 vpanel); // +0xe0
    void (*FnE8)(IViewSys5CDGZ1* pThis, s32 id);             // +0xe8
};
struct IViewSys5CDGZ1
{
    IViewSys5CDVtblGZ1* vtbl;
};

struct InitObj6FAGZ1;
struct InitObj6FAVtblGZ1
{
    u8   pad_00[0x18];
    void (*Fn18)(InitObj6FAGZ1* pThis, void* pArg); // +0x18
};
struct InitObj6FAGZ1
{
    InitObj6FAVtblGZ1* vtbl;
};

struct Holder6FAGZ1
{
    u8            pad_00[0x40];
    InitObj6FAGZ1 m_Obj; // +0x40
    u8            pad_48[0x08];
    void*         m_p50; // +0x50
};

struct IMatCtx6BEGZ1;
struct IMatCtx6BEVtblGZ1
{
    u8    pad_00[0x338];
    void* (*FindMat)(IMatCtx6BEGZ1* pThis, const char* pszName, s32 b, s32 c, bool bFlag, u64 zero); // +0x338
    u8    pad_340[0xb0];
    void* (*GetCtx)(IMatCtx6BEGZ1* pThis);                                                         // +0x3f0
    u8    pad_3f8[0x110];
    void  (*Fn508)(IMatCtx6BEGZ1* pThis, s32 zero, bool bFlag);                                    // +0x508
};
struct IMatCtx6BEGZ1
{
    IMatCtx6BEVtblGZ1* vtbl;
};

struct IMatRef6BEGZ1;
struct IMatRef6BEVtblGZ1
{
    u8   pad_00[0x08];
    void (*Release)(IMatRef6BEGZ1* pThis); // +0x08
    u8   pad_10[0x50];
    void (*AddRef)(IMatRef6BEGZ1* pThis);  // +0x60
    u8   pad_68[0x118];
    void* (*Fn180)(IMatRef6BEGZ1* pThis);  // +0x180
    u8   pad_188[0x68];
    void (*Fn1F0)(IMatRef6BEGZ1* pThis, s32* pA, s32* pB, void* pC); // +0x1f0
    u8   pad_1f8[0x1f8];
    void* (*GetCtx)(IMatRef6BEGZ1* pThis); // +0x3f0
    u8   pad_3f8[0x110];
    void (*Fn508)(IMatRef6BEGZ1* pThis, s32 zero, bool bFlag); // +0x508
};
struct IMatRef6BEGZ1
{
    IMatRef6BEVtblGZ1* vtbl;
};

struct IMatSys634GZ1;
struct IMatSys634VtblGZ1
{
    u8    pad_00[0x180];
    void* (*Fn180)(IMatSys634GZ1* pThis); // +0x180
    u8    pad_188[0x68];
    void  (*Fn1F0)(IMatSys634GZ1* pThis, s32* pA, s32* pB, void* pC); // +0x1f0
};
struct IMatSys634GZ1
{
    IMatSys634VtblGZ1* vtbl;
};

struct Rend61AGZ1;
struct Rend61AVtblGZ1
{
    u8    pad_00[0x40];
    void* (*Fn40)(Rend61AGZ1* pThis); // +0x40
    void* (*Fn48)(Rend61AGZ1* pThis); // +0x48
};
struct Rend61AGZ1
{
    Rend61AVtblGZ1* vtbl;
    void*           m_p48; // placeholder
};

struct Ent61AGZ1;
struct Ent61AVtblGZ1
{
    u8    pad_00[0x40];
    void* (*Fn40)(Ent61AGZ1* pThis); // +0x40
    void* (*Fn48)(Ent61AGZ1* pThis); // +0x48
};
struct Ent61AGZ1
{
    Ent61AVtblGZ1* vtbl;
    u8             pad_08[0x40];
    void*          m_p48; // +0x48
};

struct ISys61AGZ1;
struct ISys61AVtblGZ1
{
    u8   pad_00[0xc8];
    void (*FnC8)(ISys61AGZ1* pThis, void* pArg, void* pThis2, void* p48, void* p40, void* p48b, s32 nVal); // +0xc8
};
struct ISys61AGZ1
{
    ISys61AVtblGZ1* vtbl;
};

struct Ent5ECGZ1;
struct Ent5ECVtblGZ1
{
    u8    pad_00[0x58];
    void* (*Fn58)(Ent5ECGZ1* pThis); // +0x58
    u8    pad_60[0x08];
    s32   (*Fn68)(Ent5ECGZ1* pThis); // +0x68
};
struct Ent5ECBaseGZ1;
struct Ent5ECBaseVtblGZ1
{
    u8    pad_00[0x20];
    void* (*Fn20)(Ent5ECBaseGZ1* pThis); // +0x20
};
struct Ent5ECBaseGZ1
{
    Ent5ECBaseVtblGZ1* vtbl;
};
struct Ent5ECGZ1
{
    Ent5ECVtblGZ1* vtbl;
    u8             pad_08[0xe30];
    s32            m_nE38; // +0xe38
};

extern "C"
{
    extern Mat3x4GZ1         g_Mat_7161B0;
    extern ConVarFltGZ1*     g_pThinkDelay_6DE030;
    extern GlobalVarsGZ1*    g_pGlobals_6DE030;
    extern float             g_VpX_759, g_VpY_759, g_VpW_759, g_VpH_759;
    extern s32               g_VpI0_759, g_VpI1_759, g_VpI2_759;
    extern u8                g_VpInit_759;
    extern IMat771SysGZ1     g_Mat771Sys;
    extern void*             (*g_pAlloc_7287F0)(u32 size, u8 align);
    extern ITEPhysSysGZ1     g_TEPhysSys;
    extern IWaterSysGZ1*     g_pWaterSys;
    extern IRandomGZ1        g_Random_63D;
    extern IPanelGZ1*        g_pVGuiPanel_GZ1;
    extern void              (*g_pFn71FF30_A)(u16 h, u8 flag);
    extern void              (*g_pFn71FF30_B)(W71FFObjGZ1* pObj, s32 val);
    extern IModelInfo743GZ1* g_pModelInfo_743;
    extern IModelInfo5ECGZ1* g_pModelInfo_5EC;
    extern ISurf728GZ1*      g_pSurfA_728;
    extern ISurf728GZ1*      g_pSurfB_728;
    extern IMatCtx75AGZ1*    g_pMatCtx_75A;
    extern IViewSys5CDGZ1*   g_pViewSys_5CD;
    extern s32               g_nViewId_5CD;
    extern Holder6FAGZ1*     g_pH0_6FA;
    extern Holder6FAGZ1*     g_pH1_6FA;
    extern Holder6FAGZ1*     g_pH2_6FA;
    extern IMatCtx6BEGZ1*    g_pMatSys_6BE;
    extern IMatRef6BEGZ1*    g_pMatRef_6BE;
    extern IMatSys634GZ1*    g_pMatSys_634;
    extern ISys61AGZ1*       g_pSys_61A;
    extern const char        g_szMat_6E7200[];
    extern const char        g_szMat_6E73C0[];
    extern const char        g_szMat_6BE7E0[];
}

extern "C" {

// @decomp va=0x140736ca0 symbol=CSimpleEmitter_vfunc13_W8 status=cleaned name=CSimpleEmitter::vfunc_13 subsys=client_entities
#pragma float_control(precise, on, push)
float CSimpleEmitter_vfunc13_W8(void* unused, const SimplePartGZ1* pPart)
{
    float a0 = static_cast<float>(pPart->m_uStart) / 255.0f;
    float a1 = static_cast<float>(pPart->m_uEnd) / 255.0f;
    float t = pPart->m_flAge / pPart->m_flLife;
    return (a1 - a0) * t + a0;
}
#pragma float_control(pop)

// @decomp va=0x1406de030 symbol=SetPosAndThink_6DE030 status=cleaned name=sub_1406de030 subsys=client_entities
void SetPosAndThink_6DE030(ThinkEntGZ1* pThis, const Vec3GZ1* pPos)
{
    pThis->m_vecPos.x = pPos->x;
    pThis->m_vecPos.y = pPos->y;
    pThis->m_vecPos.z = pPos->z;
    pThis->vtbl->SetNextThink(pThis, g_pThinkDelay_6DE030->m_flVal + g_pGlobals_6DE030->curtime);
}

// @decomp va=0x1406b5bc0 symbol=CNPCSentryTurret_vfunc17_W8 status=cleaned name=C_NPC_SentryTurret::vfunc_17 subsys=client_entities
float CNPCSentryTurret_vfunc17_W8(float base, float scale, float t, float dur)
{
    float u = t / dur - 1.0f;
    return ((u * u) * (u * 2.701580047607422f + 1.7015800476074219f) + 1.0f) * scale + base;
}

// @decomp va=0x1407718c0 symbol=SubmitMatArg_7718C0 status=cleaned name=sub_1407718c0 subsys=client_entities
void SubmitMatArg_7718C0(float x, float y, float z, const Vec3GZ1* pV)
{
    Mat771ArgGZ1 arg;
    arg.m_nFlags = 0;
    arg.m_v0.x = x;
    arg.m_v0.y = y;
    arg.m_v0.z = z;
    arg.m_v1.x = pV->x;
    arg.m_v1.y = pV->y;
    arg.m_v1.z = pV->z;
    g_Mat771Sys.vtbl->Submit(&g_Mat771Sys, &arg);
}

// @decomp va=0x1407287f0 symbol=AllocEntry_7287F0 status=cleaned name=sub_1407287f0 subsys=client_entities
AllocOut728GZ1* AllocEntry_7287F0(AllocSrc728GZ1* pThis, AllocDesc728GZ1* pDesc)
{
    AllocOut728GZ1* p = static_cast<AllocOut728GZ1*>(g_pAlloc_7287F0(static_cast<u32>(pThis->m_nCount) * 0x30u + 0x10u, 0x20));
    p->m_w00 = pDesc->m_w14;
    p->m_w02 = static_cast<u16>(pThis->m_nCount);
    p->m_n04 = -1;
    p->m_p08 = pDesc->m_p20;
    return p;
}

// @decomp va=0x1406e7400 symbol=CEp1IntroVortRefractMatProxy_vfunc6_W8 status=cleaned name=CEp1IntroVortRefractMaterialProxy::vfunc_6 subsys=client_entities
void CEp1IntroVortRefractMatProxy_vfunc6_W8(MatProxyGZ1* pThis)
{
    float v = pThis->m_pMat->vtbl->GetFloat(pThis->m_pMat, static_cast<u16>(pThis->m_hVar));
    float d = 1.0f - v;
    float s = (1.0f - (d * d) * (d * d)) * 0.25f;
    pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, static_cast<u16>(pThis->m_hVar), s);
}

// @decomp va=0x1406d6d30 symbol=CTEPhysicsProp_vfunc9_W8 status=cleaned name=C_TEPhysicsProp::vfunc_9 subsys=client_entities
void CTEPhysicsProp_vfunc9_W8(TEPhysPropGZ1* pThis)
{
    g_TEPhysSys.vtbl->Spawn(&g_TEPhysSys, pThis->m_n3C, pThis->m_n40, &pThis->m_v18, &pThis->m_v24, &pThis->m_v30, pThis->m_n44, pThis->m_n48);
}

// @decomp va=0x1406e5470 symbol=CWaterLODControl_vfunc7_W8 status=cleaned name=C_WaterLODControl::vfunc_7 subsys=client_entities
void CWaterLODControl_vfunc7_W8(WaterLODGZ1* pThis)
{
    g_pWaterSys->vtbl->SetStart(g_pWaterSys, pThis->m_flStart);
    g_pWaterSys->vtbl->SetEnd(g_pWaterSys, pThis->m_flEnd);
}

// @decomp va=0x14063dfe0 symbol=CNPCDrone_vfunc22_W8 status=cleaned name=C_NPC_Drone::vfunc_22 subsys=client_entities
void CNPCDrone_vfunc22_W8(DroneGZ1* pThis)
{
    pThis->m_u1A38 = 0;
    pThis->m_flRand = g_Random_63D.vtbl->RandomFloat(&g_Random_63D, 0.0f, 1.0f);
}

// @decomp va=0x1406e7200 symbol=CEntityOriginMatProxy_vfunc0_W8 status=cleaned name=CEntityOriginMaterialProxy::vfunc_0 subsys=client_entities
bool CEntityOriginMatProxy_vfunc0_W8(MatProxyGZ1* pThis, IMaterialGZ1* pMat)
{
    pThis->m_pMat = pMat;
    pThis->m_hVar = pMat->vtbl->FindVar(pMat, g_szMat_6E7200, 3, false);
    return pThis->m_hVar != -1;
}

// @decomp va=0x1406e73c0 symbol=CEp1IntroVortRefractMatProxy_vfunc0_W8 status=cleaned name=CEp1IntroVortRefractMaterialProxy::vfunc_0 subsys=client_entities
bool CEp1IntroVortRefractMatProxy_vfunc0_W8(MatProxyGZ1* pThis, IMaterialGZ1* pMat)
{
    pThis->m_pMat = pMat;
    pThis->m_hVar = pMat->vtbl->FindVar(pMat, g_szMat_6E73C0, 1, false);
    return pThis->m_hVar != -1;
}

// @decomp va=0x1406f4ef0 symbol=CHudCloseCaption_vfunc8_W8 status=cleaned name=CHudCloseCaption::vfunc_8 subsys=client_entities
void CHudCloseCaption_vfunc8_W8(CloseCaptionGZ1* pThis)
{
    IPanelGZ1* p = g_pVGuiPanel_GZ1;
    p->vtbl->FnF8(p, pThis->m_Wrap.vtbl->GetVPanel(&pThis->m_Wrap));
}

// @decomp va=0x14071ff30 symbol=CallPair_71FF30 status=cleaned name=sub_14071ff30 subsys=client_entities
void CallPair_71FF30(u8 flag, W71FFObjGZ1* pObj, s32 val)
{
    g_pFn71FF30_A(pObj->m_w10, flag);
    g_pFn71FF30_B(pObj, val);
}

// @decomp va=0x140749310 symbol=CCenterStringLabel_vfunc285_W8 status=cleaned name=CCenterStringLabel::vfunc_285 subsys=client_entities
void CCenterStringLabel_vfunc285_W8(CenterLabelGZ1* pThis, void* a, void* b, void* c, s32 d, void* e)
{
    pThis->vtbl->Fn8C8(pThis, a, b, c, d);
    pThis->vtbl->Fn8D8(pThis, e);
}

// @decomp va=0x140749350 symbol=CCenterStringLabel_vfunc284_W8 status=cleaned name=CCenterStringLabel::vfunc_284 subsys=client_entities
void CCenterStringLabel_vfunc284_W8(CenterLabelGZ1* pThis, void* a, void* b, void* c, s32 d, void* e)
{
    pThis->vtbl->Fn8C8(pThis, a, b, c, d);
    pThis->vtbl->Fn8D0(pThis, e);
}

// @decomp va=0x1406f4390 symbol=SetFadeAlpha_6F4390 status=cleaned name=sub_1406f4390 subsys=client_entities
void SetFadeAlpha_6F4390(FadePanel6F4GZ1* pThis, float flAlpha)
{
    float a255 = static_cast<float>(static_cast<s32>(flAlpha * 255.0f));
    pThis->m_pHolder->m_p0->m_flAlpha = a255;
    pThis->m_pHolder->m_p1->m_flAlpha = a255;
    ColorGZ1 c0 = pThis->m_clr0;
    ColorGZ1 c1 = pThis->m_clr1;
    c0.a = static_cast<u8>(static_cast<s32>(static_cast<float>(c0.a) * flAlpha));
    c1.a = static_cast<u8>(static_cast<s32>(static_cast<float>(c1.a) * flAlpha));
    pThis->vtbl->SetColor(pThis, c0);
    pThis->m_pChild->vtbl->SetColor(pThis->m_pChild, c1);
    pThis->m_flAlpha = flAlpha;
}

// @decomp va=0x14075a340 symbol=DrawWithPushPop_75A340 status=cleaned name=sub_14075a340 subsys=client_entities
void DrawWithPushPop_75A340(void* pA, DrawArg75AGZ1* pArg)
{
    g_pMatCtx_75A->vtbl->Push(g_pMatCtx_75A, 0, 7);
    pArg->m_pObj->vtbl->Draw(pArg->m_pObj, pA, 0x10000205, pArg->m_pB);
    g_pMatCtx_75A->vtbl->Pop(g_pMatCtx_75A);
}

// @decomp va=0x1406faba0 symbol=InitTriple_6FABA0 status=cleaned name=sub_1406faba0 subsys=client_entities
void InitTriple_6FABA0()
{
    g_pH0_6FA->m_Obj.vtbl->Fn18(&g_pH0_6FA->m_Obj, g_pH0_6FA->m_p50);
    g_pH1_6FA->m_Obj.vtbl->Fn18(&g_pH1_6FA->m_Obj, g_pH1_6FA->m_p50);
    g_pH2_6FA->m_Obj.vtbl->Fn18(&g_pH2_6FA->m_Obj, g_pH2_6FA->m_p50);
}

// @decomp va=0x1406be7e0 symbol=CRopeInitializer_vfunc1_W8 status=cleaned name=CRopeInitializer::vfunc_1 subsys=client_entities
bool CRopeInitializer_vfunc1_W8()
{
    g_pMatRef_6BE = static_cast<IMatRef6BEGZ1*>(g_pMatSys_6BE->vtbl->FindMat(g_pMatSys_6BE, g_szMat_6BE7E0, 0, 10, true, 0));
    g_pMatRef_6BE->vtbl->AddRef(g_pMatRef_6BE);
    return true;
}

// @decomp va=0x1406e7310 symbol=CEntityOriginAlyxMatProxy_vfunc6_W8 status=cleaned name=CEntityOriginAlyxMaterialProxy::vfunc_6 subsys=client_entities
void CEntityOriginAlyxMatProxy_vfunc6_W8(MatProxyGZ1* pThis, EntOriginSrcGZ1* pEnt)
{
    Vec3GZ1* pOrg = pEnt->vtbl->GetOrigin(pEnt);
    pThis->m_pMat->vtbl->SetVec3(pThis->m_pMat, static_cast<u16>(pThis->m_hVar), pOrg->x - 15.0f, pOrg->y, pOrg->z);
}

// @decomp va=0x1406e7240 symbol=CEntityOriginMatProxy_vfunc6_W8 status=cleaned name=CEntityOriginMaterialProxy::vfunc_6 subsys=client_entities
void CEntityOriginMatProxy_vfunc6_W8(MatProxyGZ1* pThis, EntOriginSrcGZ1* pEnt)
{
    Vec3GZ1* pOrg = pEnt->vtbl->GetOrigin(pEnt);
    pThis->m_pMat->vtbl->SetVec3(pThis->m_pMat, static_cast<u16>(pThis->m_hVar), pOrg->x, pOrg->y, pOrg->z);
}

// @decomp va=0x14061a770 symbol=CallSysC8_61A770 status=cleaned name=shared_vfunc_61a770 subsys=client_entities
s32 CallSysC8_61A770(Ent61AGZ1* pThis, void* pArg, s32 nVal)
{
    g_pSys_61A->vtbl->FnC8(g_pSys_61A, pArg, pThis, pThis->m_p48, pThis->vtbl->Fn40(pThis), pThis->vtbl->Fn48(pThis), nVal);
    return 1;
}

} // extern "C"
