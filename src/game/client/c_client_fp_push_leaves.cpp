// Client entity leaf functions using scoped float_control(precise, on).
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>

// ===========================================================================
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

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity projection, bounds, particle, shadow, and input ops
// ---------------------------------------------------------------------------

struct Vec3GZ2
{
    float x, y, z;
};

struct Mat4x4GZ2
{
    float m[4][4];
};

struct Mat3x4GZ2
{
    float m[3][4];
};

struct GlobalVarsGZ2
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct ConVarFltGZ2
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct PartBoundsGZ2
{
    u8      pad_00[0x44];
    Vec3GZ2 m_origin; // +0x44
    u8      pad_50[0x104];
    u8      m_bValid; // +0x154
    u8      pad_155[0x03];
    Vec3GZ2 m_mins;   // +0x158
    Vec3GZ2 m_maxs;   // +0x164
};

struct Interp623GZ2
{
    u8  pad_00[0x8d8];
    u16 m_hSlots[1]; // +0x8d8
};

struct SlotPool623GZ2
{
    volatile s32 m_nCount;     // +0x00
    volatile s32 m_nGen;       // +0x04
    void*        m_pEnts[32768]; // +0x08
};

struct InputCmdBufGZ2
{
    u8    pad_00[0xf8];
    s32*  m_pCmds; // +0xf8
};

struct InputGZ2
{
    u8 m_pad[0xe30];
};

struct PartSys211OwnerGZ2
{
    u8    pad_00[0x1a0];
    float m_flLifetime; // +0x1a0
};

struct PartSys211DataGZ2
{
    u8                  pad_00[0x70];
    float               m_flMaxEnd; // +0x70
    float               m_flStart;  // +0x74
    u8                  pad_78[0x20];
    PartSys211OwnerGZ2* m_pOwner;   // +0x98
};

struct PartSys211GZ2
{
    u8               pad_00[0xab8];
    PartSys211DataGZ2* m_pData; // +0xab8
};

struct PartTime211GZ2
{
    u8    pad_00[0x250];
    float m_flCurTime; // +0x250
};

struct ShadowMgrGZ2
{
    u8  pad_00[0x1d0];
    u8* m_pEntries; // +0x1d0
};

struct ShadowEntryGZ2
{
    u8  pad_00[0x0c];
    u32 m_nFlags;    // +0x0c
    u8  pad_10[0x130];
};

struct DissolvePhysGZ2;
struct DissolvePhysVtblGZ2
{
    u8   pad_00[0x148];
    void (*GetVel)(DissolvePhysGZ2* pThis, Vec3GZ2* pLin, Vec3GZ2* pAng); // +0x148
};
struct DissolvePhysGZ2
{
    DissolvePhysVtblGZ2* vtbl;
};

struct ScaleBlock61BGZ2
{
    u8    pad_00[0x04];
    float m_flOut[3];  // +0x04
    u8    pad_10[0x38];
    s32   m_nBase[3];  // +0x48
    float m_flOff[3];  // +0x54
};

struct Ent61BBaseGZ2;
struct Ent61BBaseVtblGZ2
{
    u8   pad_00[0x4b0];
    bool (*IsActive)(Ent61BBaseGZ2* pThis); // +0x4b0
};
struct Ent61BBaseGZ2
{
    Ent61BBaseVtblGZ2* vtbl;
};

struct Ent61BGZ2
{
    u8               pad_00[0xc8];
    ScaleBlock61BGZ2* m_pB;    // +0xc8
    ScaleBlock61BGZ2* m_pA;    // +0xd0
    u8               pad_d8[0x2c8];
    s32              m_nScale; // +0x3a0
};

struct BreakSrc638GZ2;
struct BreakSrc638VtblGZ2
{
    u8   pad_00[0x4b8];
    bool (*Fn4B8)(BreakSrc638GZ2* pThis); // +0x4b8
};
struct BreakSrc638GZ2
{
    BreakSrc638VtblGZ2* vtbl;
};

struct BreakDst638GZ2
{
    u8    pad_00[0xa50];
    float m_flNextTime; // +0xa50
};

struct HashReg617GZ2;
struct HashReg617VtblGZ2
{
    s32 (*Register)(HashReg617GZ2* pThis, void* pEnt); // +0x00
};
struct HashReg617GZ2
{
    HashReg617VtblGZ2* vtbl;
};

struct Ent617GZ2
{
    u8  pad_00[0x7ac];
    s32 m_nRegId; // +0x7ac
};

struct IModelInfo619GZ2;
struct IModelInfo619VtblGZ2
{
    u8  pad_00[0x60];
    s32 (*GetModelType)(IModelInfo619GZ2* pThis, void* pModel); // +0x60
};
struct IModelInfo619GZ2
{
    IModelInfo619VtblGZ2* vtbl;
};

struct Ent619GZ2
{
    u8    pad_00[0x48];
    void* m_pModel; // +0x48
    u8    pad_50[0x39c];
    u8    m_nFlags; // +0x3ec
};

struct Rend5EEGZ2;
struct Rend5EEVtblGZ2
{
    u8   pad_00[0xe0];
    bool (*GetMat)(Rend5EEGZ2* pThis, s32 idx, Mat3x4GZ2* pOut); // +0xe0
};
struct Rend5EEGZ2
{
    Rend5EEVtblGZ2* vtbl;
};

struct Ent5EEGZ2;
struct Ent5EEVtblGZ2
{
    u8       pad_00[0x40];
    Vec3GZ2* (*GetOrigin)(Ent5EEGZ2* pThis); // +0x40
};
struct Ent5EEGZ2
{
    Ent5EEVtblGZ2* vtbl;
    u8             pad_08[0x08];
    Rend5EEGZ2     m_Rend; // +0x10
};

struct Ent772SubGZ2
{
    u8    pad_00[0x2220];
    void* m_p2220; // +0x2220
};

struct Ent772GZ2;
struct Ent772VtblGZ2
{
    u8            pad_00[0x550];
    Ent772SubGZ2* (*GetSub)(Ent772GZ2* pThis); // +0x550
};
struct Ent772GZ2
{
    Ent772VtblGZ2* vtbl;
};

struct ISurf772GZ2;
struct ISurf772VtblGZ2
{
    u8   pad_00[0x338];
    void (*PlaySound)(ISurf772GZ2* pThis, const char* pszName); // +0x338
};
struct ISurf772GZ2
{
    ISurf772VtblGZ2* vtbl;
};

struct IGamemode772GZ2;
struct IGamemode772VtblGZ2
{
    u8   pad_00[0x5e8];
    void (*Fn5E8)(IGamemode772GZ2* pThis, void* pArg); // +0x5e8
};
struct IGamemode772GZ2
{
    IGamemode772VtblGZ2* vtbl;
};

struct IPanelOwner5CDGZ2;
struct IPanelOwner5CDVtblGZ2
{
    void* (*GetPanel)(IPanelOwner5CDGZ2* pThis); // +0x00
};
struct IPanelOwner5CDGZ2
{
    IPanelOwner5CDVtblGZ2* vtbl;
};

struct Panel5CDGZ2;
struct Panel5CDVtblGZ2
{
    u8   pad_00[0x130];
    void (*SetVisible)(Panel5CDGZ2* pThis, bool bVis); // +0x130
    u8   pad_138[0x48];
    void (*SetEnabled)(Panel5CDGZ2* pThis, bool bEn);  // +0x180
};
struct Panel5CDGZ2
{
    Panel5CDVtblGZ2* vtbl;
};

struct ClientMode5CDGZ2
{
    u8           pad_00[0x10];
    Panel5CDGZ2* m_pPanel; // +0x10
};

struct LinkPageList6E6GZ2
{
    u8  pad_00[0xa94];
    s32 m_nSlots[64]; // +0xa94
    s32 m_nCount;     // +0xb94
};

struct LinkPage6E6GZ2;
struct LinkPage6E6VtblGZ2
{
    u8   pad_00[0x20];
    void (*Fn20)(LinkPage6E6GZ2* pThis, s32 zero); // +0x20
};
struct LinkPage6E6GZ2
{
    LinkPage6E6VtblGZ2* vtbl;
    u8                  pad_08[0x9e0];
    s32                 m_nIdx; // +0x9e8
};

struct LinkPageBase6E6GZ2
{
    u8  pad_00[0x08];
    s32 m_nHandle; // +0x08
};

extern "C"
{
    extern float               g_flMinEps_6C3;
    extern Vec3GZ2             g_vecZero_735;
    extern SlotPool623GZ2      g_SlotPools_623[];
    extern u8                  g_EntState_5C8[];
    extern volatile s32        g_nDirtyCount_5C8;
    extern PartTime211GZ2*     g_pPartTime_643;
    extern ConVarFltGZ2*       g_pGravity_632;
    extern GlobalVarsGZ2*      g_pGlobals_GZ2;
    extern HashReg617GZ2       g_HashReg_617;
    extern IModelInfo619GZ2*   g_pModelInfo_619;
    extern ISurf772GZ2*        g_pSurf_772;
    extern IGamemode772GZ2*    g_pGame_772;
    extern const char          g_szSound_772[];
    extern IPanelOwner5CDGZ2*  g_pPanelOwner_5CD;
    extern LinkPageList6E6GZ2* g_pLinkList_6E6;
}

extern "C" {


// @decomp va=0x140623950 symbol=RemoveFromSlotPool_623950 status=cleaned name=sub_140623950 subsys=client_entities
void RemoveFromSlotPool_623950(Interp623GZ2* pThis, s32 poolIdx)
{
    u16 h = pThis->m_hSlots[poolIdx];
    if (h == 0xffff)
        return;
    g_SlotPools_623[poolIdx].m_pEnts[h] = nullptr;
    _InterlockedIncrement(reinterpret_cast<volatile long*>(&g_SlotPools_623[poolIdx].m_nGen));
    pThis->m_hSlots[poolIdx] = 0xffff;
}

// @decomp va=0x1405cffd0 symbol=CClientShadowMgr_vfunc14_W8 status=cleaned name=CClientShadowMgr::vfunc_14 subsys=client_entities
void CClientShadowMgr_vfunc14_W8(ShadowMgrGZ2* pThis, u16 h, s32 mode)
{
    ShadowEntryGZ2* pE = reinterpret_cast<ShadowEntryGZ2*>(pThis->m_pEntries + static_cast<u64>(h) * 0x140);
    if (mode != 0)
    {
        pE->m_nFlags |= 0x10u;
        u32 f = pE->m_nFlags;
        if (mode == 2)
            pE->m_nFlags = f | 0x30u;
        else
            pE->m_nFlags = f & ~0x20u;
    }
    else
    {
        pE->m_nFlags &= ~0x20u;
        pE->m_nFlags &= ~0x10u;
    }
}

// @decomp va=0x14061b790 symbol=UpdateScalePair_61B790 status=cleaned name=shared_vfunc_61b790 subsys=client_entities
void UpdateScalePair_61B790(Ent61BGZ2* pThis)
{
    Ent61BBaseGZ2* pBase = reinterpret_cast<Ent61BBaseGZ2*>(reinterpret_cast<u8*>(pThis) - 0x18);
    if (!pBase->vtbl->IsActive(pBase))
        return;
    ScaleBlock61BGZ2* pA = pThis->m_pA;
    s32 s = pThis->m_nScale;
    pA->m_flOut[0] = static_cast<float>(pA->m_nBase[0] * s - 0x10000) + pA->m_flOff[0];
    pA->m_flOut[1] = static_cast<float>(pA->m_nBase[1] * s - 0x10000) + pA->m_flOff[1];
    pA->m_flOut[2] = static_cast<float>(pA->m_nBase[2] * s - 0x10000) + pA->m_flOff[2];
    ScaleBlock61BGZ2* pB = pThis->m_pB;
    pB->m_flOut[0] = static_cast<float>(pB->m_nBase[0] * s - 0x10000) + pB->m_flOff[0];
    pB->m_flOut[1] = static_cast<float>(pB->m_nBase[1] * s - 0x10000) + pB->m_flOff[1];
    pB->m_flOut[2] = static_cast<float>(pB->m_nBase[2] * s - 0x10000) + pB->m_flOff[2];
}

// @decomp va=0x140638400 symbol=CBreakableSurface_vfunc142_W8 status=cleaned name=C_BreakableSurface::vfunc_142 subsys=client_entities
void CBreakableSurface_vfunc142_W8(BreakDst638GZ2* pThis, BreakSrc638GZ2* pSrc)
{
    if (!pSrc->vtbl->Fn4B8(pSrc))
        pThis->m_flNextTime = g_pGlobals_GZ2->curtime + 1000.0f;
}

// @decomp va=0x140619e90 symbol=CheckModelType_619E90 status=cleaned name=shared_vfunc_619e90 subsys=client_entities
bool CheckModelType_619E90(const Ent619GZ2* pThis)
{
    if ((pThis->m_nFlags & 0x30) != 0)
        return false;
    s32 t = g_pModelInfo_619->vtbl->GetModelType(g_pModelInfo_619, pThis->m_pModel);
    return (t == 1 || t == 3);
}

// @decomp va=0x140772770 symbol=PlaySubSound_772770 status=cleaned name=sub_140772770 subsys=client_entities
void PlaySubSound_772770(Ent772GZ2* pEnt)
{
    Ent772SubGZ2* pSub = (!pEnt) ? nullptr : pEnt->vtbl->GetSub(pEnt);
    g_pSurf_772->vtbl->PlaySound(g_pSurf_772, g_szSound_772);
    g_pGame_772->vtbl->Fn5E8(g_pGame_772, pSub->m_p2220);
}

// @decomp va=0x1405cdb00 symbol=ClientModeFullscreen_vfunc7_W8 status=cleaned name=ClientModeFullscreen::vfunc_7 subsys=client_entities
void ClientModeFullscreen_vfunc7_W8(ClientMode5CDGZ2* pThis)
{
    if (g_pPanelOwner_5CD->vtbl->GetPanel(g_pPanelOwner_5CD))
        pThis->m_pPanel->vtbl->SetEnabled(pThis->m_pPanel, false);
    pThis->m_pPanel->vtbl->SetVisible(pThis->m_pPanel, false);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client straight-line view, proxy, math, and entity routines
// ---------------------------------------------------------------------------

struct GlobalVars_LZ8
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct ConVarFlt_LZ8
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct IUniformRandom_LZ8;
struct IUniformRandomVtbl_LZ8
{
    u8    pad_00[0x10];
    float (*RandomFloat)(IUniformRandom_LZ8* pThis, float flMin, float flMax); // +0x10
};
struct IUniformRandom_LZ8
{
    IUniformRandomVtbl_LZ8* vtbl;
};

struct IViewRenderMat_LZ8;
struct IViewRenderMatVtbl_LZ8
{
    u8    pad_00[0x3f0];
    void* (*GetCtx)(IViewRenderMat_LZ8* pThis); // +0x3f0
};
struct IViewRenderMat_LZ8
{
    IViewRenderMatVtbl_LZ8* vtbl;
};

struct ViewCtx29_LZ8;
struct ViewCtx29Vtbl_LZ8
{
    u8   pad_00[0x08];
    void (*Release)(ViewCtx29_LZ8* pThis); // +0x08
    u8   pad_10[0xc0];
    void (*FnD0)(ViewCtx29_LZ8* pThis, bool a, bool b, bool c); // +0xd0
    u8   pad_d8[0x18];
    void (*FnF0)(ViewCtx29_LZ8* pThis, float v); // +0xf0
    u8   pad_f8[0x270];
    void (*Fn368)(ViewCtx29_LZ8* pThis, float a, float b, float c, float d); // +0x368
};
struct ViewCtx29_LZ8
{
    ViewCtx29Vtbl_LZ8* vtbl;
};

struct LightSpec_LZ8
{
    u32   pad_00;
    float m_f04;
    float m_f08;
    float m_f0C;
    float m_f10;
    float m_f14;
    s32   m_n18;
    s32   m_n1C;
    s32   m_n20;
    s32   m_n24;
    float m_f28;
    u8    pad_2c[0x05];
    u8    m_b31;
    u8    m_b32;
    u8    m_b33;
    u8    pad_34;
    u8    m_b35;
    u8    m_b36;
    u8    m_b37;
    u8    pad_38[0x20];
    s32   m_n58;
    s32   m_n5C;
    s32   m_n60;
};

struct LightOut_LZ8
{
    u64   pad_00;
    float m_f08;
    float m_f0C;
    float m_f10;
    float m_f14;
    float m_c18[3];
    s32   m_n24;
    float m_c28[3];
    s32   m_n34;
    s32   m_n38;
    s32   m_n3C;
    s32   m_n40;
    float m_f44;
    s32   m_n48;
    s32   m_n4C;
};

struct CenterLabel_LZ8
{
    u8    pad_00[0x320];
    float m_flDie; // +0x320
};

struct EnvWind_LZ8;
struct EnvWindVtbl_LZ8
{
    u8   pad_00[0x3a0];
    void (*SetNextThink)(EnvWind_LZ8* pThis, float t); // +0x3a0
};
struct EnvWind_LZ8
{
    EnvWindVtbl_LZ8* vtbl;
};

struct ViewEffects_LZ8
{
    u8 pad_00[0x08];
    u8 m_bFlag; // +0x08
};

struct Quat4_LZ8
{
    __m128 m[4];
};

struct Obj5D7_LZ8
{
    __m128 m[4];
};

struct Box5CB_LZ8
{
    float mins[4];
};

struct Obj5CB_LZ8
{
    u8    pad_00[0x12ad68];
    float m_x;  // +0x12ad68
    float m_y;  // +0x12ad6c
    float m_dx; // +0x12ad70
    float m_dy; // +0x12ad74
};

struct Vec3_LZ8
{
    float x, y, z;
};

struct Ent639_LZ8
{
    u8 pad_00[0x08];
};

struct Ent61A6_LZ8
{
    u8    pad_00[0x870];
    float m_Mat[12]; // +0x870
};

struct Proxy708_LZ8
{
    u8 pad_00[0x20];
    u8 m_A[0x18]; // +0x20
    u8 m_B[0x18]; // +0x38
};

struct RegEntry_LZ8
{
    u8* m_pBuf; // +0x00
    u8  pad_08[0x08];
    u32 m_nOff; // +0x10
};

struct ClientSlot5C0_LZ8
{
    u64 m_q00;
    u64 m_q08;
    u32 m_d10;
    u64 m_q14;
    u32 m_d1C;
    u64 m_q20;
    u64 m_q28;
    u8  pad_30[0x10];
};

extern "C"
{
    extern GlobalVars_LZ8*     g_pGlobals_LZ8;
    extern ConVarFlt_LZ8*      g_pCv_7492;
    extern ConVarFlt_LZ8*      g_pCv_75D;
    extern IUniformRandom_LZ8* g_pRand_708;
    extern IViewRenderMat_LZ8* g_pMatSys_75D;

    void ViewPrep_75AE80(void* pCtx, void* pA, s32 zero, void* pB);
    void ViewDraw_75EBE0(void* pCtx, void* pThis, void* pA, s32 zero);
    void ConvertColor_75D2C0(u8 r, u8 g, u8 b, float scale, float* pOut);

    float EvalProxy_6E76A0(void* pArg);
    void  StoreProxy_6E7A50(void* pThis, float v);

    void HudReg_8ACA20(void* pThis, const char* pszName, void* pFn);
    extern const char g_szVE_A[];
    extern const char g_szVE_B[];
    void VEHandlerA_76ED20();
    void VEHandlerB_76F1A0();

    void BreakFnA_63A460(void* pThis, void* pArg);
    void BreakFnB_639A20(void* pThis, void* pArg);

    void LabelClear_4AB7F0(void* pThis, void* unused, s32 zero);
    float WindUpdate_8023D0(void* pSub, float curtime);
    void EntCalc_61F810(void* pBase);

    s32 GetClientSlot_45CDF0();
    extern ClientSlot5C0_LZ8 g_Slots_5C0[];
    extern u32               g_nSlotTag_5C0;

    void Sub6EA_7F9D20(void* pA, void* pB, s32 c);
    extern double g_dVal_6EA;
    extern u32    g_nVal_6EA;

    RegEntry_LZ8* RegSlot_3DE660(void* pFn, s32 sz, s32 flag);
    void RegTarget_649D10();
    extern volatile s32 g_nRegOff_649;
    extern volatile s64 g_nRegSum_649;

    void Sub649_1055BF0(void* pA, void* pB, void* pC, s32 d, void* pE, void* pF);
    extern void* g_pSys_649;
    extern float g_fHalf_5CB[4];
    extern float g_fNegHalf_5CB[4];
    extern u32   g_uAbsMask_5CB[4];
    extern float g_fZero_5CB[4];
    extern float g_fOne_5D7[4];
    extern float g_fHalf_5D7[4];
    extern float g_fEps_5D7[4];
}

extern "C" {

// @decomp va=0x140631340 symbol=CEnvWind_vfunc2_W8 status=cleaned name=C_EnvWind::vfunc_2 subsys=client_entities
void CEnvWind_vfunc2_W8(u8* pThis)
{
    float next = WindUpdate_8023D0(pThis + 0x9e0, g_pGlobals_LZ8->curtime);
    EnvWind_LZ8* pEnt = reinterpret_cast<EnvWind_LZ8*>(pThis - 0x20);
    pEnt->vtbl->SetNextThink(pEnt, next);
}

// @decomp va=0x14061a6c0 symbol=CopyMat12_61A6C0 status=cleaned name=shared_vfunc_61a6c0 subsys=client_entities
bool CopyMat12_61A6C0(u8* pThis, void* unused, __m128* pOut)
{
    u8* pBase = pThis - 0x10;
    EntCalc_61F810(pBase);
    pOut[0] = _mm_loadu_ps(reinterpret_cast<const float*>(pBase + 0x870));
    pOut[1] = _mm_loadu_ps(reinterpret_cast<const float*>(pBase + 0x880));
    pOut[2] = _mm_loadu_ps(reinterpret_cast<const float*>(pBase + 0x890));
    return true;
}

// @decomp va=0x1406b59f0 symbol=CNPCSentryTurret_vfunc11_W8 status=cleaned name=C_NPC_SentryTurret::vfunc_11 subsys=client_entities
#pragma float_control(precise, on, push)
float CNPCSentryTurret_vfunc11_W8(float base, float scale, float t, float dur)
{
    float u = (t / dur) - 1.0f;
    return sqrtf(1.0f - u * u) * scale + base;
}
#pragma float_control(pop)

// @decomp va=0x140708500 symbol=CLinearRampProxy_vfunc1_W8 status=cleaned name=CLinearRampProxy::vfunc_1 subsys=client_entities
void CLinearRampProxy_vfunc1_W8(Proxy708_LZ8* pThis)
{
    float rate = EvalProxy_6E76A0(pThis->m_A) * g_pGlobals_LZ8->curtime;
    float val = EvalProxy_6E76A0(pThis->m_B) + rate;
    StoreProxy_6E7A50(pThis, val);
}

// @decomp va=0x1406399e0 symbol=CBreakableSurface_vfunc0_W8 status=cleaned name=C_BreakableSurface::vfunc_0 subsys=client_entities
bool CBreakableSurface_vfunc0_W8(u8* pThis, void* unused, void* pArg)
{
    u8* pBase = pThis - 0xa00;
    BreakFnA_63A460(pBase, pArg);
    BreakFnB_639A20(pBase, pArg);
    return false;
}

// @decomp va=0x14075e530 symbol=FillLightOut_75E530 status=cleaned name=sub_14075e530 subsys=client_entities
void FillLightOut_75E530(LightOut_LZ8* pOut, const LightSpec_LZ8* pIn, float bias, float scale)
{
    pOut->m_f08 = scale * pIn->m_f04 + bias;
    pOut->m_f0C = scale * pIn->m_f08 + bias;
    pOut->m_f10 = scale * pIn->m_f0C;
    pOut->m_f14 = scale * pIn->m_f10;
    pOut->m_f44 = scale * pIn->m_f14;
    pOut->m_n48 = pIn->m_n18;
    pOut->m_n4C = pIn->m_n1C;
    ConvertColor_75D2C0(pIn->m_b31, pIn->m_b32, pIn->m_b33, pIn->m_f28, pOut->m_c18);
    pOut->m_n24 = pIn->m_n20;
    ConvertColor_75D2C0(pIn->m_b35, pIn->m_b36, pIn->m_b37, pIn->m_f28, pOut->m_c28);
    pOut->m_n34 = pIn->m_n24;
    pOut->m_n38 = pIn->m_n58;
    pOut->m_n3C = pIn->m_n5C;
    pOut->m_n40 = pIn->m_n60;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client rendering, particle bounds, and material proxy helpers
// ---------------------------------------------------------------------------

struct Vec3P1W8
{
    float x, y, z;
};

struct Mat4x4P1W8
{
    float m[4][4];
};

struct Mat3x4P1W8
{
    float m[3][4];
};

struct ITestVtblP1W8
{
    u8  pad_00[0xb8];
    s32 (*IsEnabled)(void* pThis); // +0xb8
};

struct ITestObjP1W8
{
    ITestVtblP1W8* vtbl;
};

struct IMatRenderP1W8;
struct IMatRenderVtblP1W8
{
    u8     pad_00[0x80];
    void* (*GetMatrix)(void* pThis, s32 idx); // +0x80
};

struct IMatRenderP1W8
{
    IMatRenderVtblP1W8* vtbl;
};

struct CViewSetupP1W8
{
    u8         pad_00[0xc0];
    Mat4x4P1W8 m_matC0;     // +0xc0
    u8         pad_100[0xa8];
    s32        m_nWidth;    // +0x1a8
    s32        m_nHeight;   // +0x1ac
};

struct CViewRenderP1W8
{
    u8         pad_00[0x1b0];
    s32        m_nFlag1B0;      // +0x1b0
    u8         pad_1b4[0x14278c];
    void*      m_pActive142940; // +0x142940
    u8         pad_142948[0x66a08];
    Mat4x4P1W8 m_mat1A9350;     // +0x1a9350
    Mat4x4P1W8 m_mat1A9390;     // +0x1a9390
    Mat4x4P1W8* m_pMat1A93D0;   // +0x1a93d0
    Mat4x4P1W8* m_pMat1A93D8;   // +0x1a93d8
    float      m_flWidth;       // +0x1a93e0
    float      m_flHeight;      // +0x1a93e4
    u8         pad_1a93e8[0x2d];
    u8         m_b1A9415;       // +0x1a9415
    u8         pad_1a9416[0x0a];
    u8         m_Sub1A9420[0x10]; // +0x1a9420
};

struct IRenderableVtblP1W8
{
    u8        pad_00[0x38];
    Vec3P1W8* (*GetRenderOrigin)(void* pThis); // +0x38
};

struct IRenderableP1W8
{
    IRenderableVtblP1W8* vtbl;
};

struct CLegacyParticleBindingP1W8
{
    u8               pad_00[0x54];
    Vec3P1W8         m_vecMins;   // +0x54
    Vec3P1W8         m_vecMaxs;   // +0x60
    u8               pad_6c[0x18];
    float            m_flPad;     // +0x84
    u8               pad_88[0x08];
    IRenderableP1W8* m_pOwner;    // +0x90
};

struct IMatVarVtblP1W8
{
    u8   pad_00[0x3f0];
    void (*SetMatrixValue)(void* pThis, u16 h, const Mat4x4P1W8* pMat); // +0x3f0
};

struct IMatVarP1W8
{
    IMatVarVtblP1W8* vtbl;
};

struct CProgressBarProxyP1W8
{
    u8           pad_00[0x08];
    IMatVarP1W8* m_pMat;     // +0x08
    u16          m_hResult;  // +0x10
    u8           pad_12[0x0e];
    u8           m_InputA[0x18]; // +0x20
    u8           m_InputB[0x18]; // +0x38
};

struct EventData155P1W8
{
    s32         m_nVal0;     // +0x00
    u32         pad_04;
    s32         m_nVal8;     // +0x08
    char        m_szName[0x14]; // +0x0c
    const char* m_pszFmtArg; // +0x20
};

struct SQVal155P1W8
{
    u32 _type;
    u32 _flags;
    union
    {
        s32         _nInt;
        const char* _pszStr;
    };
};

// Note: CHLClient::vfunc_155 packs 16-byte SQVal-like structs with type at +0x0c!
struct MsgArg155P1W8
{
    u64 m_val;
    u32 m_pad8;
    u32 m_type;
};

extern "C"
{
    extern ITestObjP1W8*  g_pTestObj_75D2C0;
    extern IMatRenderP1W8* g_pMatRender_5C3890;
    extern Mat3x4P1W8     g_MatIdentity_72CB50;
    extern void*          g_pEvtTarget_5C35B0;
    extern void*          g_pEvtVM_5C35B0;

    u8    ViewRender_75D3D0(void* pSub, CViewSetupP1W8* pSetup);
    void  ViewRender_75D700(CViewSetupP1W8* pSetup, void* pSub, void* pOutA, void* pOutB, void* pOutC, Mat4x4P1W8* pOutD);

    bool  ProxyInput_Init(void* pInput, void* pMat, void* pKV, const char* pszName, bool bFlag, float flDefault);
    bool  Proxy_CheckResult(CProgressBarProxyP1W8* pThis, void* pMat, void* pKV, s32 nType);
    float ProxyInput_GetFloat(void* pInput);

    void  VSnprintf_5C35B0(char* pDst, s32 maxLen, const char* fmt, const char* arg);
    void  CallEvt_5C35B0(void* pVM, void* pTarget, const MsgArg155P1W8* pArgs, s32 nArgs, u64 z0, u64 z1);
    s32   ScreenTransform_5C3890(void* pMat, const Vec3P1W8* pWorld, Vec3P1W8* pScreen);
}

extern "C" {

// @decomp va=0x14075d2c0 symbol=ColorBytesToFloat_75D2C0 status=cleaned name=sub_14075d2c0 subsys=client_entities
#pragma float_control(precise, on, push)
void ColorBytesToFloat_75D2C0(u8 r, u8 g, u8 b, float flScale, float* pOut)
{
    if (!g_pTestObj_75D2C0->vtbl->IsEnabled(g_pTestObj_75D2C0))
        flScale = 1.0f;

    pOut[0] = (static_cast<float>(r) * flScale) / 255.0f;
    pOut[1] = (static_cast<float>(g) * flScale) / 255.0f;
    pOut[2] = (static_cast<float>(b) * flScale) / 255.0f;
}
#pragma float_control(pop)

// @decomp va=0x14072cbe0 symbol=CLegacyParticle_vfunc19_W8 status=cleaned name=CLegacyParticleEffectBinding::vfunc_19 subsys=client_entities
void CLegacyParticle_vfunc19_W8(CLegacyParticleBindingP1W8* pThis, Vec3P1W8* pMins, Vec3P1W8* pMaxs)
{
    Vec3P1W8* pOrg = pThis->m_pOwner->vtbl->GetRenderOrigin(pThis->m_pOwner);
    float x = pThis->m_vecMins.x - pOrg->x;
    float y = pThis->m_vecMins.y - pOrg->y;
    float z = pThis->m_vecMins.z - pOrg->z;
    pMins->x = x;
    pMins->y = y;
    pMins->z = z;
    pMins->x = x - pThis->m_flPad;
    pMins->y = y - pThis->m_flPad;
    pMins->z = z - pThis->m_flPad;

    float mx = pThis->m_vecMaxs.x - pOrg->x;
    float my = pThis->m_vecMaxs.y - pOrg->y;
    float mz = pThis->m_vecMaxs.z - pOrg->z;
    pMaxs->x = mx;
    pMaxs->y = my;
    pMaxs->z = mz;
    pMaxs->x = mx + pThis->m_flPad;
    pMaxs->y = my + pThis->m_flPad;
    pMaxs->z = mz + pThis->m_flPad;
}

// @decomp va=0x140723a70 symbol=CProgressBarProxy_vfunc0_W8 status=cleaned name=CProgressBarProxy::vfunc_0 subsys=client_entities
bool CProgressBarProxy_vfunc0_W8(CProgressBarProxyP1W8* pThis, void* pMat, void* pKV)
{
    if (!ProxyInput_Init(pThis->m_InputA, pMat, pKV, "value", true, 1.0f))
        return false;
    if (!ProxyInput_Init(pThis->m_InputB, pMat, pKV, "max", true, 1.0f))
        return false;
    return Proxy_CheckResult(pThis, pMat, pKV, 6);
}



} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity pure-leaf and vcall-only math/layout helpers
// ---------------------------------------------------------------------------

struct Vec3PB1
{
    float x, y, z;
};

struct Vec2PB1
{
    float x, y;
};

struct Mat4x4PB1
{
    float m[4][4];
};

struct Mat3x4PB1
{
    float m[3][4];
};

struct IMatPB1;
struct IMatVtblPB1
{
    u8    pad_00[0x328];
    u16   (*FindVar)(IMatPB1* pThis, const char* pszName, s32 nType, u8* pFlag); // +0x328
    u8    pad_330[0x40];
    void  (*GetVec2)(IMatPB1* pThis, u16 h, Vec2PB1* pOut);                      // +0x370
    u8    pad_378[0x78];
    void  (*SetMat)(IMatPB1* pThis, u16 h, const Mat4x4PB1* pMat);               // +0x3f0
};
struct IMatPB1
{
    IMatVtblPB1* vtbl;
};

struct VarHolder5D1PB1
{
    u8       pad_00[0x1c8];
    IMatPB1* m_pMat; // +0x1c8
};

struct Handles5D1PB1
{
    u16 h00, h02, h04, h06, h08, h0a, h0c, h0e, h10, h12, h14, h16;
};

struct TexAtlasProxyPB1
{
    u8       pad_00[0x08];
    IMatPB1* m_pMat;   // +0x08
    u16      m_hOut;   // +0x10
    u8       pad_12[0x0e];
    u16      m_hSize;  // +0x20
    u16      m_hPos;   // +0x22
    u16      m_hScale; // +0x24
};

struct BoneDef743PB1
{
    u8      pad_00[0x08];
    Vec3PB1 m_pos;    // +0x08
    u8      pad_14[0x04];
    void*   m_pPtr;   // +0x18
    u8      pad_20[0x04];
    s32     m_parent; // +0x24
};

struct BoneSet743PB1
{
    s32           m_nCount;          // +0x00
    u8            m_bNoParentOffset; // +0x04
    u8            pad_05[0x03];
    BoneDef743PB1 m_bones[32];       // +0x08
    s32           m_map[34];         // +0x508
    Mat3x4PB1     m_mats[32];        // +0x590
};

struct BoneOut743PB1
{
    u8         pad_00[0x18];
    Mat3x4PB1* m_pMats; // +0x18
};

struct RopeArr6C2PB1
{
    Vec3PB1* m_pPts; // +0x00
};

struct HeapElem714PB1
{
    Vec3PB1 m_pos;
    s32     f0c, f10, f14, f18, f1c, f20, f24, f28, f2c;
};

struct HeapRef714PB1
{
    Vec3PB1 m_origin; // +0x00
    Vec3PB1 m_dir;    // +0x0c
};

extern "C"
{
    extern u8 g_Flag5D1_0, g_Flag5D1_1, g_Flag5D1_2, g_Flag5D1_3;
    extern u8 g_Flag5D1_4, g_Flag5D1_5, g_Flag5D1_6, g_Flag5D1_7;
    extern u8 g_Flag5D1_8, g_Flag5D1_9, g_Flag5D1_A, g_Flag5D1_B;
    extern const char g_sz5D1_0[], g_sz5D1_1[], g_sz5D1_2[], g_sz5D1_3[];
    extern const char g_sz5D1_4[], g_sz5D1_5[], g_sz5D1_6[], g_sz5D1_7[];
    extern const char g_sz5D1_8[], g_sz5D1_9[], g_sz5D1_A[], g_sz5D1_B[];
}

extern "C" {

// @decomp va=0x1405d17b0 symbol=LookupMatVars_5D17B0 status=cleaned name=sub_1405d17b0 subsys=client_entities
void LookupMatVars_5D17B0(VarHolder5D1PB1* pThis, Handles5D1PB1* __restrict pOut)
{
    pOut->h00 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$basetexture", 8, &g_Flag5D1_0);
    pOut->h02 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$inputCurrent", 8, &g_Flag5D1_1);
    pOut->h04 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$inputPrecompute", 8, &g_Flag5D1_2);
    pOut->h06 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$filtersize", 0, &g_Flag5D1_3);
    pOut->h08 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$blendfactor", 1, &g_Flag5D1_4);
    pOut->h0a = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$output", 8, &g_Flag5D1_5);
    pOut->h12 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$outputScaleOffset", 4, &g_Flag5D1_6);
    pOut->h0c = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$outputSlice", 0, &g_Flag5D1_7);
    pOut->h0e = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$outputisarray", 0, &g_Flag5D1_8);
    pOut->h14 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$maxBlendStep", 1, &g_Flag5D1_9);
    pOut->h10 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$outputisatlas", 0, &g_Flag5D1_A);
    pOut->h16 = pThis->m_pMat->vtbl->FindVar(pThis->m_pMat, "$useEsm", 0, &g_Flag5D1_B);
}



} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity, proxy, prediction, and message helper methods
// ---------------------------------------------------------------------------

struct Vec3PS1
{
    float x, y, z;
};

struct GlobalVarsPS1
{
    u8    pad_00[0x10];
    s32   framecount;        // +0x10
    u8    pad_14[0x0c];
    float interpolation_amt; // +0x20
    u8    pad_24[0x0c];
    float interval_per_tick; // +0x30
    u8    pad_34[0x0c];
    s32   tickcount;         // +0x40
    float fl44;              // +0x44
};

struct GlobalStatePS1
{
    u8  pad_00[0x40];
    u32 m_arr40[1]; // +0x40
};

struct ICascadeMgrPS1;
struct ICascadeMgrVtblPS1
{
    u8   pad_00[0x1e8];
    void (*Fn1E8)(ICascadeMgrPS1* pThis, u8 flag); // +0x1e8
};
struct ICascadeMgrPS1
{
    ICascadeMgrVtblPS1* vtbl;
};

struct LightEntPS1;
struct LightEntVtblPS1
{
    u8   pad_00[0x328];
    void (*Fn328)(LightEntPS1* pThis); // +0x328
};
struct LightEntPS1
{
    LightEntVtblPS1* vtbl;
    u8               pad_08[0x34];
    u16              m_w3C;   // +0x3c
    u8               pad_3e[0x3ae];
    s32              m_n3EC;  // +0x3ec
    u8               pad_3f0[0xe8];
    s32              m_n4D8;  // +0x4d8
    u8               pad_4dc[0x2d0];
    s32              m_n7AC;  // +0x7ac
    u8               pad_7b0[0x27d];
    u8               m_bA2D;  // +0xa2d
};

struct Obj618PS1
{
    u8    pad_00[0x2b8];
    float m_a2B8[2]; // +0x2b8
    float m_a2C0[2]; // +0x2c0
    float m_a2C8[2]; // +0x2c8
    float m_a2D0[2]; // +0x2d0
    float m_a2D8[2]; // +0x2d8
    float m_a2E0[2]; // +0x2e0
    s32   m_n2E8;    // +0x2e8
    u8    pad_2ec[0x08];
    s32   m_n2F4;    // +0x2f4
    u8    pad_2f8[0x08];
    float m_a300[2]; // +0x300
    u8    pad_308[0x18];
    s32   m_n320;    // +0x320
    u8    pad_324[0x5c];
    u8    m_b380;    // +0x380
};

struct Obj67CPS1
{
    u8    pad_00[0x2f94];
    float m_a2F94[3]; // +0x2f94
    float m_a2FA0[3]; // +0x2fa0
};

struct Sub61CPS1;
struct Sub61CVtblPS1
{
    u8         pad_00[0x48];
    const u16* (*GetId)(Sub61CPS1* pThis); // +0x48
};
struct Sub61CPS1
{
    Sub61CVtblPS1* vtbl;
};

struct Ent61CPS1
{
    u8         pad_00[0x98];
    u8*        m_p98;     // +0x98
    u8         pad_a0[0x6c0];
    Sub61CPS1  m_Sub760;  // +0x760
};

struct ITest61CVtblPS1
{
    u8   pad_00[0x308];
    bool (*IsEnabled)(void* pThis); // +0x308
};
struct ITest61CPS1
{
    ITest61CVtblPS1* vtbl;
};

struct Color8PS1
{
    u8 pad_00[0x40];
    u8 r, g, b;
};

struct Ent619PS1;
struct Ent619VtblPS1
{
    u8       pad_00[0x40];
    Vec3PS1* (*GetMins)(Ent619PS1* pThis);                                    // +0x40
    Vec3PS1* (*GetMaxs)(Ent619PS1* pThis);                                    // +0x48
    u8       pad_50[0x120];
    void     (*Fn170)(Ent619PS1* pThis, Vec3PS1* pMins, Vec3PS1* pMaxs);      // +0x170
};
struct Ent619PS1
{
    Ent619VtblPS1* vtbl;
};

struct MsgCharsPS1;
struct MsgCharsVtblPS1
{
    u8   pad_00[0x18];
    void (*Fn18)(MsgCharsPS1* pThis, s32 x, s32 y, s32 r, s32 g, s32 b, s32 a, s32 f, const char* fmt, va_list va); // +0x18
    u8   pad_20[0x08];
    void (*Fn28)(MsgCharsPS1* pThis, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, const char* fmt, va_list va); // +0x28
};
struct MsgCharsPS1
{
    MsgCharsVtblPS1* vtbl;
};

struct IRandPS1;
struct IRandVtblPS1
{
    u8    pad_00[0x10];
    float (*RandomFloat)(IRandPS1* pThis, float flMin, float flMax); // +0x10
};
struct IRandPS1
{
    IRandVtblPS1* vtbl;
};

struct RopePS1
{
    u8       pad_00[0xb78];
    Vec3PS1* m_pNodes; // +0xb78
    s32      m_nNodes; // +0xb80
};

struct Node616PS1
{
    u8  pad_00[0x9dc];
    s32 m_nIdx; // +0x9dc
};

struct ConVarIntPS1
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct ConVarFltPS1
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct EntHandleEntryPS1
{
    u8* m_pEnt;
    s32 m_Serial;
    u8  pad_0c[0x14];
};

struct BaseHandlePS1
{
    union
    {
        u32 m_Index;
        struct
        {
            u16 m_nEntry;
            u16 m_nSerial;
        };
    };
};

struct Pair71BPS1
{
    s32 m_nKey; // +0x00
    s32 m_nVal; // +0x04
};

struct AudioEnt6E5PS1
{
    u8    pad_00[0xa19];
    u8    m_bA19;  // +0xa19
    u8    pad_a1a[0x0e];
    float m_flA28; // +0xa28
};

struct IAudio1PS1;
struct IAudio1VtblPS1
{
    u8   pad_00[0x80];
    void (*Fn80)(IAudio1PS1* pThis, u8 flag); // +0x80
};
struct IAudio1PS1
{
    IAudio1VtblPS1* vtbl;
};

struct IAudio2PS1;
struct IAudio2VtblPS1
{
    u8   pad_00[0x78];
    void (*Fn78)(IAudio2PS1* pThis, float val); // +0x78
};
struct IAudio2PS1
{
    IAudio2VtblPS1* vtbl;
};

struct Renderable63FPS1;
struct Renderable63FVtblPS1
{
    u8   pad_00[0xd8];
    void (*GetAttachment)(Renderable63FPS1* pThis, s32 idx, Vec3PS1* pPos, Vec3PS1* pAng); // +0xd8
};
struct Renderable63FPS1
{
    Renderable63FVtblPS1* vtbl;
};

struct TurretPS1;
struct TurretVtblPS1
{
    u8       pad_00[0x48];
    Vec3PS1* (*GetAngles)(TurretPS1* pThis); // +0x48
};
struct TurretPS1
{
    TurretVtblPS1*   vtbl;
    u8               pad_08[0x08];
    Renderable63FPS1 m_Renderable; // +0x10
    u8               pad_18[0x1a34];
    s32              m_nAttachment; // +0x1a4c
};

struct Ent6DEPS1;
struct Ent6DEVtblPS1
{
    u8   pad_00[0x3a0];
    void (*SetNextThink)(Ent6DEPS1* pThis, float flTime); // +0x3a0
};
struct Ent6DEPS1
{
    Ent6DEVtblPS1* vtbl;
    u8             pad_08[0x12c];
    Vec3PS1        m_vec134; // +0x134
    u8             pad_140[0x8d0];
    Vec3PS1        m_vecA10; // +0xa10
};

struct IMat747PS1;
struct IMat747VtblPS1
{
    u8    pad_00[0x350];
    void* (*GetVar)(IMat747PS1* pThis, u16 h); // +0x350
    u8    pad_358[0x58];
    void  (*SetVar)(IMat747PS1* pThis, u16 h, s32 val); // +0x3b0
};
struct IMat747PS1
{
    IMat747VtblPS1* vtbl;
};

struct IRenderable747PS1;
struct IRenderable747VtblPS1
{
    u8    pad_00[0x30];
    void* (*Fn30)(IRenderable747PS1* pThis); // +0x30
};
struct IRenderable747PS1
{
    IRenderable747VtblPS1* vtbl;
};

struct IUnknownEnt747PS1;
struct IUnknownEnt747VtblPS1
{
    u8                 pad_00[0x08];
    IRenderable747PS1* (*GetRenderable)(IUnknownEnt747PS1* pThis); // +0x08
};
struct IUnknownEnt747PS1
{
    IUnknownEnt747VtblPS1* vtbl;
};

struct ToggleProxyPS1
{
    u8          pad_00[0x08];
    IMat747PS1* m_pMat; // +0x08
    u16         m_hVar; // +0x10
    u16         m_hOut; // +0x12
};

extern "C"
{
    extern GlobalVarsPS1*     g_pGlobals_PS1;
    extern GlobalStatePS1*    g_pState_PS1;
    extern ICascadeMgrPS1*    g_pCascadeMgr_PS1;
    extern LightEntPS1*       g_pLastCascade_PS1;
    extern u64                g_BitSet_61CED0[];
    extern Vec3PS1            g_ColorOut_736E00;
    extern IRandPS1*          g_pRand_6BD9B0;
    extern Node616PS1**       g_ppNodes_616820;
    extern s32                g_nNodes_616820;
    extern ConVarFltPS1*      g_pCvarFlt_737840;
    extern ConVarIntPS1*      g_pCvarInt_737840;
    extern float              g_flStart_737840;
    extern float              g_flCur_737840;
    extern BaseHandlePS1      g_hLocal_71B950;
    extern EntHandleEntryPS1  g_EntList_71B950[];
    extern s32                g_nPairs_71B5E0;
    extern Pair71BPS1         g_Pairs_71B5E0[];
    extern ConVarIntPS1*      g_pCvar_6E54B0;
    extern AudioEnt6E5PS1*    g_pAudioEnt_6E54B0;
    extern IAudio1PS1*        g_pAudio1_6E54B0;
    extern IAudio2PS1*        g_pAudio2_6E54B0;
    extern ConVarFltPS1*      g_pCvar_6DE510;
}

extern "C" {

// @decomp va=0x140618890 symbol=UpdateSlot_618890 status=cleaned name=sub_140618890 subsys=client_entities
#pragma float_control(precise, on, push)
void UpdateSlot_618890(Obj618PS1* pThis, s32 idx, float flVal)
{
    float flThr = pThis->m_a2C8[idx];
    pThis->m_a2D0[idx] = pThis->m_a2B8[idx];
    if (flVal >= flThr)
    {
        pThis->m_a2D8[idx] = pThis->m_a2C0[idx];
        pThis->m_a2E0[idx] = flThr;
        pThis->m_a300[idx] = flThr;
        pThis->m_n2F4 = 0;
        pThis->m_n2E8 = 0;
        pThis->m_n320 = 0;
        pThis->m_b380 = (pThis->m_a2D0[idx] > 0.0f);
    }
}
#pragma float_control(pop)

// @decomp va=0x14061ced0 symbol=MarkBit_61CED0 status=cleaned name=shared_vfunc_61ced0 subsys=client_entities
void MarkBit_61CED0(ITest61CPS1* pThis, s32 unused, Ent61CPS1* pEnt)
{
    if (pEnt->m_p98 && pEnt->m_p98[0x1a9] && pThis->vtbl->IsEnabled(pThis))
    {
        u16 id = *pEnt->m_Sub760.vtbl->GetId(&pEnt->m_Sub760);
        u64 bit = 1ULL << (id & 0x3f);
        u64* pWord = &g_BitSet_61CED0[id >> 6];
        *pWord = (*pWord & ~bit) | bit;
    }
}


// @decomp va=0x140619ed0 symbol=GetBoundsForward_619ED0 status=cleaned name=sub_140619ed0 subsys=client_entities
void GetBoundsForward_619ED0(Ent619PS1* pThis, Vec3PS1* pMins, Vec3PS1* pMaxs)
{
    const Vec3PS1* pA = pThis->vtbl->GetMins(pThis);
    pMins->x = pA->x;
    pMins->y = pA->y;
    pMins->z = pA->z;
    const Vec3PS1* pB = pThis->vtbl->GetMaxs(pThis);
    pMaxs->x = pB->x;
    pMaxs->y = pB->y;
    pMaxs->z = pB->z;
    pThis->vtbl->Fn170(pThis, pMins, pMaxs);
}


// @decomp va=0x1406e54b0 symbol=UpdateAudio_6E54B0 status=cleaned name=sub_1406e54b0 subsys=client_entities
void UpdateAudio_6E54B0()
{
    if (!g_pCvar_6E54B0->m_nVal)
        return;
    AudioEnt6E5PS1* pEnt = g_pAudioEnt_6E54B0;
    if (!pEnt)
        return;
    g_pAudio1_6E54B0->vtbl->Fn80(g_pAudio1_6E54B0, pEnt->m_bA19);
    g_pAudio2_6E54B0->vtbl->Fn78(g_pAudio2_6E54B0, pEnt->m_flA28);
}

// @decomp va=0x140747a30 symbol=CBaseToggleTextureProxy_vfunc1_W8 status=cleaned name=CBaseToggleTextureProxy::vfunc_1 subsys=client_entities
void CBaseToggleTextureProxy_vfunc1_W8(ToggleProxyPS1* pThis, IUnknownEnt747PS1* pEnt)
{
    if (!pEnt)
        return;
    if (!pThis->m_pMat->vtbl->GetVar(pThis->m_pMat, pThis->m_hVar))
        return;
    IRenderable747PS1* pRend = pEnt->vtbl->GetRenderable(pEnt);
    if (!pRend->vtbl->Fn30(pRend))
        return;
    pThis->m_pMat->vtbl->SetVar(pThis->m_pMat, pThis->m_hOut, 0);
}

} // extern "C"

// ===========================================================================
extern "C"
{
    extern void* g_pKeyValuesSystem_141F105C0;
}

namespace ClientCvarControls
{

struct IKeyValuesSystem
{
    virtual void* Unused0() = 0;
    virtual void* AllocKeyValuesMemory(s32 size) = 0;
    virtual void  FreeKeyValuesMemory(void* pMem) = 0;
    virtual void* Unused3() = 0;
    virtual void* Unused4() = 0;
    virtual void* Unused5() = 0;
    virtual void* Unused6() = 0;
    virtual void* Unused7() = 0;
    virtual void* Unused8() = 0;
    virtual void* Unused9() = 0;
    virtual s32 GetSymbolForStringCaseSensitive(s32* pHCaseInsensitive, const char* name, bool bCreate) = 0;
};

struct KVEvent
{
    u32   m_iKeyName;
    u32   m_pad04;
    void* m_pSub;
    void* m_pPeer;
    void* m_pChain;
    u8    m_pad20[8];
    s32   m_iDataType;
    u8    m_pad2c[4];
    void* m_p30;
    void* m_p38;
    void* m_p40;
    void* m_p48;
};

static FORCEINLINE KVEvent* AllocKVEvent(const char* name)
{
    IKeyValuesSystem* kvSys = (IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0;
    KVEvent* kv = (KVEvent*)kvSys->AllocKeyValuesMemory(0x50);
    if (kv)
    {
        kv->m_iKeyName &= 0xff000000u;
        *((u8*)kv + 3) = 0;
        kv->m_iDataType = 0;
        kv->m_p38 = nullptr;
        kv->m_p30 = nullptr;
        kv->m_p40 = nullptr;
        kv->m_pSub = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pChain = nullptr;
        s32 hCase = -1;
        s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, name, true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xff000000u) | (hCase & 0x00ffffffu);
        *((u8*)kv + 3) = (u8)sym;
        *(u16*)((u8*)kv + 0x2a) = (u16)(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    return kv;
}

struct CCvarSlider
{
    u8    m_pad00[0x2fe];
    u8    m_bModified;
    u8    m_pad2ff[5];
    s32   m_nPrevValue;
    s32   m_nCurValue;
    float m_flCurValue;

    void UpdateValue();
};

#pragma float_control(precise, on, push)
// @decomp va=0x140922fd0 symbol=?UpdateValue@CCvarSlider@ClientCvarControls@@QEAAXXZ status=cleaned name=CCvarSlider::UpdateValue subsys=client_entities
DECOMP_NOINLINE void CCvarSlider::UpdateValue()
{
    typedef s32 (*GetValFn)(CCvarSlider*);
    typedef void (*PostFn)(CCvarSlider*, KVEvent*);
    s32 val = (*(GetValFn**)this)[0x780 / 8](this);
    if (val != m_nPrevValue)
        m_bModified = 1;
    else if (!m_bModified)
        return;

    s32 cur = (*(GetValFn**)this)[0x780 / 8](this);
    if (m_nCurValue != cur)
    {
        s32 v = (*(GetValFn**)this)[0x780 / 8](this);
        m_nCurValue = v;
        m_flCurValue = (float)v / 100.0f;
    }
    KVEvent* kv = AllocKVEvent("ControlModified");
    (*(PostFn**)this)[0x1c0 / 8](this, kv);
}
#pragma float_control(pop)

struct CCvarToggleCheckButton
{
    u8 m_pad00[0x4a0];
    u8 m_bPrevState;

    void OnCheckModified();
};

// @decomp va=0x140923800 symbol=?OnCheckModified@CCvarToggleCheckButton@ClientCvarControls@@QEAAXXZ status=cleaned name=CCvarToggleCheckButton::OnCheckModified subsys=client_entities
DECOMP_NOINLINE void CCvarToggleCheckButton::OnCheckModified()
{
    typedef u8 (*IsSelectedFn)(CCvarToggleCheckButton*);
    typedef void (*PostFn)(CCvarToggleCheckButton*, KVEvent*);
    if ((*(IsSelectedFn**)this)[0x8f8 / 8](this) != m_bPrevState)
    {
        KVEvent* kv = AllocKVEvent("ControlModified");
        (*(PostFn**)this)[0x1c0 / 8](this, kv);
    }
}

} // namespace ClientCvarControls
