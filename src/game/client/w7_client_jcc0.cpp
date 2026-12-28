#include "tier0/platform.h"
#include <xmmintrin.h>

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
