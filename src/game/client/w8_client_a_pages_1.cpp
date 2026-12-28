#include "tier0/platform.h"
#include <emmintrin.h>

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

#pragma float_control(pop)

#pragma float_control(pop)

} // extern "C"
