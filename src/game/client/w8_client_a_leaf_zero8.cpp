#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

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
