#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine material proxies, player recoil params, and render helpers
// ---------------------------------------------------------------------------

struct IMatVB1;
struct IMatVtblVB1
{
    u8   pad_00[0x370];
    void (*GetVec2)(IMatVB1* pThis, u16 h, float* pOut);                        // +0x370
    void (*GetVec3)(IMatVB1* pThis, u16 h, float* pOut);                        // +0x378
    void (*GetVec4)(IMatVB1* pThis, u16 h, float* pOut);                        // +0x380
    u8   pad_388[0x28];
    void (*SetInt)(IMatVB1* pThis, u16 h, s32 val);                             // +0x3b0
    void (*SetFloat)(IMatVB1* pThis, u16 h, float val);                         // +0x3b8
    void (*SetVec2Ptr)(IMatVB1* pThis, u16 h, const float* pVal);               // +0x3c0
    void (*SetVec2)(IMatVB1* pThis, u16 h, float x, float y);                   // +0x3c8
    void (*SetVec3Ptr)(IMatVB1* pThis, u16 h, const float* pVal);               // +0x3d0
    void (*SetVec3)(IMatVB1* pThis, u16 h, float x, float y, float z);          // +0x3d8
    void (*SetVec4Ptr)(IMatVB1* pThis, u16 h, const float* pVal);               // +0x3e0
    void (*SetVec4)(IMatVB1* pThis, u16 h, float x, float y, float z, float w); // +0x3e8
};
struct IMatVB1
{
    IMatVtblVB1* vtbl;
};

struct CEnginePostMatProxyVB1
{
    u8       pad_00[0x08];
    IMatVB1* m_pMat;   // +0x08
    u8       pad_10[0x04];
    s16      m_h14;    // +0x14
    s16      m_h16;    // +0x16
    u8       pad_18[0x08];
    s16      m_h20;    // +0x20
    s16      m_h22;    // +0x22
    s16      m_h24;    // +0x24
    s16      m_h26;    // +0x26
    s16      m_h28;    // +0x28
    s16      m_h2A;    // +0x2a
    s16      m_h2C;    // +0x2c
    s16      m_h2E;    // +0x2e
    s16      m_h30;    // +0x30
    s16      m_h32;    // +0x32
};

struct IRenderCtxVB1
{
    u8    pad_00[0xf2158];
    float m_flF2158; // +0xf2158
};

struct VecProxy6E7VB1
{
    u8       pad_00[0x08];
    IMatVB1* m_pMat;   // +0x08
    u16      m_hVar;   // +0x10
    u16      pad_12;
    s32      m_nSize;  // +0x14
    s32      m_nComp;  // +0x18
};

struct RecoilData672VB1
{
    u8    pad_00[0x1810];
    float m_f1810; // +0x1810
    float m_f1814; // +0x1814
    float m_f1818; // +0x1818
    float m_f181C; // +0x181c
    float m_f1820; // +0x1820
    float m_f1824; // +0x1824
    s32   m_n1828; // +0x1828
    u8    pad_182c[0x29c];
};

struct Ent672VB1;
struct Ent672VtblVB1
{
    u8          pad_00[0x4b8];
    bool        (*Fn4B8)(Ent672VB1* pThis); // +0x4b8
    u8          pad_4c0[0x90];
    Ent672VB1*  (*Fn550)(Ent672VB1* pThis); // +0x550
    u8          pad_558[0x40];
    bool        (*Fn598)(Ent672VB1* pThis); // +0x598
    u8          pad_5a0[0x80];
    bool        (*Fn620)(Ent672VB1* pThis); // +0x620
};
struct Ent672VB1
{
    Ent672VtblVB1* vtbl;
    u8             pad_08[0x1a2c];
    s32            m_n1A34; // +0x1a34
    u8             pad_1a38[0x6bc];
    float          m_f20F4; // +0x20f4
    float          m_f20F8; // +0x20f8
    float          m_f20FC; // +0x20fc
    float          m_f2100; // +0x2100
    float          m_f2104; // +0x2104
    float          m_f2108; // +0x2108
    u8             pad_210c[0x134];
    u8*            m_p2240; // +0x2240
    u8             pad_2248[0x248];
    u8             m_b2490; // +0x2490
};

struct SubPanel747VB1;
struct SubPanel747VtblVB1
{
    u64  (*GetVPanel)(SubPanel747VB1* pThis);                  // +0x00
    u8   pad_08[0x780];
    void (*GetContentSize)(SubPanel747VB1* pThis, s32* w, s32* h); // +0x788
};
struct SubPanel747VB1
{
    SubPanel747VtblVB1* vtbl;
};

struct SubtitlePanelVB1;
struct SubtitlePanelVtblVB1
{
    u64  (*GetVPanel)(SubtitlePanelVB1* pThis);                // +0x00
    u8   pad_08[0x490];
    void (*DrawBox)(SubtitlePanelVB1* pThis, s32 x, s32 y, s32 w, s32 h, u32 color, float alpha, bool b1, bool b2); // +0x498
};
struct SubtitlePanelVB1
{
    SubtitlePanelVtblVB1* vtbl;
    u8                    pad_08[0x400];
    SubPanel747VB1*       m_pLabel; // +0x408
    s32                   m_n410;   // +0x410
    s32                   m_n414;   // +0x414
    s32                   m_n418;   // +0x418
};

struct IPanelSysVB1;
struct IPanelSysVtblVB1
{
    u8   pad_00[0x18];
    void (*GetPos)(IPanelSysVB1* pThis, u64 vp, s32* x, s32* y);  // +0x18
    u8   pad_20[0x40];
    void (*GetSize)(IPanelSysVB1* pThis, u64 vp, s32* w, s32* h); // +0x60
};
struct IPanelSysVB1
{
    IPanelSysVtblVB1* vtbl;
};

struct ConVarIntVB1
{
    u8  pad_00[0x6c];
    s32 m_nVal; // +0x6c
};

struct Ent75DVB1;
struct Ent75DVtblVB1
{
    u8    pad_00[0x50];
    u16   (*Fn50)(Ent75DVB1* pThis);                 // +0x50
    void* (*Fn58)(Ent75DVB1* pThis);                 // +0x58
    u8    pad_60[0x10];
    void  (*Fn70)(Ent75DVB1* pThis, void* pDst);     // +0x70
    u8    pad_78[0x48];
    float* (*FnC0)(Ent75DVB1* pThis);                // +0xc0
    u8    pad_c8[0x90];
    void  (*Fn158)(Ent75DVB1* pThis);                // +0x158
};
struct Ent75DVB1
{
    Ent75DVtblVB1* vtbl;
};

struct DrawItem75DVB1
{
    void* m_pMat;   // +0x00
    void* m_pMesh;  // +0x08
    u8    m_pad10[0x10];
    u16   m_w20;    // +0x20
    u16   m_pad22;
    u32   m_n24;    // +0x24
};

struct Mat48_75DVB1
{
    float m[12]; // 0x30 bytes
};

struct RenderCtx75DVB1;
struct RenderCtx75DVtblVB1
{
    u8   pad_00[0xd8];
    void (*Submit)(RenderCtx75DVB1* pThis, void* a2, void* a3, u32 nCount, DrawItem75DVB1* pItems, u32 nFlags); // +0xd8
};
struct RenderCtx75DVB1
{
    RenderCtx75DVtblVB1* vtbl;
};

struct AllocFnHolderVB1
{
    void* (*Alloc)(u32 nSize, u8 tag);
};

extern "C"
{
    extern s32              g_EP_14;
    extern float            g_EP_16;
    extern float            g_EP_20;
    extern float            g_EP_22;
    extern float            g_EP_24;
    extern float            g_EP_2C;
    extern s32              g_EP_28;
    extern IRenderCtxVB1*   g_pRCtx_755510;
    extern float            g_EP_2E;
    extern u8               g_EP_32Flag;
    extern float            g_EP_32Val;
    extern float            g_EP_30[4];

    extern RecoilData672VB1* g_pRecoilTable_672410;
    extern u8*               g_pDefaultWeap_672410;
    extern u32               g_Off_1810, g_Off_1814, g_Off_1818, g_Off_181C;
    extern u32               g_Off_1820, g_Off_1824, g_Off_1828;

    extern IPanelSysVB1*     g_pPanelSys_747130;
    extern ConVarIntVB1*     g_pSubMode_747130;

    extern void*           (*g_pAlloc_75DF10)(u32 nSize, u8 tag);
    extern RenderCtx75DVB1*  g_pRenderCtx_75DF10;
}

extern "C" {

// @decomp va=0x140755510 symbol=CEnginePostMaterialProxy_vfunc6_W8 status=cleaned name=CEnginePostMaterialProxy::vfunc_6 subsys=client_entities
void CEnginePostMaterialProxy_vfunc6_W8(CEnginePostMatProxyVB1* pThis)
{
    if (pThis->m_h14 != -1)
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_h14, g_EP_14);
    if (pThis->m_h16 != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h16, g_EP_16);
    if (pThis->m_h20 != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h20, g_EP_20);
    if (pThis->m_h22 != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h22, g_EP_22);
    if (pThis->m_h24 != -1)
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_h24, g_EP_24 > 0.0f);
    if (pThis->m_h26 != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h26, g_EP_24);
    if (pThis->m_h2C != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h2C, g_EP_2C);
    if (pThis->m_h28 != -1)
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_h28, g_EP_28);
    if (pThis->m_h2A != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h2A, g_pRCtx_755510->m_flF2158);
    if (pThis->m_h2E != -1)
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_h2E, g_EP_2E);
    if (pThis->m_h32 != -1)
    {
        s32 mode = (g_EP_32Flag != 0) ? 2 : 1;
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_h32, (g_EP_32Val > 0.0f) ? mode : 0);
    }
    if (pThis->m_h30 != -1)
        pThis->m_pMat->vtbl->SetVec4Ptr(pThis->m_pMat, pThis->m_h30, g_EP_30);
}

// @decomp va=0x1406e7a50 symbol=MatProxy_SetVecComp_6E7A50 status=cleaned name=sub_1406e7a50 subsys=client_entities
void MatProxy_SetVecComp_6E7A50(VecProxy6E7VB1* pThis, float flVal)
{
    s32 sz = pThis->m_nSize;
    if (sz == 1)
    {
        pThis->m_pMat->vtbl->SetFloat(pThis->m_pMat, pThis->m_hVar, flVal);
        return;
    }
    if (sz == 0)
    {
        pThis->m_pMat->vtbl->SetInt(pThis->m_pMat, pThis->m_hVar, static_cast<s32>(flVal));
        return;
    }

    s32 comp = pThis->m_nComp;
    if (comp >= 0)
    {
        if (comp >= sz)
            return;
        float vec[4];
        switch (sz)
        {
        case 2:
            pThis->m_pMat->vtbl->GetVec2(pThis->m_pMat, pThis->m_hVar, vec);
            vec[pThis->m_nComp] = flVal;
            pThis->m_pMat->vtbl->SetVec2Ptr(pThis->m_pMat, pThis->m_hVar, vec);
            break;
        case 3:
            pThis->m_pMat->vtbl->GetVec3(pThis->m_pMat, pThis->m_hVar, vec);
            vec[pThis->m_nComp] = flVal;
            pThis->m_pMat->vtbl->SetVec3Ptr(pThis->m_pMat, pThis->m_hVar, vec);
            break;
        case 4:
            pThis->m_pMat->vtbl->GetVec4(pThis->m_pMat, pThis->m_hVar, vec);
            vec[pThis->m_nComp] = flVal;
            pThis->m_pMat->vtbl->SetVec4Ptr(pThis->m_pMat, pThis->m_hVar, vec);
            break;
        }
        return;
    }

    switch (sz)
    {
    case 2:
        pThis->m_pMat->vtbl->SetVec2(pThis->m_pMat, pThis->m_hVar, flVal, flVal);
        break;
    case 3:
        pThis->m_pMat->vtbl->SetVec3(pThis->m_pMat, pThis->m_hVar, flVal, flVal, flVal);
        break;
    case 4:
        pThis->m_pMat->vtbl->SetVec4(pThis->m_pMat, pThis->m_hVar, flVal, flVal, flVal, flVal);
        break;
    }
}

} // extern "C"