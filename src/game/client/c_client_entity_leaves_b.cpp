// Client entity constructors, spline/vector helpers, and state operations (part B).
#include "tier0/platform.h"
#include <math.h>
#include <string.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity physics, bounds, and matrix helpers
// ---------------------------------------------------------------------------

struct Vec3B
{
    float x, y, z;
};

struct TimeScaleB
{
    u8    pad_00[0x68];
    float scale; // +0x68
};

struct GlobalsDtB
{
    u8    pad_00[0x30];
    float frametime; // +0x30
};

struct MoveEntB
{
    u8    pad_00[0xf0];
    Vec3B m_vOut; // +0xf0
    u8    pad_fc[0x28];
    Vec3B m_vVel; // +0x124
};

struct MoveWrapB
{
    u8        pad_00[0x10];
    MoveEntB* m_pEnt; // +0x10
};

struct AabbInB
{
    Vec3B m_vCenter;  // +0x00
    Vec3B m_vAngles;  // +0x0c
    float m_flRadius; // +0x18
    u32   pad_1c;
    float m_flMax;    // +0x20
    float m_flMin;    // +0x24
};

struct CntSlot4B
{
    u8 m_bActive;
    u8 pad[3];
};

struct CntEnt4B
{
    u8       pad_00[0x2267];
    CntSlot4B m_Slots[32]; // +0x2267 .. +0x22e3 (stride 4)
};

struct CntSlot2B
{
    u8 m_bActive;
    u8 pad;
};

struct CntEnt2B
{
    u8       pad_00[0x22e5];
    CntSlot2B m_Slots[32]; // +0x22e5 .. +0x2323 (stride 2)
};

struct CtorSlotB
{
    void** vtbl;
    u64    zero;
    s32    id;
    u32    flags;
};

struct CtorObjB
{
    void**    vtbl0;       // +0x00
    u64       pad_08;      // +0x08
    void**    vtbl1;       // +0x10
    void**    vtbl2;       // +0x18
    void**    vtbl3;       // +0x20
    void**    vtbl4;       // +0x28
    u8        pad_30[0x12d0];
    u32       m_nMode;     // +0x1300
    u32       pad_1304;
    CtorSlotB m_Slots[9];  // +0x1308
};

#pragma pack(push, 1)
struct BigInitObjB
{
    u16    pad_00;
    u16    f_02;
    u8     f_04;
    u8     pad_05;
    u8     f_06;
    u8     pad_07[0x251];
    u16    f_258;
    u16    pad_25a;
    s32    f_25c;
    float  f_260;
    u8     pad_264[0xc];
    u32    f_270;
    u8     pad_274[0x5];
    u16    f_279;
    u8     pad_27b;
    u8     f_27c;
    u8     pad_27d[0x2];
    u16    f_27f;
    u8     f_281;
    u8     pad_282[0x6];
    u32    f_288;
    u8     pad_28c[0x8];
    u64    f_294;
    u64    f_29c;
    u32    f_2a4;
    u16    f_2a8;
    u16    pad_2aa;
    float  f_2ac;
    void*  f_2b0[14];
    u32    f_320;
    u8     pad_324[0x350];
    u32    f_674;
    u8     pad_678[0x1a];
    u64    f_692[8];
    u32    f_6d2;
    u8     pad_6d6[0xe];
    u8     f_6e4;
    u8     pad_6e5[0xbff];
    u32    f_12e4;
    u8     pad_12e8[0x3250];
    u64    f_4538;
    u8     pad_4540[0x20];
    u64    f_4560;
    u32    f_4568;
    u32    pad_456c;
    u64    f_4570[3];
    u8     pad_4588[0x52b04];
    u32    f_5708c;
    u8     f_57090[0x300];
    u8     pad_57390[0x604];
    u64    f_57994;
    u64    f_5799c;
    u32    f_579a4;
    u64    f_579a8[4];
    u64    f_579c8;
    u64    f_579d0;
};
#pragma pack(pop)

struct XformEntB
{
    u8    pad_00[0xb8];
    Vec3B m_vVel;        // +0xb8
    u8    pad_c4[0x2d8];
    Vec3B m_vOrigin;     // +0x39c
    Vec3B m_vAngles;     // +0x3a8
    u8    pad_3b4[0x18a4];
    float m_Mat[3][3];   // +0x1c58
};

struct DistBoxB
{
    u8    pad_00[0x468];
    Vec3B m_vMins; // +0x468
    Vec3B m_vMaxs; // +0x474
};

extern "C"
{
    extern TimeScaleB* g_pTimeScaleB;
    extern GlobalsDtB* g_pGlobalsDtB;
    extern float       g_flEpsB;
    extern u8          g_bCtorFlagB;
    extern void*       g_CtorVtbl0B[];
    extern void*       g_CtorVtbl1B[];
    extern void*       g_CtorVtbl2B[];
    extern void*       g_CtorVtbl3B[];
    extern void*       g_CtorVtbl4B[];
    extern void*       g_CtorSlotVtblB[];
    extern char        g_szEmptyB[];
    extern u8          g_DistCtxB[];

    void Big_AngleVectors(const Vec3B* ang, Vec3B* fwd, Vec3B* right);
    void Big_BaseCtor(CtorObjB* pThis);
    void Big_InitSlot(CtorObjB* pThis, s32 idx, CtorObjB* pOwner);
    void Big_UpdateOrigin(Vec3B* pOrig, Vec3B* pAng);
    void Big_QueryDist(u8* pCtx, const Vec3B* pDelta, float scale, float* pOutA, float* pOutB);
}

extern "C" {

// @decomp va=0x14085f5c0 symbol=ClientEnt_CountActiveSlotsStride4 status=cleaned name=ClientEnt_CountActiveSlotsStride4 subsys=client_entities
int ClientEnt_CountActiveSlotsStride4(const CntEnt4B* pThis)
{
    int count = 0;
    for (int i = 0; i < 32; ++i)
    {
        if (pThis->m_Slots[i].m_bActive > 0)
            ++count;
    }
    return count;
}

// @decomp va=0x14085f930 symbol=ClientEnt_CountActiveSlotsStride2 status=cleaned name=ClientEnt_CountActiveSlotsStride2 subsys=client_entities
int ClientEnt_CountActiveSlotsStride2(const CntEnt2B* pThis)
{
    int count = 0;
    for (int i = 0; i < 32; ++i)
    {
        if (pThis->m_Slots[i].m_bActive > 0)
            ++count;
    }
    return count;
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity constructors, registration, and init helpers
// ---------------------------------------------------------------------------

extern "C"
{
    extern void* g_CVtbl0[];
    extern void* g_CVtbl10[];
    extern void* g_CVtbl18[];
    extern void* g_CVtbl20[];
    extern void* g_CVtbl28[];
    extern void* g_CVtblSub[];

    extern const char g_szCStr0[];
    extern const char g_szCStr1[];
    extern const char g_szCStr2[];
    extern const char g_szCStr3[];
    extern const char g_szCStr4[];
    extern const char g_szCStr5[];
    extern const char g_szCStr6[];
    extern const char g_szCStr7[];
    extern const char g_szCStr8[];
    extern const char g_szCStr9[];
    extern const char g_szCStr10[];
    extern const char g_szCStr11[];

    extern void* g_pCMgrA;
    extern void* g_pCMgrB;
    extern void* g_pCMgrC;
    extern void* g_pCMgrD;
    extern void* g_pCMgrE;
    extern void* g_pSingleton82A;
    extern void* g_pSingleton68F;
    extern u32 g_GlobalArr63B[];
    extern void* g_pGlobalTime68F;
    extern u8 g_bCVarInit5CC;
    extern void* g_pCVarObj5CC;
    extern u8 g_bFlag724;
    extern u8 g_bFlag782;

    extern u8 g_RegCounter5C6;
    extern s64 g_RegMask5C6;
    extern u8 g_RegId5C6;
    extern u8 g_RegEntries5C6[];

    void Ctor_Base(void* pThis);
    void Ctor_BaseDerived(void* pThis);
    void Ctor_PanelBase(void* pThis, void* pKV);
    void Ctor_PanelBaseArg(void* pThis);
    void Ctor_SubA(void* pThis);
    void Ctor_SubB(void* pThis);
    void Ctor_RegCmd(void* pThis, const char* name, void* fn);
    void Ctor_FnA();
    void Ctor_FnB();
    void Ctor_FnC();
    void Ctor_FnD();
    void Ctor_FnE();
    void Ctor_MemSet(void* dst, int v, size_t n);
    void Ctor_SetStr(void* dst, const char* src, int n);
    int Ctor_Atoi(const char* s);
    void Ctor_FormatBuf(char* buf, int size, const char* fmt, double val);
    void* Ctor_GetBaseCtx();
    void Ctor_Callback5CC();
    void Ctor_Callback5CC_2();
    void Ctor_Callback5C6();
    void Ctor_Callback724();
    void Ctor_Callback76F_1();
    void Ctor_Callback76F_2();
    void Ctor_Callback92D();
    void Ctor_Setup824(void* pThis);
    void Ctor_Init922(void* pThis);
    void Ctor_Post922(void* pThis);
    void Ctor_PanelInit91D(void* pThis, void* pParent, const char* name);
    void Ctor_PanelSetName91D(void* pThis, void* pKV);
    void Ctor_PanelSetBounds91D(void* pThis, int x, int y, int w, int h);
    void Ctor_PanelRegBase(void* pThis, const char* name, const char* a);
}

extern "C" {

struct CtorSlot5D1
{
    u16 s[12];
};

struct CtorCtx5D1
{
    u8 pad_000[0x1c8];
    void* m_pTbl; // +0x1c8
};

struct CtorObj82A
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
};

struct CtorObj68F
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x9d0];
    void* m_pPrev;   // +0xa00
    u8 pad_a08[0x5c];
    u32 m_nA;        // +0xa64
    u8 pad_a68[0x18];
    u64 m_uB;        // +0xa80
    u16 m_wC;        // +0xa88
    u8 pad_a8a[0x02];
    u32 m_nD;        // +0xa8c
    u64 m_uE;        // +0xa90
    u32 m_nF;        // +0xa98
    u32 m_nG;        // +0xa9c
    float m_flTime;  // +0xaa0
};

struct TimeSrc68F
{
    u8 pad_00[0x68];
    float curtime; // +0x68
};

struct CtorObj88E
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x13e0];
    u64 m_uA;        // +0x1410
    u64 m_uB;        // +0x1418
    u8 pad_1420[0x20];
    u8 m_bFlag1;     // +0x1440
    u8 pad_1441[0x57];
    u64 m_h0;        // +0x1498
    u8 pad_14a0[0x0c];
    u32 m_h1;        // +0x14ac
    u8 pad_14b0[0x08];
    u32 m_h2;        // +0x14b8
    u8 pad_14bc[0x04];
    u64 m_h3[4];     // +0x14c0..+0x14df
    u8 pad_14e0[0x10];
    float m_flVal;   // +0x14f0
    u8 pad_14f4[0x40];
    u8 m_bFlag2;     // +0x1534
    u8 pad_1535[0x03];
    u32 m_h4;        // +0x1538
};

struct CtorObj63B
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x712];
    u16 m_wIdx;      // +0x742
    u8 pad_744[0xc0];
    float m_flMax;   // +0x804
    u8 pad_808[0x1f8];
    u32 m_nId;       // +0xa00
    u32 pad_a04;
    u64 m_a[3];      // +0xa08
    u32 m_aTail;     // +0xa20
    u32 pad_a24;
    u64 m_b[3];      // +0xa28
    u32 m_bTail;     // +0xa40
    u32 pad_a44;
    u64 m_c[3];      // +0xa48
    u32 m_cTail;     // +0xa60
};

// @decomp va=0x14063b7b0 symbol=ClientObj63B_Ctor status=cleaned name=ClientObj63B_Ctor subsys=client_entities
CtorObj63B* ClientObj63B_Ctor(CtorObj63B* pThis)
{
    Ctor_Base(pThis);
    pThis->vtbl0 = g_CVtbl0;
    pThis->vtbl10 = g_CVtbl10;
    pThis->vtbl18 = g_CVtbl18;
    pThis->vtbl20 = g_CVtbl20;
    pThis->vtbl28 = g_CVtbl28;
    for (int i = 0; i < 3; ++i) pThis->m_a[i] = 0;
    pThis->m_aTail = 0;
    for (int i = 0; i < 3; ++i) pThis->m_b[i] = 0;
    pThis->m_bTail = 0;
    for (int i = 0; i < 3; ++i) pThis->m_c[i] = 0;
    pThis->m_cTail = 0;
    pThis->m_flMax = 1000000.0f;
    g_GlobalArr63B[pThis->m_wIdx * 4] = 0x49742400u;
    pThis->m_nId = 0xffffffffu;
    return pThis;
}

struct RegEntry5C6
{
    void* fn;
    u64 f08;
    u64 f10;
    u64 f18;
    const char* name;
    u64 len;
    u32 f30;
    u8 f34;
    u8 pad_35[0x0b];
    u64 f40;
    u8 pad_48[0x38];
};

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity math, container, UI panel, and ctor helpers
// ---------------------------------------------------------------------------

struct Vec3C
{
    float x, y, z;
};

struct Mat3x4C
{
    float m[3][4];
};

extern "C" {
struct HitInputC
{
    u8 pad_00[0x44];
    float m_flRadius; // +0x44
};

struct HitParamC
{
    float x, y, z, r;
    float scale;
    float extra;
    int flag;
};

extern "C"
{
    float ClientComputeScale(void* pObj);
    void ClientEmitHit(void* pDst, const HitParamC* pParam, void* pOut, int a, int b, int c, void* d);
}

struct TraceMsg5
{
    u32 pad_0;
    u32 pad_4;
    u64 m_a;
    u32 pad_10;
    u32 m_type0;
    u64 m_b;
    u32 pad_20;
    u32 m_type1;
    u64 m_c;
    u32 pad_30;
    u32 m_type2;
    u8 m_flag;
    u8 pad_39[3];
    u32 m_type3;
    int m_val;
    u32 m_type4;
};

extern "C"
{
    extern void* g_pTraceDisp;
    void ClientTraceDispatch(void* pDisp, int code, TraceMsg5* pMsgs, int count);
    void ClientTraceDispatch4(void* pDisp, int code, TraceMsg5* pMsgs, int count);
}

// @decomp va=0x1408cc1d0 symbol=Client_HermiteSpline status=cleaned name=Client_HermiteSpline subsys=client_entities
float Client_HermiteSpline(float t, float p0, float p1, float m0, float m1)
{
    float t2 = t * t;
    float t3 = t2 * t;
    float twoT3 = t3 + t3;
    float threeT2 = t2 * 3.0f;
    float h00 = (twoT3 - threeT2) + 1.0f;
    float h01 = threeT2 - twoT3;
    float h10 = (t3 - (t2 + t2)) + t;
    float h11 = t3 - t2;
    return h00 * p0 + h01 * p1 + h10 * m0 + h11 * m1;
}

struct ClientBoundsC
{
    u8 pad_00[0x118];
    Vec3C m_vA; // +0x118
    Vec3C m_vB; // +0x124
};

struct ClientMoverC
{
    u8 pad_00[0x08];
    void* m_pCtx;         // +0x08
    ClientBoundsC* m_pEnt; // +0x10
    u8 pad_18[0x14];
    u8 m_vDir[12];        // +0x2c
};

extern "C" void ClientMoveStep(void* pCtx, const Vec3C* pA, Vec3C* pB, const void* pDir, bool b0, bool b1, float dt);

struct ClientSyncDst
{
    u8 pad_0000[0x08];
    int m_nTick; // +0x08
    u8 pad_000c[0x1a30];
    int m_nA;    // +0x1a3c
    u8 pad_1a40[0xfcc];
    Vec3C m_vC;  // +0x2a0c
    u8 pad_2a18[0x684];
    Vec3C m_vB;  // +0x309c
};

struct ClientSyncSrc
{
    u8 pad_000[0x04];
    int m_nTick; // +0x04
    u8 pad_008[0x1c];
    int m_nA;    // +0x24
    u8 pad_028[0x50];
    Vec3C m_vC;  // +0x78
    u8 pad_084[0x94];
    Vec3C m_vB;  // +0x118
    Vec3C m_vPos; // +0x124
};

extern "C"
{
    void ClientSync_SetPos(ClientSyncDst* pDst, const Vec3C* pPos);
    void ClientSync_SetAng(ClientSyncDst* pDst, const Vec3C* pAng);
}

struct ClientMatSlot
{
    u8 pad_00[0x2c];
    Vec3C m_vA; // +0x2c
    Vec3C m_vB; // +0x38
    u8 pad_44[0x2c];
    float m_out[16]; // +0x70
    float m_tmp[16]; // +0xb0
    float m_src[16]; // +0xf0
    u8 pad_130[0x10];
};

struct ClientMatMgr
{
    u8 pad_000[0x1d0];
    ClientMatSlot* m_pSlots; // +0x1d0
};

extern "C" void ClientMat_Invert(const float* in, const float* tmp, float* out);

struct ClientAccBox
{
    u8 pad_0000[0x2f7c];
    Vec3C m_vA; // +0x2f7c
    Vec3C m_vB; // +0x2f88
};

struct ClientCopyBlock
{
    u8 pad_00[0x40];
    u8 src[0x80]; // +0x40
    u8 pad_c0[0x40];
    u8 dst[0x80]; // +0x100
    u8 top[0x10]; // +0x180
};

struct ClientCopyVec
{
    struct Row { float x, y, z, w; };
    Row r0;          // +0x00
    Row pad_10[3];
    Row src[8];      // +0x40
    Row pad_c0[4];
    Row dst[8];      // +0x100
    Row top;         // +0x180
};

// @decomp va=0x14075b0d0 symbol=ClientCopyVec_Sync status=cleaned name=ClientCopyVec_Sync subsys=client_entities
void ClientCopyVec_Sync(ClientCopyVec* pThis)
{
    pThis->top = pThis->r0;
    for (int i = 0; i < 8; ++i)
        pThis->dst[i] = pThis->src[i];
    pThis->dst[4].z = 0.0f;
    pThis->dst[5].z = 0.0f;
}

struct ClientDualVec
{
    u8 pad_00[0x190];
    Mat3x4C m_Mat; // +0x190
};

extern "C"
{
    extern Vec3C g_ClientOrigin;
    void ClientConcatMat(Mat3x4C* pOut, const Mat3x4C* pSrc, void* pArg);
}

// @decomp va=0x140736800 symbol=ClientDualVec_Concat status=cleaned name=ClientDualVec_Concat subsys=client_entities
bool ClientDualVec_Concat(ClientDualVec* pThis, void* pArg)
{
    Mat3x4C mat;
    mat.m[0][0] = 0.0f; mat.m[0][1] = 1.0f; mat.m[0][2] = 0.0f; mat.m[0][3] = g_ClientOrigin.x;
    mat.m[1][0] = -1.0f; mat.m[1][1] = 0.0f; mat.m[1][2] = 0.0f; mat.m[1][3] = g_ClientOrigin.y;
    mat.m[2][0] = 0.0f; mat.m[2][1] = 0.0f; mat.m[2][2] = 1.0f; mat.m[2][3] = g_ClientOrigin.z;
    ClientConcatMat(&pThis->m_Mat, &mat, pArg);
    return true;
}

extern "C"
{
    extern Mat3x4C g_ClientIdentityMat;
    extern float g_ClientScaleMat;
    const Vec3C* ClientGetIdentityOrigin();
}

struct ClientMatSrc
{
    u8 pad_00[0x44];
    Vec3C m_vPos; // +0x44
};

extern "C"
{
    extern void* g_pClientEntReg;
    extern const char g_szRegA[];
    extern const char g_szRegB[];
    void ClientReg_Add(void* pReg, const char* name, int size);
    void ClientReg_Sub(void* pReg, const char* name, int size);
    void ClientReg_FinalizeA();
    void ClientReg_FinalizeB();
}

// @decomp va=0x140770d70 symbol=ClientReg_ShutdownPairs status=cleaned name=ClientReg_ShutdownPairs subsys=client_entities
void ClientReg_ShutdownPairs()
{
    ClientReg_Add(g_pClientEntReg, g_szRegA, 0x36);
    ClientReg_Sub(g_pClientEntReg, g_szRegA, 0x36);
    ClientReg_Add(g_pClientEntReg, g_szRegB, 0x5c);
    ClientReg_Sub(g_pClientEntReg, g_szRegB, 0x5c);
    ClientReg_FinalizeA();
    ClientReg_FinalizeB();
}

extern "C"
{
    void ClientArc_Base(void* pThis);
    extern void* g_ArcVtbl0[];
    extern void* g_ArcVtbl10[];
    extern void* g_ArcVtbl18[];
    extern void* g_ArcVtbl20[];
    extern void* g_ArcVtbl28[];
}

struct ClientArcObj
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0xb78];
    u64 m_hArr[6]; // +0xba8..+0xbd7
    u32 m_hLast;   // +0xbd8
};

// @decomp va=0x140875ae0 symbol=ClientArcObj_Ctor status=cleaned name=ClientArcObj_Ctor subsys=client_entities
ClientArcObj* ClientArcObj_Ctor(ClientArcObj* pThis)
{
    ClientArc_Base(pThis);
    pThis->vtbl0 = g_ArcVtbl0;
    pThis->vtbl10 = g_ArcVtbl10;
    pThis->vtbl18 = g_ArcVtbl18;
    pThis->vtbl20 = g_ArcVtbl20;
    pThis->vtbl28 = g_ArcVtbl28;
    for (int i = 0; i < 6; ++i)
        pThis->m_hArr[i] = 0xffffffffffffffffull;
    pThis->m_hLast = 0xffffffffu;
    return pThis;
}

extern "C"
{
    void ClientZero_Init(void* pThis);
}

struct ClientZeroObj
{
    u8 pad_00[0x48];
    u64 m_a[9]; // +0x48..+0x8f
    u64 m_b[9]; // +0x90..+0xd7
};

extern "C"
{
    void ClientPanelA_Base(void* pThis);
    extern void* g_PA_Vtbl0[];
    extern void* g_PA_Vtbl10[];
    extern void* g_PA_Vtbl18[];
    extern void* g_PA_Vtbl20[];
    extern void* g_PA_Vtbl28[];
    extern void* g_PA_Vtbl1300[];
}

struct ClientPanelA
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x68];
    u32 m_fFlags;      // +0x98
    u8 pad_9c[0x6b8];
    u8 m_nMode;        // +0x754
    u8 pad_755[0x23];
    u64 m_uPtr;        // +0x778
    u8 pad_780[0xb80];
    void* vtbl1300;    // +0x1300
    u8 pad_1308[0x02];
    u8 m_bFlag;        // +0x130a
    u8 pad_130b;
    u64 m_uA;          // +0x130c
    u16 m_wB;          // +0x1314
    u8 pad_1316[2];
    u64 m_uC;          // +0x1318
};

extern "C"
{
    extern void* g_PB_Vtbl0[];
    extern void* g_PB_Vtbl10[];
    extern void* g_PB_Vtbl18[];
    extern void* g_PB_Vtbl20[];
    extern void* g_PB_Vtbl28[];
    extern void* g_PB_VtblA00[];
}

struct ClientPanelB
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x9d0];
    void* vtblA00;     // +0xa00
    u8 pad_a08[0x30];
    u8 m_bA;           // +0xa38
    u8 pad_a39[0x13];
    u8 m_bB;           // +0xa4c
    u8 pad_a4d[0x03];
    u32 m_nIdx;        // +0xa50
    u8 pad_a54[0x04];
    u64 m_uA;          // +0xa58
    u8 m_bC;           // +0xa60
    u8 pad_a61[0x07];
    u64 m_uB;          // +0xa68
};

extern "C"
{
    extern void* g_PC_Vtbl0[];
    extern void* g_PC_Vtbl10[];
    extern void* g_PC_Vtbl18[];
    extern void* g_PC_Vtbl20[];
    extern void* g_PC_Vtbl28[];
    extern void* g_PC_VtblA00[];
    extern void* g_PC_VtblA00_2[];
    void ClientPanelC_DtorSub(void* pSub);
    void ClientPanelC_DtorBase(void* pThis);
}

// @decomp va=0x14090cc00 symbol=ClientPanelC_Dtor status=cleaned name=ClientPanelC_Dtor subsys=client_entities
void ClientPanelC_Dtor(ClientPanelB* pThis)
{
    pThis->vtbl0 = g_PC_Vtbl0;
    pThis->vtbl10 = g_PC_Vtbl10;
    pThis->vtbl18 = g_PC_Vtbl18;
    pThis->vtbl20 = g_PC_Vtbl20;
    pThis->vtbl28 = g_PC_Vtbl28;
    pThis->vtblA00 = g_PC_VtblA00;
    ClientPanelC_DtorSub(reinterpret_cast<u8*>(pThis) + 0xa08);
    pThis->vtblA00 = g_PC_VtblA00_2;
    ClientPanelC_DtorBase(pThis);
}

struct ClientObjD
{
    void** vtbl;
    u8 pad_08[0x08];
    int m_nA;    // +0x10
    u32 m_nB;    // +0x14
    int m_nC;    // +0x18
    u32 pad_1c;
    u64 m_uD;    // +0x20
    u64 m_uE;    // +0x28
    u8 pad_30[0x10];
    u8 m_bF;     // +0x40
    u8 pad_41[3];
    u64 m_uG;    // +0x44
    u64 m_uH;    // +0x4c
};

extern "C"
{
    extern void** g_ObjD_VtblBase;
    extern void** g_ObjD_VtblDerived;
    void ClientObjD_Init(ClientObjD* pThis, void* a, void* b);
}

class IClientPanelE
{
public:
    virtual void* GetVPanel() = 0; // +0x00
};

struct ClientPanelE
{
    void** vtbl;
    u8 pad_08[0x278];
    IClientPanelE* m_pSubA; // +0x280
    IClientPanelE* m_pSubB; // +0x288
};

class IClientVGuiE
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void GetPos(void* p, int* x, int* y) = 0;  // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetSize(void* p, int* w, int* h) = 0; // +0x60
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfA0() = 0;
    virtual void vfA8() = 0; virtual void vfB0() = 0; virtual void vfB8() = 0; virtual void vfC0() = 0;
    virtual void vfC8() = 0; virtual void vfD0() = 0; virtual void vfD8() = 0; virtual void vfE0() = 0;
    virtual void vfE8() = 0; virtual void vfF0() = 0; virtual void vfF8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1A0() = 0;
    virtual void GetScreenSize(int* w, int* h) = 0; // +0x1a8
};

extern "C"
{
    extern IClientVGuiE* g_pClientVGui;
    extern IClientVGuiE* g_pClientScreen;
    void ClientPanelE_BaseLayout(ClientPanelE* pThis);
    void ClientPanelE_SetBounds(void* pPanel, int x, int y, int w, int h);
    void ClientPanelF_BaseLayout(void* pThis);
    void ClientPanelF_Post(void* pBase);
}

struct ClientDrawState
{
    u8 pad_00[0x18];
    int m_a;    // +0x18
    int m_b;    // +0x1c
    u8 pad_20[0x08];
    float m_f0; // +0x28
    float m_f1; // +0x2c
    float m_f2; // +0x30
    int m_i3;   // +0x34
    u8 pad_38[4];
    int m_i4;   // +0x3c
    int m_i5;   // +0x40
    int m_i6;   // +0x44
    int m_i7;   // +0x48
    u8 pad_4c[0x0c];
    int m_mode; // +0x58
};

struct ClientDrawCtx
{
    void** vtbl;
};

extern "C" ClientDrawCtx g_ClientDrawCtx;

// @decomp va=0x1406d0c10 symbol=ClientDrawState_Submit status=cleaned name=ClientDrawState_Submit subsys=client_entities
void ClientDrawState_Submit(const ClientDrawState* pState)
{
    reinterpret_cast<void (*)(void*, int, int, int, float, float, float, float, float, float, float, float, float)>(
        g_ClientDrawCtx.vtbl[0x98 / 8])(
        &g_ClientDrawCtx,
        pState->m_mode,
        pState->m_a,
        pState->m_b,
        0.0f,
        pState->m_f0,
        pState->m_f1,
        pState->m_f2,
        static_cast<float>(pState->m_i3),
        static_cast<float>(pState->m_i4),
        static_cast<float>(pState->m_i5),
        static_cast<float>(pState->m_i6),
        static_cast<float>(pState->m_i7));
}

extern "C"
{
    void Client_ComputePair(void* pSrc, void* pDst, float* pOutA, float* pOutB);
    void Client_SetFloatSlot(void* pThis, u16 slot, float val);
}

extern "C"
{
    extern void* g_pClientStrList;
    extern void* g_pClientStrPool;
    extern int g_nClientMaxIdx;
    int ClientStrList_Alloc(void* pList);
    u16 ClientStrPool_Add(void* pPool, const char* s, int* pIdx);
}

struct ClientStrEntry
{
    int m_nIdx;
    u16 m_nSym;
    u16 m_nFlags;
};

extern "C"
{
    float Client_Sqrtf(float x);
}

extern "C"
{
    void Client_FormatCmd(char* buf, int size, const char* fmt, double val);
    extern void* g_pClientEngine;
}

extern "C"
{
    float Client_Tanf(float x);
    float Client_GetBaseFov(void* pThis);
}

extern "C"
{
    extern u64 g_nClientFmtFlags;
    int Client_Vsnprintf(u64 opts, char* buf, size_t maxCount, const char* fmt, char* args);
}

extern "C"
{
    void Client_EmitLog(void* pMgr, int a, const char* msg);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity ctors, bounds, vector, and UI helpers (batch 2)
// ---------------------------------------------------------------------------

struct Vec3J2
{
    float x, y, z;
};

struct GlobalsJ2
{
    u8 pad_00[0x30];
    float frametime; // +0x30
};

struct EntBoxJ2
{
    u8 pad_000[0x118];
    Vec3J2 m_vA; // +0x118
    Vec3J2 m_vB; // +0x124
};

struct EntStepWrapJ2
{
    void** vtbl;
    u8 pad_08[0x08];
    EntBoxJ2* m_pEnt; // +0x10
};

extern "C"
{
    extern GlobalsJ2* g_pGlobalsJ2;
    extern void* g_pVGuiJ2;
    extern void* g_pScreenJ2;
    extern void* g_pSysAJ2;
    extern void* g_pEntRegJ2;
    extern void* g_pEngineJ2;
    extern void* g_pMatSysJ2;
    extern void* g_pClientCtxJ2;
    extern void* g_pGlobalObjJ2;
    extern void* g_pKVKeyA;
    extern void* g_pKVKeyB;
    extern void* g_pKVKeyC;
    extern const char g_szReg1J2[];
    extern const char g_szReg2J2[];

    extern void* g_Vtbl0_1414560A0[];
    extern void* g_Vtbl0_1413CCC40[];
    extern void* g_Vtbl0_1413EAFC0[];
    extern void* g_Vtbl0_141454C10[];
    extern void* g_Vtbl0_141479A30[];
    extern void* g_Vtbl10_14144D328[];
    extern void* g_Vtbl10_1413CAAF8[];
    extern void* g_Vtbl10_1413FD318[];
    extern void* g_Vtbl10_141451B98[];
    extern void* g_Vtbl10_14147A290[];
    extern void* g_Vtbl18_14144FE50[];
    extern void* g_Vtbl18_1413E49A0[];
    extern void* g_Vtbl18_1413FB2B0[];
    extern void* g_Vtbl18_14144E9E0[];
    extern void* g_Vtbl18_14147A1C8[];
    extern void* g_Vtbl20_141453680[];
    extern void* g_Vtbl20_1413E5058[];
    extern void* g_Vtbl20_1413F4C98[];
    extern void* g_Vtbl20_14144FE18[];
    extern void* g_Vtbl20_14147A408[];
    extern void* g_Vtbl28_1414573B8[];
    extern void* g_Vtbl28_1413EA088[];
    extern void* g_Vtbl28_1413EB750[];
    extern void* g_Vtbl28_14144FF18[];
    extern void* g_Vtbl28_14147A150[];
    extern void* g_VtblA00_141451468[];
    extern void* g_VtblA00_14147A168[];
    extern void* g_VtblSub_A[];

    void C2_BaseInit_1405EB5A0(void* pThis);
    unsigned char* C_PhysEntity_Ctor_P8(unsigned char* pThis);
    void C2_BaseInit_14089ACE0(void* pThis);
    void C2_BaseInit_1406161B0(void* pThis);
    void C2_BaseInitInt(void* pThis, int a);
    void C2_BaseDtor(void* pThis);
    void C2_PanelBase(void* pThis, void* pKV);
    void C2_PanelPost(void* pThis);
    void C2_SubCall_14061AAE0(void* pThis);
    void C2_SubCall_1405F65F0(void* pThis);
    void C2_ComputeScale(void* pThis, float a, float b, float c, Vec3J2* pMin, Vec3J2* pMax);
    void C2_EmitReg(void* pReg, const char* name, int size);
    void C2_InitFinalize();
    void C2_AngleVecs(const Vec3J2* ang, Vec3J2* fwd);
    void C2_PostReset(void* pThis);
    void C2_PostBase(void* pThis);
    void C2_ClearSlot(void* pThis);
    void C2_RegHandler(void* pThis, const char* name, void* fn);
    void C2_MemZero(void* dst, int val, size_t n);
    void C2_SetPanelStr(void* pPanel, const char* s, int flag);
    void C2_HelperFn1(void* pThis);
    void C2_HelperFn2(void* pThis);
    void C2_HelperFn3(void* pThis);
    void C2_HelperFn4(void* pThis);
    void C2_HelperFn5(void* pThis);
    void C2_HelperFn6(void* pThis);
    void C2_SubCtor(void* pSub);
    void C2_SubBase();
    void C2_SubInit(void* pCtx, void* pSub, void* pSelf);
    void* C2_GetSubCtx();
    void C2_VecHandlerA();
    void C2_VecHandlerB();
    void C2_PushVec(void* pMgr, int a, int b);
    void C2_ResetKV(void* pThis);
    void C2_DoExtra(void* pThis, void* pA, void* pB);
}

extern "C" {

struct ClientBoxSrcJ2
{
    u8 pad_00[0x24];
    Vec3J2 m_vMin; // +0x24
    Vec3J2 m_vMax; // +0x30
    u8 pad_3c[0x3c];
    int m_nCount;  // +0x78
    int m_nId;     // +0x7c
    Vec3J2 m_vOff; // +0x80
    u8 pad_8c[0x08];
    int m_nFlags;  // +0x94
};

struct ClientBoxDstJ2
{
    u8 pad_00[0x54];
    int m_nFlags;   // +0x54
    u8 pad_58[0x04];
    Vec3J2 m_vMin;  // +0x5c
    Vec3J2 m_vMax;  // +0x68
    u8 pad_74[0x60];
    Vec3J2 m_vSize; // +0xd4
    u8 pad_e0[0x20];
    Vec3J2 m_vOff;  // +0x100
    u8 pad_10c[0x08];
    int m_nId;      // +0x114
    float m_flCnt;  // +0x118
};

struct ClientObj6333
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x9d0];
    u64 m_uA;     // +0xa00
    float m_fA;   // +0xa08
    u8 pad_a0c[0x0c];
    u64 m_uB;     // +0xa18
    float m_fB;   // +0xa20
    float m_fC;   // +0xa24
    float m_fD;   // +0xa28
    u32 m_uColor; // +0xa2c
    u32 m_uColor2;// +0xa30
    u8 pad_a34[0x104];
    u64 m_uC;     // +0xb38
    u64 m_uD;     // +0xb40
};

struct ClientObj886A
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0xce0];
    u64 m_h[8]; // +0xd10..+0xd4f
};

// @decomp va=0x140886a00 symbol=ClientObj886A_Ctor status=cleaned name=ClientObj886A_Ctor subsys=client_entities
ClientObj886A* ClientObj886A_Ctor(ClientObj886A* pThis)
{
    C2_BaseInitInt(pThis, 0);
    pThis->vtbl0 = g_Vtbl0_1414560A0;
    pThis->vtbl10 = g_Vtbl10_14144D328;
    pThis->vtbl18 = g_Vtbl18_14144FE50;
    pThis->vtbl20 = g_Vtbl20_141453680;
    pThis->vtbl28 = g_Vtbl28_1414573B8;
    for (int i = 0; i < 8; ++i)
        pThis->m_h[i] = 0xffffffffffffffffull;
    return pThis;
}

struct ClientObj6928
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x12d2];
    u16 m_wFlag; // +0x1302
    u32 m_nA;    // +0x1304
    u8 pad_1308[0x18];
    u32 m_nB;    // +0x1320
};

struct ClientObj6961
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x1398];
    u64 m_uA; // +0x13c8
    int m_nB; // +0x13d0
};

struct ClientObj62B7
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x68];
    u32 m_fFlags; // +0x98
    u8 pad_9c[0x6b8];
    u8 m_nMode;   // +0x754
};

// @decomp va=0x14062b7e0 symbol=ClientObj62B7_Ctor status=cleaned name=ClientObj62B7_Ctor subsys=client_entities
ClientObj62B7* ClientObj62B7_Ctor(ClientObj62B7* pThis)
{
    C2_BaseInit_1405EB5A0(pThis);
    pThis->m_fFlags |= 0x800;
    pThis->vtbl0 = g_Vtbl0_1413CCC40;
    pThis->vtbl10 = g_Vtbl10_1413CAAF8;
    pThis->vtbl18 = g_Vtbl18_1413E49A0;
    pThis->vtbl20 = g_Vtbl20_1413E5058;
    pThis->vtbl28 = g_Vtbl28_1413EA088;
    pThis->m_nMode = 2;
    return pThis;
}

struct ClientObj6D90
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0xa50];
    u64 m_uA; // +0xa80
    u32 m_nB; // +0xa88
};

// @decomp va=0x1406d9020 symbol=ClientObj6D90_Ctor status=cleaned name=ClientObj6D90_Ctor subsys=client_entities
ClientObj6D90* ClientObj6D90_Ctor(ClientObj6D90* pThis)
{
    C_PhysEntity_Ctor_P8(reinterpret_cast<unsigned char*>(pThis));
    pThis->m_uA = 0;
    pThis->vtbl0 = g_Vtbl0_1413EAFC0;
    pThis->vtbl10 = g_Vtbl10_1413FD318;
    pThis->vtbl18 = g_Vtbl18_1413FB2B0;
    pThis->vtbl20 = g_Vtbl20_1413F4C98;
    pThis->vtbl28 = g_Vtbl28_1413EB750;
    pThis->m_nB = 0xffffffffu;
    return pThis;
}

struct ClientObj89BB
{
    void* vtbl0;
    u8 pad_08[0x08];
    void* vtbl10;
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    u8 pad_30[0x9d0];
    void* vtblA00; // +0xa00
    u8 pad_a08[0x78];
    u64 m_uSub;    // +0xa80
};

// @decomp va=0x14089bb90 symbol=ClientObj89BB_Ctor status=cleaned name=ClientObj89BB_Ctor subsys=client_entities
ClientObj89BB* ClientObj89BB_Ctor(ClientObj89BB* pThis)
{
    C2_BaseInit_14089ACE0(pThis);
    pThis->vtbl0 = g_Vtbl0_141454C10;
    pThis->vtbl10 = g_Vtbl10_141451B98;
    pThis->vtbl18 = g_Vtbl18_14144E9E0;
    pThis->vtbl20 = g_Vtbl20_14144FE18;
    pThis->vtbl28 = g_Vtbl28_14144FF18;
    pThis->vtblA00 = g_VtblA00_141451468;
    return pThis;
}

// @decomp va=0x14090cb20 symbol=ClientObj90CB_Ctor status=cleaned name=ClientObj90CB_Ctor subsys=client_entities
ClientObj89BB* ClientObj90CB_Ctor(ClientObj89BB* pThis)
{
    C2_BaseInit_1406161B0(pThis);
    pThis->vtbl0 = g_Vtbl0_141479A30;
    pThis->vtbl10 = g_Vtbl10_14147A290;
    pThis->vtbl18 = g_Vtbl18_14147A1C8;
    pThis->vtbl20 = g_Vtbl20_14147A408;
    pThis->vtbl28 = g_Vtbl28_14147A150;
    pThis->vtblA00 = g_VtblA00_14147A168;
    C2_SubCtor(reinterpret_cast<u8*>(pThis) + 0xa08);
    return pThis;
}

#pragma pack(push, 4)
struct ClientObj736A
{
    void* vtbl0;
    void* vtbl8;
    u8 m_sub[0x130]; // +0x10
    u64 m_uA;        // +0x140
    u32 m_nB;        // +0x148
    u64 m_uC;        // +0x14c
};
#pragma pack(pop)

// @decomp va=0x140925730 symbol=ClientPanel_ResetFlags status=cleaned name=ClientPanel_ResetFlags subsys=client_entities
void ClientPanel_ResetFlags(u8* pThis)
{
    *reinterpret_cast<u16*>(pThis + 0x31e) |= 0x18;
    *reinterpret_cast<u32*>(pThis + 0x320) = 0;
    *reinterpret_cast<u64*>(pThis + 0x328) = 0;
    pThis[0x33c] = 0;
    void** vtbl = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (*)(void*, int, int)>(vtbl[0x798 / 8])(pThis, 0, 0);
    vtbl = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (*)(void*, int, bool)>(vtbl[0x920 / 8])(pThis, 0x6c, true);
    vtbl = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (*)(void*, int)>(vtbl[0x928 / 8])(pThis, 0);
    vtbl = *reinterpret_cast<void***>(pThis);
    reinterpret_cast<void (*)(void*, bool)>(vtbl[0x268 / 8])(pThis, true);
}

struct ClientRecordJ2
{
    int m_nId;
    u32 pad_04;
    float m_flVal;
    Vec3J2 m_vA;
    Vec3J2 m_vB;
    u64 m_uZero0[3];
    Vec3J2 m_vC;
    u64 m_uZero1[3];
};

// @decomp va=0x14066c0f0 symbol=ClientEnt_ClearSlots7 status=cleaned name=ClientEnt_ClearSlots7 subsys=client_entities
void ClientEnt_ClearSlots7(u8* pThis)
{
    C2_ClearSlot(pThis + 0x180);
    C2_ClearSlot(pThis + 0x17c);
    C2_ClearSlot(pThis + 0x178);
    C2_ClearSlot(pThis + 0x174);
    C2_ClearSlot(pThis + 0x168);
    C2_ClearSlot(pThis + 0x164);
    C2_ClearSlot(pThis + 0x160);
}

struct GlobalsTimeJ2
{
    u8 pad_00[0x10];
    float curtime; // +0x10
};

struct GlobalsBaseJ2
{
    u8 pad_00[0x68];
    float offset; // +0x68
};

// @decomp va=0x1406015e0 symbol=ClientEnt_SyncFields status=cleaned name=ClientEnt_SyncFields subsys=client_entities
void ClientEnt_SyncFields(u8* pThis)
{
    *reinterpret_cast<u32*>(pThis + 0x101c) = *reinterpret_cast<u32*>(pThis + 0xac);
    *reinterpret_cast<u32*>(pThis + 0x1040) = *reinterpret_cast<u32*>(pThis + 0xf14);
    *reinterpret_cast<u32*>(pThis + 0x103c) = *reinterpret_cast<u32*>(pThis + 0xef4);
    pThis[0x1028] = pThis[0xa16];
    pThis[0xa15] = pThis[0xa14];
    C2_SubCall_14061AAE0(pThis);
    C2_PostBase(pThis - 0x18);
}

// @decomp va=0x140749f10 symbol=ClientPanel_ApplyTwoInts status=cleaned name=ClientPanel_ApplyTwoInts subsys=client_entities
void ClientPanel_ApplyTwoInts(u8* pThis, void* pKV)
{
    C2_PanelBase(pThis, pKV);
    void** kvVtbl = *reinterpret_cast<void***>(pKV);
    *reinterpret_cast<int*>(pThis + 0x27c) = reinterpret_cast<int (*)(void*, const char*, bool)>(kvVtbl[0x18 / 8])(pKV, "DefaultFixedOutline", false);
    kvVtbl = *reinterpret_cast<void***>(pKV);
    *reinterpret_cast<int*>(pThis + 0x280) = reinterpret_cast<int (*)(void*, const char*, bool)>(kvVtbl[0x18 / 8])(pKV, "MenuLarge", false);
    C2_PostReset(pThis);
}

// @decomp va=0x1406e0ed0 symbol=ClientEnt_UpdateAngleDelta status=cleaned name=ClientEnt_UpdateAngleDelta subsys=client_entities
void ClientEnt_UpdateAngleDelta(u8* pThis)
{
    C2_SubCall_1405F65F0(pThis);
    const float scale = 1.0f / 64.0f;
    for (int i = 0; i < 3; ++i)
    {
        int d = (*reinterpret_cast<int*>(pThis + 0x1374 + i * 4) - *reinterpret_cast<int*>(pThis + 0x1368 + i * 4)) & 0x7fff;
        if (d >= 0x4000) d -= 0x8000;
        *reinterpret_cast<float*>(pThis + 0x1380 + i * 4) = static_cast<float>(d) * scale;
    }
}

// @decomp va=0x1406f4320 symbol=ClientPanel_SetMode status=cleaned name=ClientPanel_SetMode subsys=client_entities
void ClientPanel_SetMode(u8* pThis, int mode)
{
    *reinterpret_cast<int*>(pThis + 0x2f4) = mode;
    const char* s = (mode != 1) ? "#CHAT_SAY" : "#CHAT_SAY_TEAM";
    void** vtbl = *reinterpret_cast<void***>(g_pSysAJ2);
    const char* localized = reinterpret_cast<const char* (*)(void*, const char*)>(vtbl[0x60 / 8])(g_pSysAJ2, s);
    u8* sub = *reinterpret_cast<u8**>(pThis + 0x320);
    C2_SetPanelStr(*reinterpret_cast<void**>(sub + 0x280), localized, 0);
    void** subVtbl = *reinterpret_cast<void***>(sub);
    reinterpret_cast<void (*)(void*, int, int)>(subVtbl[0x240 / 8])(sub, 0, 0);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity pure leaf helpers (math, state, handles, flags)
// ---------------------------------------------------------------------------

struct Vec3L
{
    float x, y, z;
};

struct TimeGlobalL
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct TimeOffsetL
{
    u8    pad_00[0x68];
    float offset; // +0x68
};

struct CVarIntL
{
    u8  pad_00[0x6c];
    s32 m_nValue; // +0x6c
};

struct CEntInfoL
{
    void* m_pEntity;
    u32   m_SerialNumber;
    u8    pad_0c[0x14];
};

struct SlotItemL
{
    u8  pad_00[0x08];
    void* m_pA;   // +0x08
    u8  pad_10[0x10];
    u8  m_bFlag;  // +0x20
    u8  pad_21[0x07];
    void* m_pB;   // +0x28
    u8  m_bZero;  // +0x30
    u8  pad_31[0x03];
    u64 m_u0;     // +0x34
    u64 m_u1;     // +0x3c
    u64 m_u2;     // +0x44
    u8  pad_4c[0x14];
};

struct SlotContainerL
{
    u8        pad_00[0x08];
    void*     m_pOwner; // +0x08
    u32       m_nId;    // +0x10
    u8        pad_14[0x0c];
    u8        m_bInit;  // +0x20
    u8        pad_21[0x07];
    struct Item {
        void* pOwner;   // +0x00
        u8    bFlag;    // +0x08
        u8    pad[3];
        u64   u0;       // +0x0c
        u64   u1;       // +0x14
        u64   u2;       // +0x1c
        u8    tail[0x14];
    } m_Items[6];       // +0x28, stride 0x38
    u8        pad_178[0x28];
    u32       m_nActive;// +0x1a0
};

struct RingItemL
{
    u8 data[0xc0];
};

struct SortElemL
{
    u8    pad_00[0x1c];
    float m_flScore; // +0x1c
    u8    m_bFlag;   // +0x20
};

struct HandleRowL
{
    s32 m_nId;
    u8  pad_04[0x27c - 4];
};

struct EntitySlotL
{
    u8  pad_00[0x20];
    s32 m_nId;
};

struct CVarOffL
{
    u8    pad_00[0x2240];
    u8*   m_pData; // +0x2240
    u8    pad_2248[0x824];
    float m_flVal; // +0x2a6c
    u8    pad_2a70[0x248];
    float m_flScale; // +0x2cb8
};

struct GlobalPairL
{
    u8    pad_00[0x250];
    float m_flTime; // +0x250
};

struct BitEntL
{
    u8    pad_00[0x98];
    u32   m_fFlags; // +0x98
    u8    pad_9c[0x259c];
    Vec3L m_vMinA;  // +0x2638
    Vec3L m_vMaxA;  // +0x2644
    Vec3L m_vMinB;  // +0x2650
    Vec3L m_vMaxB;  // +0x265c
};

struct CopyEntL
{
    u8    pad_00[0xa4];
    Vec3L m_v0; // +0xa4
    Vec3L m_v1; // +0xb0
    Vec3L m_v2; // +0xbc
    Vec3L m_v3; // +0xc8
};

struct StateEntL
{
    u8    pad_000[0x2b8];
    s32   m_a[2]; // +0x2b8
    s32   m_b[2]; // +0x2c0
    float m_c[2]; // +0x2c8
    s32   m_d[2]; // +0x2d0
    s32   m_e[2]; // +0x2d8
    float m_f[2]; // +0x2e0
    s32   m_g;    // +0x2e8
    u8    pad_2ec[0x08];
    s32   m_h;    // +0x2f4
    u8    pad_2f8[0x08];
    float m_i[2]; // +0x300
    u8    pad_308[0x18];
    s32   m_j;    // +0x320
    u8    pad_324[0x5c];
    u8    m_bPos; // +0x380
};

struct MatItemL
{
    s32 m_nA;
    u32 m_nB;
    u32 m_nC;
    Vec3L m_vPos;
    float m_f[12];
    s32 m_nEnd;
};

struct CacheEntL
{
    u8    pad_00[0x40];
    s32   m_nMode;   // +0x40
    u8    pad_44[0x08];
    Vec3L m_vPos;    // +0x4c
    u8    pad_58[0x6c];
    Vec3L m_vVel;    // +0xc4
};

struct SubTrackL
{
    u8    pad_00[0x08];
    u8*   m_pData;   // +0x08
    u8    pad_10[0x08];
    u8*   m_pAlt;    // +0x18
};

struct CBitEnt64L
{
    u8  m_nIdx;  // +0x00
    u8  pad_01[3];
    u16 m_nRef;  // +0x04
    u8  m_nType; // +0x06
};

struct CEntListBaseL
{
    u8  pad_00[0x40];
    u32 m_fFlags[1];
};

struct CSlotMgr623L
{
    u8  pad_00[0x8d8];
    u16 m_wSlots[4]; // +0x8d8
};

struct CSlotArr623L
{
    s32   m_nCount;
    u32   m_pad;
    void* m_pItems[0x8000];
};

struct CNode83FL
{
    u8    pad_00000[0x42ef8];
    float m_flA; // +0x42ef8
    float m_flB; // +0x42efc
    u8    pad_42f00[0x4c - 8];
};

struct CFlagSlot5CFL
{
    u8  pad_00[0x0c];
    u32 m_fFlags; // +0x0c
    u8  pad_10[0x130];
};

struct CFlagMgr5CFL
{
    u8             pad_000[0x1d0];
    CFlagSlot5CFL* m_pSlots; // +0x1d0
};

extern "C"
{
    extern TimeGlobalL* g_pTimeL;
    extern TimeOffsetL* g_pTimeOffL;
    extern CVarIntL* g_pCVarIntL;
    extern CEntInfoL g_EntListL[];
    extern Vec3L g_VecAL;
    extern Vec3L g_VecBL;
    extern Vec3L g_VecCL;
    extern Vec3L g_VecDL;
    extern Vec3L g_VecCacheL;
    extern s32 g_RingCountL;
    extern RingItemL g_RingBufL[];
    extern s32 g_OffA_L;
    extern s32 g_OffB_L;
    extern s32 g_OffC_L;
    extern CSlotArr623L g_SlotArrL[];
    extern u8 g_bInit82AL;
    extern void* g_Vtbl82A_0[];
    extern void* g_Vtbl82A_1[];
    extern void* g_Vtbl82A_2[];
    extern u64 g_Ptr82A_0;
    extern u64 g_Ptr82A_1;
    extern u8 g_BitArr5C8L[];
    extern s32 g_Count5C8L;
    extern u16 g_Out5C8L[];
    extern GlobalPairL* g_pGlob643L;
    extern u32 g_Count83FL;
    extern u32 g_LastTick83FL;
    extern CNode83FL g_Nodes83FL[];
    extern u32 g_Handle609L;
    extern CEntListBaseL* g_pList617L;
    extern u8 g_BitMap71CL[];
    extern u8 g_FreeCtx71CL[];
    extern float g_FlLast771L;
    extern float g_FlSave771L;
    extern float g_FlVal771L;
    extern u64 g_Flag771L;
    extern u32 g_Mode771L;
    extern float g_FlTime771L;
    extern const char g_szWarn771L[];
    extern float g_FlPrev737L;
    extern float g_FlCur737L;

    void Leaf_Call61AAE0(void* pThis);
    void Leaf_Call61AE90(void* pEnt, s32 a, s32 b, s32 c);
    void Leaf_Call436450(void* pCtx, s32 id);
    void Leaf_Call7C17F0(void* pThis, float val, bool bFlag);
    void Leaf_Warn(const char* fmt, ...);
}

extern "C" {

// @decomp va=0x1407b9f00 symbol=Client_GetGlobalVecPair status=cleaned name=Client_GetGlobalVecPair subsys=client_entities
void Client_GetGlobalVecPair(void* a, void* b, void* c, Vec3L* pOutA, Vec3L* pOutB)
{
    pOutA->x = g_VecAL.x; pOutA->y = g_VecAL.y; pOutA->z = g_VecAL.z;
    pOutB->x = g_VecBL.x; pOutB->y = g_VecBL.y; pOutB->z = g_VecBL.z;
}

// @decomp va=0x1407b9f60 symbol=Client_GetGlobalVecQuad status=cleaned name=Client_GetGlobalVecQuad subsys=client_entities
void Client_GetGlobalVecQuad(void* a, Vec3L* pA, Vec3L* pB, Vec3L* pC, Vec3L* pD)
{
    pA->x = g_VecAL.x; pA->y = g_VecAL.y; pA->z = g_VecAL.z;
    pB->x = g_VecBL.x; pB->y = g_VecBL.y; pB->z = g_VecBL.z;
    pC->x = g_VecCL.x; pC->y = g_VecCL.y; pC->z = g_VecCL.z;
    if (pD)
    {
        pD->x = g_VecDL.x; pD->y = g_VecDL.y; pD->z = g_VecDL.z;
    }
}

// @decomp va=0x1405f5eb0 symbol=ClientEnt_SyncShadowFields status=cleaned name=ClientEnt_SyncShadowFields subsys=client_entities
void ClientEnt_SyncShadowFields(u8* pThis)
{
    *reinterpret_cast<u32*>(pThis + 0x101c) = *reinterpret_cast<u32*>(pThis + 0xac);
    *reinterpret_cast<u32*>(pThis + 0x1040) = *reinterpret_cast<u32*>(pThis + 0xf14);
    *reinterpret_cast<u32*>(pThis + 0x103c) = *reinterpret_cast<u32*>(pThis + 0xef4);
    pThis[0x1028] = pThis[0xa16];
    pThis[0xa15] = pThis[0xa14];
    Leaf_Call61AAE0(pThis);
}

// @decomp va=0x140782dd0 symbol=Client_PushRingItem status=cleaned name=Client_PushRingItem subsys=client_entities
void Client_PushRingItem(const RingItemL* pItem)
{
    s32 idx = _InterlockedExchangeAdd(reinterpret_cast<long*>(&g_RingCountL), 1);
    if (idx >= 4000)
        return;
    g_RingBufL[idx] = *pItem;
}

// @decomp va=0x14083f930 symbol=CopyEnt_GetVecs status=cleaned name=CopyEnt_GetVecs subsys=client_entities
void CopyEnt_GetVecs(const CopyEntL* pThis, Vec3L* p0, Vec3L* p1, Vec3L* p2, Vec3L* p3)
{
    p0->x = pThis->m_v0.x; p0->y = pThis->m_v0.y; p0->z = pThis->m_v0.z;
    p1->x = pThis->m_v1.x; p1->y = pThis->m_v1.y; p1->z = pThis->m_v1.z;
    p2->x = pThis->m_v2.x; p2->y = pThis->m_v2.y; p2->z = pThis->m_v2.z;
    if (p3)
    {
        p3->x = pThis->m_v3.x; p3->y = pThis->m_v3.y; p3->z = pThis->m_v3.z;
    }
}

// @decomp va=0x140769900 symbol=CacheEnt_GetPredictPos status=cleaned name=CacheEnt_GetPredictPos subsys=client_entities
const Vec3L* CacheEnt_GetPredictPos(const CacheEntL* pThis)
{
    if (pThis->m_nMode != 5 && pThis->m_nMode != 7)
        return &pThis->m_vPos;
    const float kScale = 0.5f;
    g_VecCacheL.x = pThis->m_vPos.x + pThis->m_vVel.x * kScale;
    g_VecCacheL.y = pThis->m_vPos.y + pThis->m_vVel.y * kScale;
    g_VecCacheL.z = pThis->m_vPos.z + pThis->m_vVel.z * kScale;
    return &g_VecCacheL;
}

// @decomp va=0x14082afa0 symbol=Client_InitOnce82A status=cleaned name=Client_InitOnce82A subsys=client_entities
void Client_InitOnce82A()
{
    extern void* g_Target82A_0;
    extern void* g_Target82A_1;
    extern void* g_Target82A_2;
    if (g_bInit82AL)
        return;
    g_bInit82AL = 1;
    g_Target82A_0 = g_Vtbl82A_0;
    g_Target82A_1 = g_Vtbl82A_1;
    g_Target82A_2 = g_Vtbl82A_2;
    g_Ptr82A_0 = 0;
    g_Ptr82A_1 = 0;
}

struct GlobalDtL { u8 pad[0x30]; float dt; };
struct CenterOffL { u8 pad[0x28]; float val; };

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity leaf helpers (batch 3)
// ---------------------------------------------------------------------------

struct Vec3L3
{
    float x, y, z;
};

struct TimeScaleL3
{
    u8    pad_00[0x68];
    float scale; // +0x68
};

struct GlobalsCurTimeL3
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct TimedVecObjL3
{
    void** vtbl;
    u8     pad_08[0x144];
    Vec3L3 m_vPrev; // +0x14c
    u8     pad_158[0x8ac];
    Vec3L3 m_vCur;  // +0xa04
};

struct ColorLerpL3
{
    u8    pad_00[0x38];
    float m_flDuration; // +0x38
    float m_flElapsed;  // +0x3c
    u8    pad_40[3];
    u8    m_bStart;     // +0x43
    u8    m_bEnd;       // +0x44
};

extern "C"
{
    extern TimeScaleL3*      g_pTimeScaleL3;
    extern GlobalsCurTimeL3* g_pGlobalsL3;
}

extern "C" {

// @decomp va=0x1406de070 symbol=ClientEnt_SetVecAndNotify status=cleaned name=ClientEnt_SetVecAndNotify subsys=client_entities
void ClientEnt_SetVecAndNotify(TimedVecObjL3* pThis, const Vec3L3* pVec)
{
    pThis->m_vCur.x = pVec->x;
    pThis->m_vCur.y = pVec->y;
    pThis->m_vCur.z = pVec->z;
    pThis->m_vPrev.x = pVec->x;
    pThis->m_vPrev.y = pVec->y;
    pThis->m_vPrev.z = pVec->z;
    float t = g_pTimeScaleL3->scale + g_pGlobalsL3->curtime;
    reinterpret_cast<void (*)(void*, float)>(pThis->vtbl[0x3a0 / 8])(pThis, t);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity, leaf system, proxy, and render state helpers
// ---------------------------------------------------------------------------

struct IMemAlloc_G1W8;
struct IMemAllocVtbl_G1W8
{
    u8    pad_00[0x08];
    void* (*Alloc)(IMemAlloc_G1W8* pThis, u64 nSize);
};
struct IMemAlloc_G1W8
{
    IMemAllocVtbl_G1W8* vtbl;
};

extern "C" IMemAlloc_G1W8* CreateGlobalMemAlloc();
static IMemAlloc_G1W8* g_pMemAlloc;

struct Vec3G1W8
{
    float x, y, z;
};

struct GlobalVarsG1W8
{
    u8    pad_00[0x10];
    float curtime;           // +0x10
    u8    pad_14[0x0c];
    float interpolation_amt; // +0x20
};

struct IRenderableVtblG1W8
{
    u8  pad_00[0x68];
    s32 (*GetModelIndex)(void* pThis);  // +0x68
    u8  pad_70[0x78];
    s32 (*GetBody)(void* pThis);        // +0xe8
    u16 (*GetSkin)(void* pThis);        // +0xf0
};

struct IRenderableG1W8
{
    IRenderableVtblG1W8* vtbl;
};

struct ModelInfoG1W8;
struct ModelInfoVtblG1W8
{
    u8  pad_00[0x98];
    s32 (*Fn98)(ModelInfoG1W8* pThis, void* pModel, s32 a, u16 b, s32 c, s32 d); // +0x98
};
struct ModelInfoG1W8
{
    ModelInfoVtblG1W8* vtbl;
};

struct Ent61AG1W8;
struct Ent61AVtblG1W8
{
    u8        pad_00[0x40];
    Vec3G1W8* (*GetMins)(Ent61AG1W8* pThis);   // +0x40
    Vec3G1W8* (*GetMaxs)(Ent61AG1W8* pThis);   // +0x48
    u8        pad_50[0x2c0];
    s32       (*GetMode)(Ent61AG1W8* pThis, s32 neg1); // +0x310
    u8        (*GetFlag)(Ent61AG1W8* pThis);           // +0x318
};

struct Ent61AG1W8
{
    Ent61AVtblG1W8*  vtbl;
    u8               pad_08[0x08];
    IRenderableG1W8  m_Renderable; // +0x10
    u8               pad_18[0x30];
    void*            m_pModel;     // +0x48
    u8               pad_50[0xf0];
    Vec3G1W8         m_vec140;     // +0x140
    u8               pad_14c[0x5f5];
    u8               m_b741;       // +0x741
    u16              m_hSlot;      // +0x742
    u8               pad_744[0x225];
    u8               m_b969;       // +0x969
};

struct EntFlagSlotG1W8
{
    u8  pad_00[0x2c44];
};

struct EntFlagEntryG1W8
{
    u8  pad_00[0x04];
    u32 m_nFlags;
    u8  pad_08[0x08];
};

struct BBoxG1W8
{
    __m128 m_vBounds;  // +0x00 (min.x, max.x, min.y, max.y)
    float  m_flArea;   // +0x10
    float  m_flScale;  // +0x14
    s32    m_nDepth;   // +0x18
    float  m_flCost;   // +0x1c
    u8     m_b20;      // +0x20
    u8     m_b21;      // +0x21
};

struct JobSlotG1W8
{
    void*       pFunc;
    u64         u08;
    u64         u10;
    u64         u18;
    const char* pszName;
    u64         u28;
    u32         u30;
    u8          b34;
    u8          pad_35[0x0b];
    u64         u40;
    u8          pad_48[0x38];
};

struct JobMgrG1W8
{
    u8          pad_00[0x10];
    u64         nMask;   // +0x10
    u8          pad_18[0x1f];
    volatile s8 nNextId; // +0x37
};

struct InterpStateG1W8
{
    u8    pad_00[0xb98];
    float m_flStartA;  // +0xb98
    float m_flEndA;    // +0xb9c
    float m_flT0A;     // +0xba0
    float m_flT1A;     // +0xba4
    u8    m_bActive;   // +0xba8
    u8    pad_ba9[0x03];
    float m_flStartB;  // +0xbac
    float m_flEndB;    // +0xbb0
    float m_flT0B;     // +0xbb4
    float m_flT1B;     // +0xbb8
};

struct VehicleG1W8
{
    u8       pad_00[0x7fc];
    u8       m_b7FC;     // +0x7fc
    u8       pad_7fd[0xb83];
    Vec3G1W8 m_vec1380;  // +0x1380
};

struct CopyObjG1W8
{
    char   m_szA[0x40];  // +0x00
    char   m_szB[0x40];  // +0x40
    u8     m_b80;        // +0x80
    u8     pad_81;
    u8     m_b82;        // +0x82
    u8     pad_83;
    s32    m_n84;        // +0x84
    s32    m_n88;        // +0x88
    __m128 m_v8C;        // +0x8c (unaligned)
    s32    m_n9C;        // +0x9c
    __m128 m_vA0;        // +0xa0 (unaligned)
};

struct AllocObj5D7G1W8
{
    void** vtbl;       // +0x00
    u64    m_u08;      // +0x08
    s16    m_w10;      // +0x10
    u16    pad_12;
    s32    m_n14;      // +0x14
    u8     m_Sub18[0x10]; // +0x18
};

struct SaveState75AG1W8
{
    u8     pad_00[0x100];
    __m128 m_v100; // +0x100
    __m128 m_v110; // +0x110
    __m128 m_v120; // +0x120
    __m128 m_v130; // +0x130
    __m128 m_v140; // +0x140
    __m128 m_v150; // +0x150
    __m128 m_v160; // +0x160
    __m128 m_v170; // +0x170
    __m128 m_v180; // +0x180
};

struct StrSysG1W8;
struct StrSysVtblG1W8
{
    u8   pad_00[0xa18];
    void (*GetName)(StrSysG1W8* pThis, const char* pszKey, s32 a, s32 b, char* pOut, s32 outLen, u64 zero); // +0xa18
};
struct StrSysG1W8
{
    StrSysVtblG1W8* vtbl;
};

struct Shared5FCG1W8
{
    u8  pad_00[0x8e4];
    u16 m_hReg;  // +0x8e4
    u8  pad_8e6[0x9ee];
    u8  m_b12D4; // +0x12d4
};

struct Shared5FCListG1W8
{
    u8             pad_00[0x180038];
    Shared5FCG1W8* m_ppList[1];
};

struct ProgressWithFracG1W8
{
    u8 pad_00[0x20];
    u8 m_Input[0x18]; // +0x20
};

extern "C"
{
    extern ModelInfoG1W8*   g_pModelInfo_61A420;
    extern u8               g_EntFlagsRaw_61A4D0[];
    extern GlobalVarsG1W8*  g_pGlobals_5FC610;
    extern JobMgrG1W8       g_JobMgr_5C6670;
    extern JobSlotG1W8      g_JobSlots_5C6670[];
    extern u8               g_JobId_5C6670;
    extern void*            g_Vtbl_5D73C0[];
    extern const char       g_szEmpty_5D73C0[];
    extern StrSysG1W8*      g_pStrSys_68C2A0;
    extern char             g_szBuf_68C2A0[0x100];
    extern volatile s32     g_nRegIdx_5FCD00;
    extern Shared5FCListG1W8 g_RegList_5FCD00;

    void LeafJob_5C6670();
    void Warn_5FC610(const char* msg);
    void Vehicle_5F5B30(VehicleG1W8* pThis, Vec3G1W8* pOut);
    void SubInit_5D73C0(void* pSub, const char* pszStr);
    void CallState_75AC40(SaveState75AG1W8* pThis);
    void Shared_61E8E0(void* pSub);
    bool ProxyInit_723C10(void* pInput, void* pMat, void* pKV, const char* pszName, bool bFlag, float flDef);
    bool ProxyFin_723C10(ProgressWithFracG1W8* pThis, void* pMat, void* pKV, s32 nType);
}

extern "C" {

// @decomp va=0x14061a630 symbol=Ent_GetBounds_61A630 status=cleaned name=shared_vfunc_61a630 subsys=client_entities
bool Ent_GetBounds_61A630(Ent61AG1W8* pThis, s32 unused, Vec3G1W8* pMins, Vec3G1W8* pMaxs)
{
    const Vec3G1W8* pMin = pThis->vtbl->GetMins(pThis);
    pMins->x = pMin->x;
    pMins->y = pMin->y;
    pMins->z = pMin->z;
    const Vec3G1W8* pMax = pThis->vtbl->GetMaxs(pThis);
    pMaxs->x = pMax->x;
    pMaxs->y = pMax->y;
    pMaxs->z = pMax->z;
    return true;
}

// @decomp va=0x1405d73c0 symbol=AllocObj_5D73C0 status=cleaned name=sub_1405d73c0 subsys=client_entities
AllocObj5D7G1W8* AllocObj_5D73C0()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    AllocObj5D7G1W8* p = static_cast<AllocObj5D7G1W8*>(g_pMemAlloc->vtbl->Alloc(g_pMemAlloc, 0x28));
    if (p)
    {
        p->vtbl = g_Vtbl_5D73C0;
        p->m_u08 = 0;
        p->m_n14 = 9;
        p->m_w10 = -1;
        SubInit_5D73C0(p->m_Sub18, g_szEmpty_5D73C0);
        return p;
    }
    return nullptr;
}

// @decomp va=0x14068c2a0 symbol=GetLocalizedStr_68C2A0 status=cleaned name=sub_14068c2a0 subsys=client_entities
const char* GetLocalizedStr_68C2A0()
{
    if (!g_szBuf_68C2A0[0])
        g_pStrSys_68C2A0->vtbl->GetName(g_pStrSys_68C2A0, "#UNCONNECTED_PLAYER_NAME", 0, 0, g_szBuf_68C2A0, 0x100, 0);
    return g_szBuf_68C2A0;
}

// @decomp va=0x140723c10 symbol=CProgressBarWithFracProxy_vfunc0_W8 status=cleaned name=CProgressBarWithFracProxy::vfunc_0 subsys=client_entities
bool CProgressBarWithFracProxy_vfunc0_W8(ProgressWithFracG1W8* pThis, void* pMat, void* pKV)
{
    if (!ProxyInit_723C10(pThis->m_Input, pMat, pKV, "fraction", true, 1.0f))
        return false;
    return ProxyFin_723C10(pThis, pMat, pKV, 6);
}

} // extern "C"

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client entity array removal, flags, timers, and input helpers
// ---------------------------------------------------------------------------

struct Vec3GZ3
{
    float x, y, z;
};

struct Elem98GZ3
{
    __m128 m[9];
    double d;
};

struct UtlVec98GZ3
{
    Elem98GZ3* m_pMemory; // +0x00
    u8         pad_08[0x10];
    s32        m_Size;    // +0x18
};

struct Interp61BGZ3
{
    u8    pad_00[0xe0];
    float* m_pPrev;   // +0xe0
    float* m_pCur;    // +0xe8
    u8    pad_f0[0x18];
    Vec3GZ3 m_vec108; // +0x108
    u8    pad_114[0x314];
    Vec3GZ3 m_vec428; // +0x428
    u8    pad_434[0x3c8];
    u8    m_b7FC;     // +0x7fc
};

struct ConVarIntGZ3
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct GlobalVarsGZ3
{
    u8    pad_00[0x10];
    float curtime; // +0x10
};

struct ConVarFltGZ3
{
    u8    pad_00[0x68];
    float m_flVal; // +0x68
};

struct BoneTableGZ3
{
    u8  pad_00[0x140];
    u8* m_pEntries; // +0x140
    u8  pad_148[0x10];
    s32* m_pMap;    // +0x158
};

struct Ent6DEGZ3;
struct Ent6DEVtblGZ3
{
    u8   pad_00[0x3a0];
    void (*SetNextThink)(Ent6DEGZ3* pThis, float flTime); // +0x3a0
};
struct Ent6DEGZ3
{
    Ent6DEVtblGZ3* vtbl;
    u8             pad_08[0x9f8];
    s32            m_nBoneIdx; // +0xa00
    u8             pad_a04[0x58];
    u8             m_bA5C;     // +0xa5c
};

struct BoneFollowerGZ3
{
    u8  pad_00[0x08];
    s32 m_nHandle; // +0x08
    u8  pad_0c[0x49];
    u8  m_bQueued; // +0x55
};

struct SortItem5CAGZ3
{
    u8    pad_00[0x1c];
    float m_flKey;  // +0x1c
    u8    m_bFlag;  // +0x20
};

struct Ent693SubGZ3;
struct Ent693SubVtblGZ3
{
    u8   pad_00[0x118];
    bool (*Check)(Ent693SubGZ3* pThis); // +0x118
};
struct Ent693SubGZ3
{
    Ent693SubVtblGZ3* vtbl;
};

struct Ent693GZ3
{
    u8  pad_00[0x742];
    u16 m_hSlot;  // +0x742
    u8  pad_744[0xbbe];
    u8  m_b1302;  // +0x1302
};

struct Ent61DGZ3;
struct Ent61DVtblGZ3
{
    u8   pad_00[0x1c8];
    void (*Notify)(Ent61DGZ3* pThis, s32 val); // +0x1c8
};
struct Ent61DGZ3
{
    Ent61DVtblGZ3* vtbl;
};

struct Rend5EDGZ3;
struct Rend5EDVtblGZ3
{
    u8   pad_00[0x10];
    void (*Prepare)(Rend5EDGZ3* pThis); // +0x10
};
struct Rend5EDGZ3
{
    Rend5EDVtblGZ3* vtbl;
};

struct Ent5EDGZ3
{
    u8         pad_00[0x10];
    Rend5EDGZ3 m_Rend; // +0x10
    u8         pad_18[0xef4];
    float      m_flScale; // +0xf0c
};

struct Mat3x4GZ3
{
    float m[3][4];
};

struct Input701SysGZ3;
struct Input701SysVtblGZ3
{
    u8   pad_00[0x878];
    void (*OnKey)(Input701SysGZ3* pThis, u8* pEntry, s32 nVal); // +0x878
};
struct Input701SysGZ3
{
    Input701SysVtblGZ3* vtbl;
};

struct InputSlot701GZ3
{
    u8 m_pad[0xe30];
};

struct Ent75FSubGZ3;
struct Ent75FSubVtblGZ3
{
    u8   pad_00[0x198];
    void (*Fn198)(Ent75FSubGZ3* pThis, void* pArg, void* pGlobal); // +0x198
};
struct Ent75FSubGZ3
{
    Ent75FSubVtblGZ3* vtbl;
};

struct Ent75FClassGZ3
{
    u8             pad_00[0x228];
    Ent75FSubGZ3** m_ppSubs; // +0x228
};

struct Ent75FVtblGZ3
{
    u8             pad_00[0x98];
    Ent75FClassGZ3* m_pClass; // +0x98
};

struct Ent75FGZ3
{
    Ent75FVtblGZ3* vtbl;
    u8             pad_08[0x08];
    u16            m_w10; // +0x10
    s16            m_s12; // +0x12
};

struct ShadowMgr5D2GZ3
{
    u8  pad_00[0x08];
    s32 m_nHandle; // +0x08
    u8  pad_0c[0x284];
    u8  m_bActive; // +0x290
};

struct ShadowState5D2GZ3
{
    u8  pad_00[0x14];
    u32 m_nFlags; // +0x14
};

struct IShadowSys5D2GZ3;
struct IShadowSys5D2VtblGZ3
{
    u8                 pad_00[0xe8];
    ShadowState5D2GZ3* (*GetState)(IShadowSys5D2GZ3* pThis); // +0xe8
};
struct IShadowSys5D2GZ3
{
    IShadowSys5D2VtblGZ3* vtbl;
};

extern "C"
{
    extern ConVarIntGZ3*     g_pFlag_61B;
    extern BoneTableGZ3*     g_pBoneTable_6DE;
    extern ConVarFltGZ3*     g_pDelay_6DE;
    extern GlobalVarsGZ3*    g_pGlobals_GZ3;
    extern volatile s32      g_nQueueWrite_5FB;
    extern volatile s32      g_nQueueMax_5FB;
    extern s32               g_Queue_5FB[0x4000];
    extern u8                g_EntFlags_693[];
    extern ConVarIntGZ3*     g_pBatchCount_61D;
    extern u32               g_nMaxEnt_61D;
    extern s32               g_EntIds_61D[];
    extern Ent61DGZ3*        g_pEnts_61D[];
    extern Input701SysGZ3*   g_pInputSys_701;
    extern u8                g_ArgA_75F[];
    extern u8                g_ArgB_75F[];
    extern IShadowSys5D2GZ3* g_pShadowSys_5D2;
    extern u8                g_ShadowPool_5D2[];
}

extern "C" {

// @decomp va=0x1406de260 symbol=SetFlagAndThink_6DE260 status=cleaned name=sub_1406de260 subsys=client_entities
void SetFlagAndThink_6DE260(Ent6DEGZ3* pThis, u8 bFlag)
{
    BoneTableGZ3* pTbl = g_pBoneTable_6DE;
    s32 mapped = pTbl->m_pMap[pThis->m_nBoneIdx];
    if (mapped == -1)
        return;
    if (!(pTbl->m_pEntries + static_cast<s64>(mapped) * 0x70))
        return;
    pThis->m_bA5C = bFlag;
    pThis->vtbl->SetNextThink(pThis, g_pDelay_6DE->m_flVal + g_pGlobals_GZ3->curtime);
}

// @decomp va=0x14061d340 symbol=NotifyEntBatch_61D340 status=cleaned name=sub_14061d340 subsys=client_entities
void NotifyEntBatch_61D340(u32 start)
{
    u32 end = start + static_cast<u32>(g_pBatchCount_61D->m_nVal);
    if (g_nMaxEnt_61D < end)
        end = g_nMaxEnt_61D;
    for (u32 i = start; i < end; ++i)
        g_pEnts_61D[i]->vtbl->Notify(g_pEnts_61D[i], g_EntIds_61D[i]);
}

} // extern "C"

// ===========================================================================
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" const char g_szEmpty_141324120[];

namespace ClientStateInit
{

struct ClientState4580
{
    u8 m_data[0x58000];
    void Init();
};

// @decomp va=0x1408e40a0 symbol=?Init@ClientState4580@ClientStateInit@@QEAAXXZ status=cleaned name=ClientState::Init subsys=client_entities
DECOMP_NOINLINE void ClientState4580::Init()
{
    u8* p = m_data;
    *(u8*)(p + 0x6e4) = 0;
    *(u64*)(p + 0x4538) = 0;
    *(u16*)(p + 0x02) = 0;
    *(u8*)(p + 0x04) = 0;
    *(u8*)(p + 0x06) = 0;
    *(u16*)(p + 0x258) = 0;
    *(u32*)(p + 0x270) = 0;
    *(u16*)(p + 0x27f) = 0;
    *(u8*)(p + 0x281) = 0;
    *(u32*)(p + 0x288) = 0;
    *(u64*)(p + 0x294) = 0;
    *(u64*)(p + 0x29c) = 0;
    *(u32*)(p + 0x2a4) = 0;
    *(u32*)(p + 0x12e4) = 1;
    *(u32*)(p + 0x25c) = 0xffffffff;
    *(float*)(p + 0x260) = 1.0f;
    *(u8*)(p + 0x279) = 1;
    *(u8*)(p + 0x27a) = 0;
    *(u8*)(p + 0x27c) = 1;
    *(u8*)(p + 0x2a8) = 1;
    *(u8*)(p + 0x2a9) = 0;
    *(float*)(p + 0x2ac) = 2.0f;
    for (s32 i = 0; i < 14; ++i)
        *(const char**)(p + 0x2b0 + i * 8) = g_szEmpty_141324120;
    *(u32*)(p + 0x320) = 0;
    *(u32*)(p + 0x674) = 0;
    *(u32*)(p + 0x4568) = 0;
    *(u64*)(p + 0x4570) = 0;
    *(u64*)(p + 0x4578) = 0;
    *(u64*)(p + 0x4580) = 0;
    for (s32 i = 0; i < 8; ++i)
        *(u64*)(p + 0x692 + i * 8) = 0;
    *(u32*)(p + 0x6d2) = 0;
    *(u32*)(p + 0x5708c) = 0;
    Clear_14119FFD0(p + 0x57090, 0, 0x300);
    *(u64*)(p + 0x57994) = 0;
    *(u64*)(p + 0x579c8) = 0;
    *(u64*)(p + 0x5799c) = 0;
    *(u64*)(p + 0x579d0) = 0;
    *(u32*)(p + 0x579a4) = 0;
    memset(p + 0x579a8, 0, 0x20);
    *(u64*)(p + 0x4560) = 0;
}

} // namespace ClientStateInit

// ===========================================================================
extern "C" void* Clear_14119FFD0(void*, int, size_t);
namespace ClientStateAssign {
struct SubBlock48 { u32 m_dw[18]; };
struct Block1C { u32 m_00, m_04, m_08, m_0c, m_10, m_14, m_18; };
struct Vec4f { float x, y, z, w; };
struct ClientStateRecord {
    u32 m_00,m_04,m_08,m_0c,m_10,m_14,m_18,m_1c,m_20,m_24,m_28,m_2c,m_30;
    u8 m_34,m_35,m_36,m_37,m_38,m_39; u16 m_3a; u32 m_3c;
    u8 m_40,m_41,m_42,m_43,m_44,m_45; u8 m_pad46[2];
    SubBlock48 m_48[2];
    u8 m_d8; u8 m_pd9[3]; u32 m_dc;
    float m_e0,m_e4,m_e8,m_ec,m_f0,m_f4,m_f8,m_fc,m_100,m_104,m_108,m_10c,m_110;
    Block1C m_114[4];
    u32 m_184; u8 m_188,m_189,m_18a,m_18b,m_18c,m_18d; u8 m_p18e[2];
    float m_190,m_194,m_198; u32 m_19c; Vec4f m_1a0; u8 m_p1b0[0x78];
    u32 m_228,m_22c,m_230,m_234,m_238,m_23c; u8 m_240; u8 m_p241[3];
    u32 m_244,m_248,m_24c; u8 m_250; u8 m_p251[3];
    u32 m_254,m_258,m_25c,m_260,m_264,m_268,m_26c,m_270,m_p274; u64 m_278;
    ClientStateRecord* Assign(const ClientStateRecord& rhs);
};
// @decomp va=0x1408a63d0 symbol=?Assign@ClientStateRecord@ClientStateAssign@@QEAAPEAU12@AEBU12@@Z status=cleaned name=ClientStateRecord::Assign subsys=client_entities
DECOMP_NOINLINE ClientStateRecord* ClientStateRecord::Assign(const ClientStateRecord& rhs) {
    if (this != &rhs) {
        m_00 = rhs.m_00; m_04 = rhs.m_04; m_08 = rhs.m_08; m_0c = rhs.m_0c;
        m_10 = rhs.m_10; m_14 = rhs.m_14; m_18 = rhs.m_18; m_1c = rhs.m_1c;
        m_20 = rhs.m_20; m_24 = rhs.m_24; m_28 = rhs.m_28; m_2c = rhs.m_2c; m_30 = rhs.m_30;
        m_34 = rhs.m_34; m_35 = rhs.m_35; m_36 = rhs.m_36;
        *(u16*)&m_37 = *(const u16*)&rhs.m_37; m_3a = rhs.m_3a; m_3c = rhs.m_3c;
        m_184 = rhs.m_184; m_270 = rhs.m_270;
        for (int i = 0; i < 4; ++i) {
            m_114[i].m_00 = rhs.m_114[i].m_00; m_114[i].m_04 = rhs.m_114[i].m_04;
            m_114[i].m_08 = rhs.m_114[i].m_08; m_114[i].m_0c = rhs.m_114[i].m_0c;
            m_114[i].m_10 = rhs.m_114[i].m_10; m_114[i].m_14 = rhs.m_114[i].m_14;
            m_114[i].m_18 = rhs.m_114[i].m_18;
        }
        m_40 = rhs.m_40; m_41 = rhs.m_41; m_42 = rhs.m_42;
        for (int i = 0; i < 2; ++i) { u32* d = m_48[i].m_dw; const u32* s = rhs.m_48[i].m_dw; for (u32 j = 0; j < 18; ++j) d[j] = s[j]; }
        m_d8 = rhs.m_d8; m_dc = rhs.m_dc;
        m_e0 = rhs.m_e0; m_e4 = rhs.m_e4; m_e8 = rhs.m_e8; m_ec = rhs.m_ec;
        m_f0 = rhs.m_f0; m_f4 = rhs.m_f4; m_f8 = rhs.m_f8; m_fc = rhs.m_fc;
        m_100 = rhs.m_100; m_104 = rhs.m_104; m_108 = rhs.m_108; m_10c = rhs.m_10c; m_110 = rhs.m_110;
        m_188 = rhs.m_188; m_189 = rhs.m_189; m_18d = rhs.m_18d;
        m_190 = rhs.m_190; m_194 = rhs.m_194; m_198 = rhs.m_198; m_19c = rhs.m_19c;
        m_1a0 = rhs.m_1a0; m_278 = rhs.m_278; m_18a = rhs.m_18a;
        m_228 = rhs.m_228; m_22c = rhs.m_22c; m_230 = rhs.m_230; m_234 = rhs.m_234; m_238 = rhs.m_238; m_23c = rhs.m_23c;
        m_240 = rhs.m_240; m_244 = rhs.m_244; m_248 = rhs.m_248; m_24c = rhs.m_24c;
        m_250 = rhs.m_250; m_254 = rhs.m_254; m_258 = rhs.m_258; m_25c = rhs.m_25c;
        m_18b = rhs.m_18b; m_18c = rhs.m_18c;
        m_260 = rhs.m_260; m_264 = rhs.m_264; m_268 = rhs.m_268; m_26c = rhs.m_26c;
        *(u16*)((u8*)this + 0x43) = *(const u16*)((const u8*)&rhs + 0x43);
        m_45 = rhs.m_45;
    }
    return this;
}
}

// ===========================================================================
extern "C"
{
    float GetRadius_1408AF9E0(float val);

    extern u8*   g_pLocalRef_168160A78;
    extern u8*   g_pCvar_14171F448;
    extern float g_vecOrigin_167215060[3];
}

namespace ClientRadiusAndMatrix
{

struct Vec3 { float x, y, z; };

// @decomp va=0x1408afa70 symbol=?DistFromRadius@ClientRadiusAndMatrix@@YAMPEBM@Z status=cleaned name=DistFromRadius subsys=client_entities
DECOMP_NOINLINE float DistFromRadius(const float* pos)
{
    u8* p = g_pLocalRef_168160A78;
    float dx = pos[0] - *(float*)(p + 0xa44);
    float dy = pos[1] - *(float*)(p + 0xa48);
    float d = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx)));
    return GetRadius_1408AF9E0(*(float*)(g_pCvar_14171F448 + 0x28)) - d;
}

struct HasOrigin
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual const float* GetAbsOrigin() = 0;
};

// @decomp va=0x140905f90 symbol=?EntDistFromRadius@ClientRadiusAndMatrix@@YAMPEAUHasOrigin@1@@Z status=cleaned name=EntDistFromRadius subsys=client_entities
DECOMP_NOINLINE float EntDistFromRadius(HasOrigin* ent)
{
    const float* pos = ent->GetAbsOrigin();
    u8* p = g_pLocalRef_168160A78;
    float dx = pos[0] - *(float*)(p + 0xa44);
    float dy = pos[1] - *(float*)(p + 0xa48);
    float d = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx)));
    return GetRadius_1408AF9E0(*(float*)(g_pCvar_14171F448 + 0x28)) - d;
}

struct MatrixObj
{
    s32   m_n00;
    s32   m_n04;
    s32   m_n08;
    Vec3  m_v0c;
    float m_mat[3][4];
    s32   m_n48;

    MatrixObj();
};

// @decomp va=0x14090d4f0 symbol=??0MatrixObj@ClientRadiusAndMatrix@@QEAA@XZ status=cleaned name=MatrixObj::MatrixObj subsys=client_entities
DECOMP_NOINLINE MatrixObj::MatrixObj()
{
    m_n48 = -1;
    m_n00 = 0;
    m_n04 = 1;
    m_n08 = 0;
    m_v0c.x = g_vecOrigin_167215060[0];
    m_v0c.y = g_vecOrigin_167215060[1];
    m_v0c.z = g_vecOrigin_167215060[2];
    u32 nanBits = 0x7fc00000u;
    float fNaN = *(float*)&nanBits;
    for (int i = 0; i < 3; ++i)
    {
        m_mat[i][0] = fNaN;
        m_mat[i][1] = fNaN;
        m_mat[i][2] = fNaN;
        m_mat[i][3] = fNaN;
    }
}

} // namespace ClientRadiusAndMatrix
