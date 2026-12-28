#include "tier0/platform.h"
#include <intrin.h>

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
